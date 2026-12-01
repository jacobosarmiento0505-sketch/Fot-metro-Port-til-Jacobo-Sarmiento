# Bitácora del proyecto — Fotómetro portátil para análisis de muestras

## Parte I

- Definición del problema: fotómetro portátil de bajo costo para análisis de
  muestras líquidas (tipo de muestra abierto, a definir con mayor detalle
  junto a los profesores del curso).
- Objetivos, requerimientos, diagrama de bloques y plan de pruebas
  entregados (ver `docs/informes/`).
- Lista de materiales inicial propuesta: fotodiodo BPW34 + amplificador
  operacional (LM324) como front-end analógico, LED de excitación, ESP32
  como controlador, pantalla para lectura de resultados.
- Reunión con los profesores para validar la propuesta de materiales y el
  concepto del prototipo (boceto en pizarra con la disposición física del
  equipo).

## Parte II

- Se retomó el diseño para pasar a esquemático y PCB en KiCad, según el
  Anexo 2 del enunciado (pistas/espaciados mínimos 0.8 mm, 4 orificios de
  montaje M3, PCB de una sola cara B.Cu, repositorio público en GitHub).
- **Cambio de diseño:** los profesores sugirieron reemplazar el front-end
  analógico (fotodiodo + amplificador operacional) por un sensor de color
  digital I2C **TCS34725** (módulo breakout HW-393), para simplificar el
  diseño electrónico y el firmware del equipo. Se adoptó esta sugerencia;
  el detalle de la decisión está en `docs/informes/`.
- Se definió la arquitectura final:
  - Alimentación: batería Li-Po → interruptor SPDT → módulo cargador/boost
    TP4056 (salida 5V) → placa ESP32 (regulador interno a 3.3V).
  - Bus I2C compartido (SDA/SCL, pull-ups 4.7kΩ) entre ESP32, OLED SSD1306
    y el sensor TCS34725.
  - Dos pulsadores con pull-up 10kΩ y capacitor de 100nF para antirrebote:
    CALIBRAR y MEDIR.
  - Capacitores de desacople: 100µF de bulto en cada riel (3.3V y 5V) y
    100nF locales junto a cada módulo.
- Se construyó el esquemático completo en KiCad (19 componentes, 9 redes)
  usando conectores genéricos tipo header para cada módulo comercial
  (ESP32, OLED, TCS34725, cargador), siguiendo el criterio de "PCB de
  integración" explícitamente permitido por el enunciado.
- Se diseñó el layout de PCB de una sola cara (B.Cu), con separación
  generosa entre footprints para cumplir el espaciado mínimo de 0.8mm, 4
  orificios de montaje M3 cerca de las esquinas, y enrutado automático de
  las pistas principales (alimentación, I2C, botones).
- Se generaron los archivos de fabricación: Gerbers, taladro, STEP, BOM y
  vistas en PDF/PNG del esquemático y la placa.

## Retroalimentación del profesor y versión 2 (30 de octubre de 2026)

- El profesor pidió cuatro cambios: textos en el esquemático, botones
  cableados como en su ejemplo, ESP32 (J3) con todos sus pines conectados y una
  placa mucho más compacta. Se rehízo el esquemático (hoja A3, con cables,
  textos y cuadro de título) y la PCB (de ~175 x 220 mm a ~117 x 77 mm, todas las
  conexiones ruteadas en B.Cu). Revisada en KiCad, el profesor la aprobó.
- Cambio de footprint: el interruptor SW1 pasó a la huella Würth WS-SLTV con pitch
  de 2,54 mm (la anterior tenía pads a 2 mm y no permitía los 0,8 mm de separación).
- El profesor pidió subir el proyecto a GitHub para revisarlo; se creó el
  repositorio público y se subieron los archivos.
- Revisión contra el enunciado de la Parte II: el DRC marcaba 42 avisos de
  separación (0,4–0,8 mm). Se suavizaron las pistas en KiCad y se corrigieron los tramos GND/VCC_5V cercanos al ESP32 para dejar 0,8 mm
  (placa de ~117 x 77 mm, ruteo liso editado a mano en KiCad): **0 violaciones**, 40/40 conexiones, 0 cortos.
