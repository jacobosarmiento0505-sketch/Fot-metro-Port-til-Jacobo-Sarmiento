// Escaner I2C - Fotometro portatil (Equipo 2)
// Sirve para comprobar que el ESP32 "ve" la pantalla y el sensor.
// Resultado esperado en el Monitor Serie (115200 baudios):
//   0x29 -> sensor de color TCS34725
//   0x3C -> pantalla OLED SSD1306 (a veces 0x3D)
#include <Wire.h>

// Seeed XIAO ESP32-C3: SDA = D4 (GPIO6), SCL = D5 (GPIO7)
// (ESP32 DevKit clasico: SDA = 21, SCL = 22)
const int PIN_SDA = 6;    // J3 pin 4 -> D4
const int PIN_SCL = 7;    // J3 pin 5 -> D5

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(PIN_SDA, PIN_SCL);
  Serial.println("\nEscaner I2C listo");
}

void loop() {
  int encontrados = 0;
  Serial.println("Buscando dispositivos...");
  for (uint8_t dir = 1; dir < 127; dir++) {
    Wire.beginTransmission(dir);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  Encontrado en 0x%02X", dir);
      if (dir == 0x29) Serial.print("  <- sensor TCS34725");
      if (dir == 0x3C || dir == 0x3D) Serial.print("  <- pantalla OLED");
      Serial.println();
      encontrados++;
    }
  }
  if (encontrados == 0) Serial.println("  Nada. Revisa cables SDA/SCL, 3V3 y GND.");
  Serial.println();
  delay(3000);
}
