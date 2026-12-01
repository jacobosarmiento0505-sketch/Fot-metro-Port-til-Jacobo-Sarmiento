# Fotómetro portátil para análisis de muestras

Proyecto del curso **Electrónica para Ingeniería Biomédica** (UDD), Equipo 2,
sección 1 (Jacobo Sarmiento, Sofía Kotoras, Jimena Otero). Fotómetro portátil de
bajo costo basado en un sensor de color digital I2C (TCS34725) y un microcontrolador
**Seeed XIAO ESP32C3**, con pantalla OLED para leer el resultado directamente.
Todo el procesamiento ocurre en el microcontrolador: no se necesita una aplicación externa.

## Estado y versión

**Versión presentada en la defensa (Parte III):** `v1.1-defensa`
(etiqueta/release de este repositorio; ver *Releases* en GitHub).

| Componente | Estado |
|---|---|
| Esquemático y PCB (KiCad) | Terminado. DRC con 0,8 mm de ancho y separación: 0 violaciones, 40/40 conexiones, ruteo en B.Cu. |
| Placa fabricada (v2, 117,3 × 77,3 mm) | Fresada y soldada. Sin cortocircuitos (verificado con multímetro). |
| Archivos de fabricación | Terminados (`electronica/outputs/`). |
| Firmware | Implementado (`firmware/`): calibración con blanco, absorbancia por canal, pantalla, registro serie y control por teclado (`c`/`m`). Cargado en la XIAO y probado con el sensor real en protoboard. |
| Software externo | No es necesario: el sistema funciona solo con el microcontrolador. Hay un **simulador opcional** de sensor para el computador (`software/simulador/`). |
| Caja 3D (v2, 5 piezas PLA, 174 × 86 × 45 mm) | Diseñada; pendiente de impresión. |

### Cambios respecto al diseño original (Parte II)

El hardware armado difiere del esquemático en los módulos externos que se conectan
por cables a los conectores de la placa. La placa de circuito impreso no cambió.

| Original | Armado | Motivo |
|---|---|---|
| ESP32 DevKit | **Seeed XIAO ESP32C3** (cables a J3) | Era el disponible en el laboratorio; más pequeño. |
| Interruptor deslizante en la placa | **Interruptor de palanca con cables** (SW1) | Sus patas no calzaban en el paso de 2,54 mm; así puede ir en la pared de la caja. |
| OLED 0,96" SSD1306 | **OLED 1,5" 128 × 128, SH1107** (cables a J4) | Era la pantalla disponible; cambió el firmware y la tapa de la caja. |
| Batería Li-Po + TP4056 + elevador | **Alimentación por USB-C** a la XIAO | Etapa de batería (J1/J2) **no poblada**. Nunca conectar batería o cargador con el USB puesto. |

### Validación en banco

- [x] Placa soldada: sin cortocircuitos entre pistas de alimentación, señal y GND; las soldaduras tienen continuidad con su pista.
- [x] Sensor TCS34725 detectado por el escáner I2C en **0x29** (probado en protoboard).
- [x] Pantalla OLED detectada en **0x3C** (sola y junto al sensor, en protoboard).
- [x] Firmware cargado en la XIAO y probado con el **sensor real en protoboard**: calibración con agua y medición.
- [x] Calibración y medición con muestra real: blanco A = −0,003 ± 0,001; con colorante (15 gotas) A_B = 0,038 ± 0,001 (ver `docs/pruebas.md`).
- [x] Bus I2C de la placa con la XIAO sano: resistencias pull-up R1/R2 y riel de 3,3 V funcionan (el escáner no reporta errores de bus).
- [ ] Sensor a través del conector J5 de la placa: **sin resolver** (el sensor no enciende su LED; falta medir el voltaje en J5 pin 7). La medición final se hizo en protoboard.
- [ ] Pantalla a través del conector J4 de la placa.
- [ ] Procesamiento en la XIAO con datos simulados desde el computador: calibración, absorbancia, pantalla y fallas (ver `docs/pruebas.md`). _Marcar cuando se haya probado en el equipo._
- [ ] Curva lineal de absorbancia: **no lograda** (máxima medida 0,038; montaje casero por reflexión). Pendiente repetirla con la cubeta de 1 cm y la caja v2.

> Esta tabla refleja la evidencia real de cada prueba al momento de la defensa.

### Modo simulado (sin sensor)

Para comprobar el flujo de datos completo sin depender del sensor, el firmware tiene un **modo simulado**:
si el TCS34725 no responde al encender, la XIAO acepta por USB los valores R, G, B y Clear que envía el
computador (`software/simulador/simulador.html`). La calibración, el cálculo de la absorbancia, la pantalla y
la salida serie usan el **mismo código** que con el sensor real; solo cambia el origen de los datos
(sensor por I²C o computador por USB). La pantalla indica «SIMULADO» y las líneas por serie llevan `FUENTE=SIM`.
**Los resultados de este modo son simulados, no mediciones de una muestra real.** Ver [`software/README.md`](software/README.md).

### Prototipo en protoboard