- Se agregaron: serigrafía (nombre, versión, equipo, leyenda de pines),
  bibliotecas propias en `electronica/libraries/` (símbolos y footprints),
  hojas de datos, imágenes de cara superior, cara inferior, vista 3D y DRC,
  zip de Gerbers y taladro, e informe en PDF.
- Equipo 2, sección 1: Jacobo Sarmiento, Sofía Kotoras y Jimena Otero.
- Pendiente para la siguiente etapa: fabricación en la CNC, montaje, pruebas de
  alimentación e I2C y firmware.

## Parte III: montaje, pruebas y preparación de la defensa (noviembre de 2026)

- El profesor aprobó la versión final del diseño y la placa se mandó a fabricar; se fresó la placa v2
  (117,3 × 77,3 mm). Una primera placa se fresó con un archivo equivocado y se rehízo.
- **Montaje:** se soldaron resistencias, condensadores, pulsadores, tiras de pines y el interruptor SW1
  (con cables, porque sus patas no calzaban en el paso de 2,54 mm). Se corrigió la posición de una
  resistencia antes de soldarla.
- **Cambios de hardware respecto al diseño:** XIAO ESP32C3 en vez del ESP32 DevKit (disponible en el
  laboratorio), pantalla OLED 1,5" SH1107 en vez de la SSD1306 de 0,96", interruptor de palanca con cables,
  y alimentación solo por USB-C (la etapa de batería, cargador y elevador no se pobló). Antes de energizar
  se detectó que los cables de VCC y GND de la pantalla estaban invertidos y se corrigieron.
- **Firmware:** programa para la XIAO con calibración con blanco, absorbancia `A = log10(I0/I)` por canal,
  pantalla SH1107, memoria no volátil y salida por puerto serie, más un escáner I2C para probar el cableado.
  Se configuró Arduino IDE (esp32 3.2.0, placa XIAO_ESP32C3, USB CDC On Boot) y se cargó el programa.
  Cuando la carga fallaba en «Connecting......» se resolvió entrando en modo BOOT a mano.
- **Pruebas por partes** (siguiendo el consejo del profesor de probar cada módulo por separado):
  - Sensor TCS34725 solo: detectado en 0x29. Pantalla sola: detectada en 0x3C. Ambos juntos en protoboard:
    0x29 y 0x3C.
  - Placa sin componentes de más: sin cortocircuitos entre alimentación, GND y señales; las soldaduras tienen
    continuidad con sus pistas.
  - Placa + XIAO (J3): el bus I2C queda sano (sin errores de timeout, lo que confirma los pull-ups R1/R2 y el
    riel de 3,3 V).
  - Placa + sensor por J5: el escáner no detecta el sensor y su LED no enciende, es decir, no recibe 3,3 V.
    Se midió continuidad y voltaje punto a punto (XIAO 3V3 → J3 pin 3 → J5 pin 7 → VIN del sensor) para
    ubicar el corte. **Pendiente de resolver.**
- Se actualizaron el README (estado, versión, cambios, conexiones, validación), el diagrama de bloques y las
  instrucciones de firmware al hardware realmente armado.
- Pendiente: terminar el diagnóstico de J5, probar la pantalla por J4, calibrar con agua, curva con diluciones
  (0, 25, 50, 75, 100 %), repetibilidad (5 mediciones), imprimir la caja v2 y crear la versión `v1.0-defensa`.

## 30 de noviembre de 2026: medición con sensor real en protoboard

- Se armó el sensor, la pantalla y la XIAO en protoboard (3V3, GND, SDA y SCL comunes). El escáner I2C detectó 0x29 y 0x3C
  después de corregir los cables de SDA y SCL del sensor.
- Los pulsadores de la protoboard no respondieron, así que se agregó control por teclado en el Monitor Serie (`c` calibra, `m` mide).
- Medición por reflexión (bolsa con agua sobre el sensor, papel blanco encima, trapo oscuro): blanco A = −0,003 ± 0,001;
  con 15 gotas de colorante A_B = 0,038 ± 0,001. La curva no es lineal en este montaje; el punto de 20 gotas se descartó
  porque el montaje se movió. Datos en `docs/pruebas.md`.
- Pendiente: medir 3,3 V en J5 pin 7, imprimir la caja v2 y repetir la curva con cubeta de 1 cm.
