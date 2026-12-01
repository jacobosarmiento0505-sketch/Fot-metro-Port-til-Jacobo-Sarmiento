# Pruebas y validación

Registro de las pruebas de la Parte III. Cada prueba indica requerimiento, criterio de aceptación,
procedimiento, referencia, resultado y si se cumple.

## Prueba A (en vivo): el equipo mide la absorbancia de una muestra respecto de un blanco

| Campo | Contenido |
|---|---|
| Requerimiento | El equipo mide la absorbancia de una muestra coloreada respecto de un blanco |
| Criterio de aceptación | Con el blanco, \|A\| < 0,05 en R, G y B. La muestra coloreada debe distinguirse del blanco (la absorbancia sube con el colorante y la diferencia supera la variación entre repeticiones) |
| Procedimiento | Sensor real en protoboard, medición por reflexión: bolsa transparente con agua sobre el sensor, papel blanco encima como reflector, trapo oscuro y luz apagada. Calibrar una sola vez con agua; medir el agua 3 veces; agregar colorante de comida (5, 10, 15 gotas) y medir 3 veces cada punto sin mover el montaje |
| Referencia | El blanco (agua) y la percepción visual: más colorante, más absorbancia |
| Resultado | Blanco: A = −0,003 ± 0,001. Muestra con 15 gotas: A_B = 0,038 ± 0,001 (señal unas 30 veces mayor que la variación entre repeticiones) |
| ¿Se cumple? | **Sí** para el criterio de arriba: el equipo distingue la muestra del blanco. **No se logró** una curva lineal ni A ≥ 0,2: la absorbancia máxima fue 0,038 y 5 y 10 gotas dan casi lo mismo (ver limitaciones) |

### Curva con colorante (sensor real, promedio de 3 mediciones por punto)

| Gotas | A_R | A_G | A_B | Nota |
|---|---|---|---|---|
| 0 (agua) | −0,003 | −0,003 | −0,003 | Blanco |
| 5 | 0,017 | 0,031 | 0,031 | |
| 10 | 0,016 | 0,031 | 0,031 | |
| 15 | 0,013 | 0,034 | 0,038 | |
| 20 | 0,010 | 0,008 | 0,007 | Descartado: el montaje se movió |

No se calculó R²: la curva no es lineal en este montaje casero (parte de la luz vuelve al sensor sin atravesar la
muestra). La cubeta de 1 cm y la caja oscura de la caja v2 apuntan a corregir eso. Los puntos de 20 a 40 gotas
de la planilla son una tendencia, no mediciones.

### Datos crudos (Monitor Serie, `FUENTE=REAL`)

```
BLANCO R=635 G=797 B=1092 C=2680
0 gotas:
MUESTRA;R=642;G=805;B=1103;C=2709;A_R=-0.0045;A_G=-0.0044;A_B=-0.0047;FUENTE=REAL
MUESTRA;R=639;G=801;B=1097;C=2694;A_R=-0.0022;A_G=-0.0021;A_B=-0.0023;FUENTE=REAL
MUESTRA;R=638;G=800;B=1097;C=2693;A_R=-0.0020;A_G=-0.0019;A_B=-0.0021;FUENTE=REAL
5 gotas:
MUESTRA;R=610;G=741;B=1015;C=2511;A_R=0.0178;A_G=0.0315;A_B=0.0314;FUENTE=REAL
MUESTRA;R=612;G=744;B=1020;C=2521;A_R=0.0159;A_G=0.0297;A_B=0.0297;FUENTE=REAL
MUESTRA;R=611;G=742;B=1016;C=2512;A_R=0.0172;A_G=0.0310;A_B=0.0310;FUENTE=REAL
10 gotas:
MUESTRA;R=613;G=743;B=1020;C=2524;A_R=0.0153;A_G=0.0305;A_B=0.0296;FUENTE=REAL
MUESTRA;R=612;G=741;B=1017;C=2518;A_R=0.0164;A_G=0.0315;A_B=0.0307;FUENTE=REAL
MUESTRA;R=611;G=740;B=1016;C=2514;A_R=0.0171;A_G=0.0321;A_B=0.0312;FUENTE=REAL
15 gotas:
MUESTRA;R=618;G=738;B=1003;C=2500;A_R=0.0121;A_G=0.0335;A_B=0.0369;FUENTE=REAL
MUESTRA;R=617;G=737;B=1002;C=2498;A_R=0.0127;A_G=0.0336;A_B=0.0373;FUENTE=REAL
MUESTRA;R=615;G=736;B=999;C=2491;A_R=0.0141;A_G=0.0347;A_B=0.0384;FUENTE=REAL
20 gotas (descartado, el montaje se movió):
MUESTRA;R=622;G=784;B=1077;C=2642;A_R=0.0093;A_G=0.0069;A_B=0.0059;FUENTE=REAL
MUESTRA;R=620;G=781;B=1072;C=2630;A_R=0.0109;A_G=0.0089;A_B=0.0078;FUENTE=REAL
MUESTRA;R=621;G=783;B=1076;C=2639;A_R=0.0099;A_G=0.0077;A_B=0.0063;FUENTE=REAL
```

