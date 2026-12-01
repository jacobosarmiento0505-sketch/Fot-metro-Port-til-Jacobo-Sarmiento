// =====================================================================
//  Fotometro portatil - Equipo 2, Seccion 1
//  Electronica para Ingenieria Biomedica (UDD)
//  XIAO ESP32C3 + sensor de color TCS34725 + pantalla OLED SH1107 128x128
//
//  Uso con sensor real:
//   1. Pon la cubeta con el BLANCO (agua) y aprieta CALIBRAR.
//   2. Pon la MUESTRA y aprieta MEDIR.
//   3. La pantalla muestra la absorbancia A = log10(I0 / I) por canal.
//
//  MODO SIMULADO (sin sensor):
//   Si el sensor TCS34725 no responde al encender, el equipo entra en modo
//   simulado: el computador hace de sensor y envia por USB (115200 baud)
//   lineas de texto con los valores crudos R,G,B,C:
//        CAL,R,G,B,C     -> guarda esos valores como blanco (I0)
//        MED,R,G,B,C     -> procesa esos valores como muestra (I)
//   El procesamiento (absorbancia, pantalla, salida serie) es EL MISMO
//   codigo que con el sensor real: solo cambia de donde vienen R,G,B,C.
//   La pantalla indica "SIMULADO" para no confundir con mediciones reales.
//
//  Librerias (Arduino IDE > Herramientas > Administrar bibliotecas):
//   - Adafruit TCS34725
//   - Adafruit SH110X    (instala tambien Adafruit GFX cuando lo pida)
//  Pantalla usada: OLED 1.5" 128x128, chip SH1107 (MN150-128128), I2C 0x3C
// =====================================================================
#include <Wire.h>
#include <math.h>
#include <Preferences.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_TCS34725.h>

// ---- Modo de montaje ----
// Dejar la linea siguiente activa si se prueba en PROTOBOARD (sin la placa).
// En la placa, comentarla: los botones ya tienen pull-up externo de 10k (R3/R4).
#define PROTOBOARD   // activo: version cargada en la protoboard. Comentar esta linea para usar la placa

// ---- Pines (conexiones de J3 con cables dupont) ----
// Placa usada: Seeed XIAO ESP32-C3  (Arduino IDE: Herramientas > Placa > "XIAO_ESP32C3")
//   J3 pin 4 (SDA) -> D4      J3 pin 5 (SCL) -> D5
//   J3 pin 6 (CAL) -> D2      J3 pin 7 (MED) -> D3
// (Si usan un ESP32 DevKit clasico: SDA=21, SCL=22, CAL=32, MED=33)
const int PIN_SDA = 6;    // D4 = GPIO6
const int PIN_SCL = 7;    // D5 = GPIO7
const int PIN_CAL = 4;    // D2 = GPIO4 -> boton CALIBRAR (SW2)
const int PIN_MED = 5;    // D3 = GPIO5 -> boton MEDIR (SW3)

// ---- Ajustes de medicion ----
const int N_PROMEDIO = 10;            // lecturas promediadas por medicion
Adafruit_TCS34725 sensor(TCS34725_INTEGRATIONTIME_154MS, TCS34725_GAIN_4X);
Adafruit_SH1107 pantalla(128, 128, &Wire);
Preferences memoria;

struct Lectura { float r, g, b, c; };
Lectura blanco = {0, 0, 0, 0};        // I0 (referencia)
bool calibrado = false;
bool simulado = false;                // true = los datos vienen del computador
String lineaSerie = "";               // buffer del comando recibido por USB

// ---------------------------------------------------------------------
// ADQUISICION: lectura real del sensor (promedio de N lecturas)

Lectura medirPromedio() { // Lee el sensor 10 veces y promedia. En modo simulado, leerSerie() (190) lee los valores que llegan por USB
  Lectura s = {0, 0, 0, 0};
  for (int i = 0; i < N_PROMEDIO; i++) {
    uint16_t r, g, b, c;
    sensor.getRawData(&r, &g, &b, &c);   // espera el tiempo de integracion
    s.r += r; s.g += g; s.b += b; s.c += c;
  }
  s.r /= N_PROMEDIO; s.g /= N_PROMEDIO; s.b /= N_PROMEDIO; s.c /= N_PROMEDIO;
  return s;
}

// PROCESAMIENTO: absorbancia de un canal
float absorbancia(float i0, float i) { // A = log₁₀(I₀ / I); devuelve NaN si algún valor es 0 o negativo
  if (i0 <= 0 || i <= 0) return NAN;
  return log10f(i0 / i);
}

