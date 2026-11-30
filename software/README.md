# Software

El sistema **funciona sin una aplicación externa**: toda la lógica (adquisición del sensor, calibración,
cálculo de la absorbancia y despliegue en la pantalla) corre en el firmware de la XIAO ESP32C3; ver
[`../firmware/README.md`](../firmware/README.md).

El software de este directorio es **opcional** y sirve para probar y documentar el equipo.

## Simulador de sensor (`simulador/simulador.html`)

El computador hace de sensor: genera valores crudos R, G, B y Clear y se los envía a la XIAO por USB.
La XIAO los procesa con el **mismo código** que usa con el sensor real y muestra la absorbancia en su
pantalla. Sirve para comprobar el procesamiento del firmware, hacer la curva de diluciones y probar las
fallas cuando no se dispone del sensor.

> **Los datos son simulados** (ley de Beer-Lambert con ruido aleatorio). No son mediciones de una
> muestra real y no deben presentarse como tales.

| Elemento | Detalle |
|---|---|
| Dependencias | Chrome o Edge (usa la API Web Serial). No hay que instalar nada |
| Ejecución | Abrir `simulador/simulador.html` con el navegador (doble clic) |
| Conexión | USB-C de la XIAO al computador, 115200 baudios. Cerrar el Monitor Serie de Arduino antes de conectar |
| Firmware | Sin el sensor conectado, la XIAO entra sola en modo simulado y su pantalla dice «FOTOMETRO SIMULADO» |

### Protocolo (texto por USB, una línea por comando)

| Comando | Efecto | Respuesta de la XIAO |
|---|---|---|
| `CAL,R,G,B,C` | Guarda esos valores como blanco (I₀) | `BLANCO  R=.. G=.. B=.. C=..  (SIMULADO)` |
| `MED,R,G,B,C` | Procesa esos valores como muestra (I) | `MUESTRA;R=..;G=..;B=..;C=..;A_R=..;A_G=..;A_B=..;FUENTE=SIM` |

Respuestas de error: dato fuera de 0 a 65535, formato incorrecto, comando desconocido, medir sin calibrar
y blanco con Clear < 50.

### Uso

1. Cargar `firmware/fotometro_firmware/fotometro_firmware.ino` en la XIAO, con el sensor desconectado.
2. Abrir `simulador.html`, pulsar **Conectar a la XIAO** y elegir el puerto.
3. **Calibrar** (envía el blanco) y luego **Medir** con distintas concentraciones, o usar **Curva de
   diluciones** y **Repetibilidad**. **Prueba de fallas** envía datos inválidos.
4. La tabla compara la absorbancia calculada por la XIAO con el valor esperado, y se puede descargar un CSV.

**Sin navegador compatible:** también se puede escribir los comandos a mano en el Monitor Serie de Arduino
(115200 baudios, terminador «Nueva línea»), por ejemplo `CAL,12000,15000,9000,36000` y luego
`MED,10600,3800,7500,23500`.