Lecciones: volver a calibrar con la muestra puesta borra el blanco (A vuelve a 0); sostener el montaje con la mano o
dejar entrar luz da absorbancias negativas; cualquier movimiento pesa más que el colorante.

## Prueba con datos simulados (procesamiento en la XIAO; respaldo, no obligatoria)

El computador hace de sensor (`software/simulador/simulador.html`) y la XIAO procesa los valores.
**Datos simulados, no mediciones de una muestra real.** Comprueba que el firmware calibra, calcula la
absorbancia y reacciona a las fallas.

| Campo | Contenido |
|---|---|
| Requerimiento | La XIAO calcula la absorbancia de una muestra respecto de un blanco y la muestra en la pantalla |
| Criterio de aceptación | La absorbancia de la XIAO coincide con la calculada de forma independiente (diferencia < 0,005); la absorbancia crece linealmente con la concentración simulada (R² > 0,99); las fallas producen un mensaje de error sin detener el equipo |
| Procedimiento | Calibrar con el blanco; curva de diluciones 0, 25, 50, 75, 100 %; 5 repeticiones; dato fuera de rango y comando incorrecto |
| Referencia | Cálculo A = log10(I₀/I) hecho en el computador a partir de los mismos valores |
| Resultado | _(completar: tabla del simulador, R², capturas de la pantalla y del registro)_ |
| ¿Se cumple? | _(sí / no)_ |

## Prueba B (evidencia previa): placa conforme a las reglas de diseño

| Campo | Contenido |
|---|---|
| Requerimiento | Placa de una cara en B.Cu, ancho y separación mínimos de 0,8 mm, apta para fresado CNC |
| Criterio de aceptación | DRC sin errores de ancho ni de separación y 100 % de las conexiones ruteadas |
| Procedimiento | DRC en KiCad con las reglas de 0,8 mm; revisión con multímetro de la placa soldada |
| Referencia | Reglas del enunciado de la Parte II |
| Resultado | 0 violaciones, 40/40 conexiones, 0 cortocircuitos (`electronica/outputs/fotometro_drc.png`); placa soldada sin cortos y con continuidad en las soldaduras |
| ¿Se cumple? | Sí |

## Verificación del montaje por partes

| Prueba | Resultado |
|---|---|
| Sensor solo, escáner I2C | 0x29 detectado |
| Pantalla sola, escáner I2C | 0x3C detectada |
| Sensor y pantalla juntos (protoboard) | 0x29 y 0x3C detectados |
| Placa + XIAO (J3), escáner I2C | Bus sano, sin errores de timeout |
| Sensor + pantalla en protoboard con la XIAO | Medición real: calibración con agua y absorbancia con colorante (ver Prueba A) |
| Placa + sensor por J5 | Sin resolver: el sensor no recibe señal por J5; la medición final se hizo en protoboard |
| Placa + pantalla por J4 | _(pendiente)_ |

## Condiciones no probadas

- Comparación con un espectrofotómetro de referencia.
- Caja cerrada (luz ambiente) y funcionamiento con batería (alimentación solo por USB-C).
