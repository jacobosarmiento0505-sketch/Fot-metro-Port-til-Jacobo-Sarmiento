# Pruebas y validación

Registro de las pruebas de la Parte III. Cada prueba indica requerimiento, criterio de aceptación,
procedimiento, referencia, resultado y si se cumple.

## Prueba A (en vivo): el equipo mide la absorbancia de una muestra respecto de un blanco

| Campo | Contenido |
|---|---|
| Requerimiento | El equipo mide la absorbancia de una muestra coloreada respecto de un blanco |
| Criterio de aceptación | Con el blanco, A < 0,05 en R, G y B. Con la muestra coloreada, A ≥ 0,2 en el canal complementario al color |
| Procedimiento | Calibrar con agua; medir el agua de nuevo; medir agua con colorante de comida |
| Referencia | El blanco (agua) y la percepción visual: más colorante, más absorbancia |
| Resultado | _(completar con los valores medidos)_ |
| ¿Se cumple? | _(sí / no)_ |

### Curva de diluciones (completar)

| Concentración | A_R | A_G | A_B |
|---|---|---|---|
| 0 % (blanco) | | | |
| 25 % | | | |
| 50 % | | | |
| 75 % | | | |
| 100 % | | | |

### Repetibilidad: 5 mediciones de la misma muestra (completar)

| # | A_R | A_G | A_B |
|---|---|---|---|
| 1 | | | |
| 2 | | | |
| 3 | | | |
| 4 | | | |
| 5 | | | |

## Prueba con datos simulados (procesamiento en la XIAO)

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
| Placa + sensor por J5 | _(en diagnóstico; actualizar)_ |
| Placa + pantalla por J4 | _(pendiente)_ |

## Condiciones no probadas

- Comparación con un espectrofotómetro de referencia.
- Caja cerrada (luz ambiente) y funcionamiento con batería (alimentación solo por USB-C).