Además de la placa soldada, el prototipo funcional se montó en **protoboard** con los mismos módulos y los
mismos pines, para probar el flujo completo, porque el conector J5 de la placa no llegó a funcionar.

| XIAO | Sensor TCS34725 | Pantalla OLED |
|---|---|---|
| 3V3 | VIN | VCC |
| GND | GND | GND |
| D4 (SDA) | SDA | SDA |
| D5 (SCL) | SCL | SCL |

Botones: CALIBRAR entre **D2** y GND, MEDIR entre **D3** y GND. En el firmware está activa la línea
`#define PROTOBOARD` (usa el pull-up interno en vez de las resistencias R3/R4 de la placa).

## Resumen del hardware

El equipo mide la absorbancia/color de una muestra con un sensor RGB + Clear por I2C
(**TCS34725**, módulo HW-393). La **XIAO ESP32C3** lo controla y muestra el resultado en una
pantalla **OLED SH1107 de 1,5"**. Dos pulsadores permiten calibrar con un blanco de referencia
y medir. La alimentación es por el USB-C de la XIAO (5 V, regulados a 3,3 V por la propia XIAO).

> **Cambio de diseño respecto a la Parte I:** el front-end analógico original (fotodiodo BPW34 +
> amplificador operacional LM324) fue reemplazado por el sensor digital TCS34725, por sugerencia
> de los profesores, para simplificar el diseño electrónico y el firmware. Detalle en `docs/informes/`.

## Conexiones

Todos los módulos se conectan a la placa con cables dupont. El pin 1 de cada tira es el pad cuadrado.

| Conector | Pin | Señal | Va a |
|---|---|---|---|
| J3 (XIAO) | 1 | 5 V | VUSB |
| | 2 | GND | GND |
| | 3 | 3V3 | 3V3 |
| | 4 | SDA | D4 (GPIO6) |
| | 5 | SCL | D5 (GPIO7) |
| | 6 | CALIBRAR | D2 (GPIO4) |
| | 7 | MEDIR | D3 (GPIO5) |
| J4 (pantalla) | 1 / 2 / 3 / 4 | 3V3 / GND / SDA / SCL | VCC / GND / SDA / SCL (el orden de la pantalla es VCC, GND, SCL, SDA) |
| J5 (sensor) | 3 / 4 / 6 / 7 | SDA / SCL / GND / VIN | SDA / SCL / GND / VIN del sensor (pines 1, 2, 5 sin conectar) |

## Arquitectura

```mermaid
flowchart LR
  USB["USB-C 5 V"] --> XIAO["XIAO ESP32C3<br/>(regula 3,3 V)"]
  XIAO -->|"3,3 V + I2C (J5)"| SEN["Sensor TCS34725"]
  XIAO -->|"3,3 V + I2C (J4)"| OLED["Pantalla OLED SH1107 1,5 in"]
  BTN["Botones CALIBRAR / MEDIR"] --> XIAO
  LED["LED blanco del módulo"] -.->|"luz"| MUE(["Muestra"])
  MUE -.->|"luz"| SEN
  SEN -->|"R, G, B, Clear"| XIAO
  XIAO -->|"absorbancia"| OLED
  XIAO -->|"serie 115200 baud"| PC["Computador (opcional)"]
```

Imagen del diagrama: [`docs/diagrama_bloques.png`](docs/diagrama_bloques.png).

Archivos principales:

- Electrónica: [`electronica/kicad/fotometro.kicad_sch`](electronica/kicad/fotometro.kicad_sch),
  [`electronica/kicad/fotometro.kicad_pcb`](electronica/kicad/fotometro.kicad_pcb),
  [`electronica/outputs/BOM_fotometro.csv`](electronica/outputs/BOM_fotometro.csv)
- Firmware: [`firmware/fotometro_firmware/fotometro_firmware.ino`](firmware/fotometro_firmware/fotometro_firmware.ino)
- Software: simulador opcional de sensor ([`software/simulador/simulador.html`](software/simulador/simulador.html)); el sistema funciona sin aplicación externa (ver [`software/README.md`](software/README.md))
- Informes y bitácora: [`docs/`](docs/)

## Firmware: compilar y cargar

Detalle completo en [`firmware/README.md`](firmware/README.md). Resumen:

1. Instalar Arduino IDE 2.x y el paquete de placas **esp32 by Espressif** (versión 3.2.0 probada).
2. Instalar las librerías **Adafruit TCS34725**, **Adafruit SH110X** y **Adafruit GFX**.
3. Abrir `firmware/fotometro_firmware/fotometro_firmware.ino`, elegir la placa **XIAO_ESP32C3**, activar *USB CDC On Boot: Enabled* y el puerto COM, y pulsar *Subir*.
4. Si la carga falla en «Connecting......»: mantener pulsado BOOT en la XIAO, conectar el USB, soltar y volver a subir.

## Comprobación inicial