// Un dato es valido si esta dentro del rango de 16 bits del sensor
bool lecturaValida(const Lectura& l) {
  return l.r >= 0 && l.g >= 0 && l.b >= 0 && l.c >= 0 &&
         l.r <= 65535 && l.g <= 65535 && l.b <= 65535 && l.c <= 65535;
}

void mensaje(const char* l1, const char* l2 = "", const char* l3 = "") {
  pantalla.clearDisplay();
  pantalla.setTextSize(1);
  pantalla.setTextColor(SH110X_WHITE);
  pantalla.setCursor(0, 0);  pantalla.println(simulado ? "FOTOMETRO SIMULADO" : "FOTOMETRO  Eq.2");
  pantalla.drawLine(0, 10, 127, 10, SH110X_WHITE);
  pantalla.setCursor(0, 16); pantalla.println(l1);
  pantalla.setCursor(0, 30); pantalla.println(l2);
  pantalla.setCursor(0, 44); pantalla.println(l3);
  pantalla.setCursor(0, 110);
  pantalla.println(simulado ? "datos desde el PC (USB)" : "CAL=blanco MED=muestra");
  pantalla.display();
}

bool botonApretado(int pin) {
  if (digitalRead(pin) == LOW) {        // boton con pull-up: apretado = LOW
    delay(30);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW) delay(5);   // espera a que lo suelte
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------------
// Guarda la lectura l como blanco (I0). Sirve para sensor real y simulado.
void calibrarCon(const Lectura& l) {
  if (!lecturaValida(l)) { mensaje("Dato invalido", "fuera de 0-65535"); Serial.println("ERROR: dato invalido"); return; }
  blanco = l;
  if (blanco.c < 50) {
    mensaje("Muy poca luz!", "Revisa LED/cubeta", "y vuelve a calibrar");
    Serial.println("ERROR: blanco con muy poca luz (Clear < 50)");
    calibrado = false;
    return;
  }
  calibrado = true;
  memoria.putBytes("blanco", &blanco, sizeof(blanco));
  Serial.printf("BLANCO  R=%.0f G=%.0f B=%.0f C=%.0f%s\n", blanco.r, blanco.g, blanco.b, blanco.c,
                simulado ? "  (SIMULADO)" : "");
  char l2[24]; snprintf(l2, sizeof(l2), "Clear = %.0f", blanco.c);
  mensaje("Blanco guardado", l2, simulado ? "Envie MED,R,G,B,C" : "Pon muestra: MEDIR");
}

// Calcula y muestra la absorbancia de la muestra m respecto del blanco.
void medirCon(const Lectura& m) { //Calcula las tres absorbancias, elige el canal que más absorbe, dibuja la pantalla y escribe la línea MUESTRA por serie
  if (!calibrado) {
    mensaje("Primero CALIBRAR", "con el blanco");
    Serial.println("ERROR: primero calibrar con el blanco");
    return;
  }
  if (!lecturaValida(m)) { mensaje("Dato invalido", "fuera de 0-65535"); Serial.println("ERROR: dato invalido"); return; }
  float aR = absorbancia(blanco.r, m.r);
  float aG = absorbancia(blanco.g, m.g);
  float aB = absorbancia(blanco.b, m.b);

  // Canal con mayor absorbancia = color que mas absorbe la muestra
  const char* nombre = "R"; float aMax = aR;
  if (aG > aMax) { aMax = aG; nombre = "G"; }
  if (aB > aMax) { aMax = aB; nombre = "B"; }

  // Linea para copiar a Excel desde el Monitor Serie
  Serial.printf("MUESTRA;R=%.0f;G=%.0f;B=%.0f;C=%.0f;A_R=%.4f;A_G=%.4f;A_B=%.4f;FUENTE=%s\n",
                m.r, m.g, m.b, m.c, aR, aG, aB, simulado ? "SIM" : "REAL");
  // Aviso: Clear cerca de 65535 significa sensor saturado (demasiada luz)
  if (m.c > 60000) Serial.println("AVISO: sensor saturado (Clear > 60000)");

  // Pantalla 128x128: R, G, B grandes + canal de mayor absorbancia
  pantalla.clearDisplay();
  pantalla.setTextColor(SH110X_WHITE);
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);  pantalla.println(simulado ? "ABSORBANCIA (SIM)" : "ABSORBANCIA");
  pantalla.drawLine(0, 10, 127, 10, SH110X_WHITE);
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 16); pantalla.printf("R %.3f", aR);
  pantalla.setCursor(0, 36); pantalla.printf("G %.3f", aG);
  pantalla.setCursor(0, 56); pantalla.printf("B %.3f", aB);
  pantalla.drawLine(0, 78, 127, 78, SH110X_WHITE);
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 84); pantalla.println("Canal que mas absorbe:");
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 100); pantalla.printf("%s %.3f", nombre, aMax);
  pantalla.display();
}

