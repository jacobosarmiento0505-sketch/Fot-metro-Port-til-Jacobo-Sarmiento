# Firmware (XIAO ESP32C3)

Programa en Arduino para la **Seeed XIAO ESP32C3**: lee el sensor de color TCS34725, calcula la
absorbancia de la muestra respecto de un blanco de referencia y la muestra en la pantalla OLED.
Todo el procesamiento corre en el microcontrolador.

Programas incluidos:

- [`fotometro_firmware/fotometro_firmware.ino`](fotometro_firmware/fotometro_firmware.ino): el fotómetro.
- [`i2c_scanner/i2c_scanner.ino`](i2c_scanner/i2c_scanner.ino): escáner I2C para probar el cableado (debe mostrar 0x29 y 0x3C).

## Placa, herramientas y dependencias

| Elemento | Detalle |
|---|---|
| Placa | Seeed XIAO ESP32C3 (alimentada por USB-C) |
| IDE | Arduino IDE 2.x |
| Paquete de placas | esp32 by Espressif 3.2.0 (URL: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`) |
| Placa en el IDE | `XIAO_ESP32C3`, con *USB CDC On Boot: Enabled* |
| Librerías | Adafruit TCS34725, Adafruit SH110X, Adafruit GFX Library |
| Pantalla | OLED 1,5" 128 × 128, chip SH1107, dirección I2C 0x3C |

## Configuración de pines

Se cambian al inicio del archivo `.ino`. Coinciden con el cableado de J3.

| Señal | Pin J3 | Pin XIAO | GPIO | Función |
|---|---|---|---|---|
| SDA | 4 | D4 | 6 | Bus I2C (sensor 0x29 y pantalla 0x3C) |
| SCL | 5 | D5 | 7 | Bus I2C |
| CALIBRAR | 6 | D2 | 4 | Botón activo en bajo, pull-up externo de 10 kΩ (R3) |
| MEDIR | 7 | D3 | 5 | Botón activo en bajo, pull-up externo de 10 kΩ (R4) |

Los botones usan `pinMode(..., INPUT)` porque la placa ya trae la resistencia pull-up.
En **protoboard** (sin la placa) la línea `#define PROTOBOARD` al inicio del archivo debe estar activa
(es la versión cargada para la defensa): los botones pasan a `INPUT_PULLUP`. Para usar la placa, comentarla.

**Control por teclado:** en el Monitor Serie (115200 baud, con «Nueva línea») `c` calibra y `m` mide. Se agregó
porque los pulsadores de la protoboard no respondieron; el procesamiento es el mismo que con los botones.

## Compilar y cargar

1. Abrir `fotometro_firmware/fotometro_firmware.ino` en Arduino IDE.
2. *Herramientas → Placa*: `XIAO_ESP32C3`. Activar *USB CDC On Boot: Enabled*.
3. *Herramientas → Puerto*: el puerto COM de la XIAO.
4. Pulsar *Subir*.
5. Si falla en «Connecting......» o «port busy»: mantener pulsado el botón BOOT de la XIAO,
   conectar el USB, soltar BOOT y volver a subir.

## Modo simulado (sin sensor)

Si el TCS34725 no responde al encender, el firmware entra en **modo simulado**: acepta por USB (115200 baudios)
líneas `CAL,R,G,B,C` y `MED,R,G,B,C` con los valores crudos que haría entregar el sensor. Las funciones
`calibrarCon()` y `medirCon()` procesan esos valores igual que los del sensor real; solo cambia el origen de
los datos. Los botones se ignoran en este modo. La pantalla muestra «SIMULADO» y las líneas por serie llevan
`FUENTE=SIM`. El programa que genera los datos está en [`../software/simulador/`](../software/simulador/).

## Funcionamiento

1. `setup()`: inicia el puerto serie (115200), el bus I2C, la pantalla y el sensor, y recupera la última calibración guardada en la memoria no volátil (`Preferences`). Si falta el sensor lo informa y se detiene.
2. `calibrar()` (botón CALIBRAR): promedia 10 lecturas del blanco y las guarda como referencia I0 para R, G, B y Clear.
3. `medir()` (botón MEDIR): promedia 10 lecturas de la muestra y llama a `medirCon()`, que calcula `A = log10(I0 / I)` por canal con `absorbancia()`.
4. El resultado se muestra en la pantalla (R, G, B y canal que más absorbe) y se envía por el puerto serie.

Parámetros del sensor: tiempo de integración 154 ms, ganancia 4×.

### Comportamiento ante fallas

| Situación | Qué ocurre |
|---|---|
| No se encuentra el sensor (0x29) | Mensaje en pantalla y por serie; el programa se detiene |
| No se encuentra la pantalla (0x3C) | Mensaje por serie |
| Señal del blanco muy baja (Clear < 50) | «Muy poca luz!»; no se guarda la referencia |
| Se pulsa MEDIR sin calibrar | «Primero CALIBRAR» |
| Referencia o lectura ≤ 0 | La absorbancia da NAN en vez de dividir por cero |
| Dato fuera de 0 a 65535 (modo simulado) | «Dato invalido» en pantalla y por serie |
| Comando mal escrito (modo simulado) | Mensaje de formato por serie; el equipo sigue funcionando |
| Clear > 60000 (sensor saturado) | Aviso por el puerto serie |

## Registro por puerto serie

A 115200 baudios, una línea por evento:

```
BLANCO  R=..  G=..  B=..  C=..                                (calibración)
MUESTRA;R=..;G=..;B=..;C=..;A_R=..;A_G=..;A_B=..;FUENTE=REAL|SIM   (medición)
```

Sirve para copiar los datos a una planilla, graficar las pruebas y respaldarlas como evidencia.