1. Conectar el USB. La pantalla muestra «FOTOMETRO Eq.2» y luego «Listo».
2. Poner el blanco de referencia (cubeta con agua) y pulsar **CALIBRAR**. Debe aparecer «Blanco guardado» con un valor *Clear* distinto de cero.
3. Poner la muestra y pulsar **MEDIR**. Aparecen las absorbancias de R, G y B y el canal que más absorbe.
4. Con el mismo blanco, la absorbancia debe ser cercana a 0. Con una muestra coloreada debe subir, sobre todo en el canal opuesto al color.
5. Si aparece «ERROR sensor», revisar el conector J5 y el bus I2C (programa `i2c_scanner` incluido en `firmware/`, debe mostrar 0x29 y 0x3C).

## Estructura del repositorio

```
.
├── README.md
├── LICENSE
├── docs/
│   ├── datasheets/      # hojas de datos de los componentes usados
│   ├── bitacora.md      # bitácora de avance del proyecto
│   └── informes/        # informes entregables (Parte I, Parte II)
├── electronica/
│   ├── kicad/           # proyecto KiCad: esquemático (.kicad_sch) y PCB (.kicad_pcb)
│   ├── libraries/       # librerías/símbolos o footprints propios (si los hay)
│   └── outputs/         # archivos de fabricación exportados (gerbers, STEP, BOM, PDFs)
├── firmware/            # firmware de la XIAO ESP32C3 (Arduino) y escáner I2C
└── software/            # software de apoyo (análisis de datos, scripts, etc.)
```

## Abrir el proyecto en KiCad

1. Instalar [KiCad 7](https://www.kicad.org/download/) (o superior).
2. Abrir `electronica/kicad/fotometro.kicad_pro`.
3. El esquemático (`fotometro.kicad_sch`) y el layout de PCB
   (`fotometro.kicad_pcb`) se abren desde ahí.

### Estado del enrutado de la PCB

La placa es de **una sola cara (B.Cu)**, pistas y espacios mínimos de
**0.8 mm**, con 4 orificios de montaje M3 (3.2 mm) — según lo pedido por el
Anexo 2 del enunciado. El esquemático está limpio (conectividad verificada
con `kicad-cli sch export netlist`) y la ubicación de todos los
footprints respeta los espaciamientos mínimos.

La placa se **rediseñó más compacta** a partir de la retroalimentación del
profesor: pasó de ~175 x 220 mm (38.500 mm²) a **~117 x 77 mm
(~9.000 mm²)**, cerca de la cuarta parte del área anterior. La distribución
se obtuvo con una búsqueda automática (recocido simulado sobre la ubicación y
rotación de cada componente, evaluando el ruteo real con el router A* del
proyecto). Las pistas se generaron con ese router y luego el estudiante las
**suavizó y ajustó a mano en KiCad** (pistas rectas y a 45°, sin zigzag); al final
se corrigieron unos pocos tramos de GND y VCC_5V para cumplir los 0,8 mm.

Resultado del enrutado (verificado sobre el archivo guardado):

- **Las 40 conexiones están ruteadas** — 0 pines sin conectar.
- **0 cortocircuitos** y **0 violaciones de separación**: el DRC con las reglas de
  0,8 mm de ancho y 0,8 mm de separación no marca errores.
- Todas las pistas están en **B.Cu** (0 en F.Cu), de 0,8 mm de ancho.
- Queda **1 advertencia** `copper_sliver` (B.Cu), documentada en el informe.
- Serigrafía con nombre del proyecto, versión (v2.0), equipo, integrantes,
  leyenda de pines de J1–J5 y pin 1 como pad cuadrado.

Cambio de huella (diseño): el interruptor SW1 pasó a `SW_Slide-03_Wuerth-WS-SLTV_10x2.5x6.4_P2.54mm`
(pines a 2.54 mm; el CK OS102011MS2Q anterior tenía pads a solo 2 mm entre sí, lo
que incumple por sí solo los 0.8 mm de separación). En el esquemático el pin 1 de SW1
es el contacto común (centro de la huella) y el pin 2 la salida.

## Archivos de fabricación

En `electronica/outputs/` se incluyen:

- `gerbers/` — Gerbers de las capas usadas + archivo de taladro (`.drl`)
- `fotometro_gerbers_y_taladro.zip` — Gerbers y taladro comprimidos
- `fotometro.step` — modelo 3D de la placa
- `fotometro_pcb.pdf` / `.svg` — vistas de la placa en vectorial
- `fotometro_pcb_cara_superior.png`, `fotometro_pcb_cara_inferior.png`,
  `fotometro_vista3d.png`, `fotometro_drc.png` — imágenes de las vistas y del DRC
- `fotometro_sch.pdf` / `fotometro_sch-1.png` — esquemático
- `BOM_fotometro.csv` — lista de materiales

Las bibliotecas propias están en `electronica/libraries/` y las hojas de datos
en `docs/datasheets/`. Los scripts que generan el esquemático y la PCB están en
`electronica/kicad/scripts/`.

## Autoría y uso de IA

Este repositorio fue preparado con ayuda de Claude (Anthropic) como asistente
de diseño: generación programática del esquemático y PCB en KiCad a partir
de la lista de materiales y topología de conexiones definidas por el
estudiante, además de la documentación. El detalle de este uso se describe
en `docs/informes/`, según lo pedido por el enunciado de la Parte II.

## Licencia

Este proyecto se publica bajo licencia MIT — ver [`LICENSE`](LICENSE).