// Con sensor real: la lectura viene del sensor (promedio de N lecturas)
void calibrar() { mensaje("Calibrando...", "No muevas la cubeta"); calibrarCon(medirPromedio()); }
void medir()    { if (calibrado) mensaje("Midiendo..."); medirCon(medirPromedio()); }

// ---------------------------------------------------------------------
// Modo simulado: interpreta "CAL,R,G,B,C" o "MED,R,G,B,C"
void interpretarLinea(String s) {
  s.trim();
  char cmd[4];
  float v[4];
  if (sscanf(s.c_str(), "%3[A-Z],%f,%f,%f,%f", cmd, &v[0], &v[1], &v[2], &v[3]) != 5) {
    Serial.println("ERROR: formato. Use CAL,R,G,B,C o MED,R,G,B,C");
    return;
  }
  Lectura l = {v[0], v[1], v[2], v[3]};
  if (strcmp(cmd, "CAL") == 0)      calibrarCon(l);
  else if (strcmp(cmd, "MED") == 0) medirCon(l);
  else Serial.println("ERROR: comando desconocido (use CAL o MED)");
}

void leerSerie() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (lineaSerie.length() > 0) interpretarLinea(lineaSerie);
      lineaSerie = "";
    } else if (lineaSerie.length() < 80) {
      lineaSerie += ch;
    }
  }
}

// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_CAL, INPUT);   // pull-up externo de 10k en la placa (R3/R4)
  pinMode(PIN_MED, INPUT);
#ifdef PROTOBOARD
  pinMode(PIN_CAL, INPUT_PULLUP);   // protoboard: pull-up interno del microcontrolador
  pinMode(PIN_MED, INPUT_PULLUP);
#endif
  Wire.begin(PIN_SDA, PIN_SCL);

  if (!pantalla.begin(0x3C, true)) {          // si no funciona, probar 0x3D
    Serial.println("ERROR: no encuentro la pantalla OLED (0x3C)");
  }
  pantalla.setRotation(0);                   // 0-3 si se ve girada
  pantalla.clearDisplay(); pantalla.display();

  if (!sensor.begin(TCS34725_ADDRESS, &Wire)) {
    // Sin sensor: modo simulado (el computador envia los valores R,G,B,C)
    simulado = true;
    Serial.println("AVISO: no encuentro el sensor TCS34725 (0x29). MODO SIMULADO.");
    Serial.println("Envie por USB: CAL,R,G,B,C  (blanco)  y  MED,R,G,B,C  (muestra)");
  }

  memoria.begin("fotometro", false);
  if (memoria.getBytesLength("blanco") == sizeof(blanco)) {
    memoria.getBytes("blanco", &blanco, sizeof(blanco));
    calibrado = true;
    mensaje("Listo", "Blanco anterior OK", simulado ? "Envie MED,R,G,B,C" : "MEDIR o CALIBRAR");
  } else {
    mensaje("Listo", simulado ? "Envie CAL,R,G,B,C" : "Pon el blanco y", simulado ? "con el blanco" : "CALIBRAR (o tecla c)");
  }
}
// Con sensor real: botones o teclas c y m. En modo simulado: lee los comandos CAL y MED
void loop() {
  if (simulado) {
    leerSerie();                              // datos que llegan del computador
  } else {
    if (botonApretado(PIN_CAL)) { Serial.println("Boton CALIBRAR"); calibrar(); }   // datos que llegan del sensor
    if (botonApretado(PIN_MED)) { Serial.println("Boton MEDIR"); medir(); }
    // Control por teclado desde el Monitor Serie (115200, con Nueva linea): c = calibrar, m = medir
    while (Serial.available()) {
      char ch = Serial.read();
      if (ch == 'c' || ch == 'C') calibrar();
      if (ch == 'm' || ch == 'M') medir();
    }
  }
  delay(10);
}
