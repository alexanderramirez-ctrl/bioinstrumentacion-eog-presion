# Sensor de presión · Matriz 4×4 de velostat

[← Etapa 3 del EOG](../eog/03-amplificacion-y-offset) · [Portada](../README.md)

Tapete de 10 × 10 cm con 16 celdas sensoras que mide la distribución de presión sobre su superficie. Una placa de acondicionamiento lee celda por celda y un Arduino UNO convierte cada lectura a **mmHg** con una calibración propia, en un rango de **0 a 100 mmHg**.

## El tapete

El velostat (ADAFR-1361) es una lámina de polímero cargado con carbono cuya resistencia **disminuye al comprimirla**.

| Capa | Material |
|---|---|
| Base | Cartón |
| Filas | 4 tiras de cinta de cobre de 1.5 cm de ancho (F1–F4) |
| Elemento sensor | **5 láminas de velostat** continuas, sin recortar por celda |
| Columnas | 4 tiras de cinta de cobre de 1.5 cm, perpendiculares a las filas (C1–C4) |
| Cubierta | Cartón |

Cada cruce de una fila con una columna forma una celda de **1.5 × 1.5 cm (2.25 cm²)**. No hace falta recortar el velostat por celda: la corriente atraviesa el material en el espesor, que es mucho menor que la separación entre tiras, así que la fuga lateral entre celdas vecinas es despreciable. Apilar 5 láminas sube la resistencia en reposo y amplía el rango antes de que el material se sature.

## Cómo se lee la matriz

Se usa el **método de potencial cero**: se excita una fila a la vez y todas las columnas se mantienen en tierra virtual. Como no hay diferencia de voltaje entre columnas, la corriente no puede rodear por otras celdas (*ghosting*) y cada columna mide solo la celda del cruce con la fila activa.

| Bloque | Componentes | Función |
|---|---|---|
| **Referencia** | R9 (30 kΩ) · R11 (3.2 kΩ) · C12 (1 µF) · U4A (TL082) | Divisor desde los +5 V del Arduino: Vfila ≈ **0.48 V**, filtrado y entregado por un seguidor. Como la referencia y el ADC usan los mismos 5 V, la medición es **ratiométrica**: no depende del valor exacto de esa fuente. |
| **Selección de fila** | U1 (CD4051) · R3–R6 (100 kΩ) | El multiplexor conecta la referencia a una sola fila (canales X4–X7). Las filas no seleccionadas quedan en 0 V a través de las resistencias de 100 kΩ. |
| **Excitación de filas** | U5 (TL084) | Cuatro seguidores, uno por fila. Entregan la corriente de todas las celdas de la fila sin que caiga el voltaje. |
| **Transimpedancia** | U6 (TL084) · Rf = 1 kΩ ‖ Cf = 10 µF por columna | Cada columna entra a la entrada inversora de un TIA, que la mantiene en 0 V y convierte la corriente de la celda en voltaje: `Vout = −Vfila · Rf / Rcelda`. Cf (cerámico X7R) limita el ancho de banda a ≈ 16 Hz. Rf y Cf van en borneras (J5–J12). |
| **Selección de columna** | U2 (CD4051) | Lleva una de las cuatro salidas de los TIA a la salida. |
| **Inversor y protección** | U8A (TL082) · R2, R7 (100 kΩ) · R8 (1 kΩ) · D1, D2 (1N5819) | Invierte la señal (ganancia −1) para que sea positiva. Los diodos Schottky la recortan entre 0 y 5 V antes de llegar al ADC. |

Con estos valores, la salida va de ≈ 0.4 V con la celda en reposo a ≈ 2.1 V a 100 mmHg, y cada celda consume como máximo ≈ 2 mA.

### Conexión con el Arduino UNO

| Placa | Señal | Arduino UNO |
|---|---|---|
| J2.1 | +5 V (referencia y lógica de los CD4051) | 5V |
| J2.2 | GND | GND |
| J2.3 | FIL_A (U1, pin 11) | D2 |
| J2.4 | FIL_B (U1, pin 10) | D3 |
| J2.5 | FIL_C (U1, pin 9) | D4 |
| J13.1 | COL_A (U2, pin 11) | D5 |
| J13.2 | COL_B (U2, pin 10) | D6 |
| J4 | VSAL | A0 |

La alimentación de los op-amps (±V) entra por **J1**. Su tierra es la misma que la del Arduino.

> **Pin C de U1.** El firmware controla el pin C del multiplexor de filas (U1, pin 9) desde D4: con C = 1 elige una fila y con C = 0 pone todas las filas en 0 V para la lectura de cero. En el esquemático y en el PCB ese pin aparece conectado a GND. En la placa construida se separó de tierra y se unió con un cable al pin J2.5, que va a D4.

## Firmware

| Programa | Uso |
|---|---|
| [`firmware/mapa_presion`](firmware/mapa_presion/mapa_presion.ino) | Lee el mapa completo y lo envía por el puerto serie (115200 baudios), como matriz en mmHg o como una línea CSV de 16 valores. |
| [`firmware/prueba_filas`](firmware/prueba_filas/prueba_filas.ino) | Herramienta de diagnóstico: deja fijos los multiplexores en el estado que se elija desde el Monitor Serie, para medir la placa con el multímetro. |

En cada cuadro, `mapa_presion`:

1. **Lee el cero:** apaga todas las filas y mide las cuatro columnas. Esa lectura contiene el offset de cada TIA con la carga que tenga el tapete en ese momento.
2. **Barre las filas:** activa F1 a F4 una por una y espera a que el TIA se asiente (6·Rf·Cf ≈ 60 ms).
3. **Promedia contra la red:** en cada fila recorre las cuatro columnas en ronda durante un periodo completo de 60 Hz (16.7 ms), lo que cancela la interferencia de la red.
4. **Convierte a presión:** resta el cero, calcula la conductancia de la celda y aplica la calibración.

El mapa se actualiza unas **2.6 veces por segundo**.

## Calibración

Se caracterizó una celda de 2.25 cm² con 5 capas cargándola con masas de 2 a 300 g. La resistencia del velostat cae de forma no lineal con la presión, pero su **conductancia (G = 1/R) crece de forma prácticamente lineal**. Ese es el modelo que usa el firmware:

```
G (mS) = b0 + b1 · P (mmHg)      →      P = (G − b0) / b1
```

| Parámetro | Valor |
|---|---|
| b0 | 0.7538 mS |
| b1 | 0.03743 mS/mmHg |
| R² | 0.993 |
| Error RMS | 2.8 mmHg |
| Error máximo | 4.9 mmHg |
| Rango calibrado | 0 – 98 mmHg (1125 Ω a 233 Ω) |

<p align="center">
  <img src="imagenes/calibracion-velostat.png" alt="Curvas de calibración del velostat: resistencia y conductancia frente a presión" width="100%">
</p>

### Cómo se obtuvo

1. **Medición.** Para cada masa (de 0 a 300 g) se midió la resistencia de la celda 6 veces: 3 al ir cargando y 3 al ir descargando. La presión se calcula como `P = m·g / A`, con A = 2.25 cm².
2. **Conductancia.** No es una medición aparte: se calcula a partir de las mismas resistencias, `G = 1000 / R` (en mS).
3. **Ajuste.** Se hizo una regresión lineal por mínimos cuadrados de G frente a P con las 11 masas de 5 a 300 g. Los puntos de 0 y 2 g no entran al ajuste (columna *Usado en el ajuste* de la hoja *Datos*).
4. **Por qué conductancia y no resistencia.** Al comprimir el velostat aumenta el número de contactos entre sus partículas de carbono, que se comportan como caminos de corriente en paralelo; por eso la conductancia crece aproximadamente en proporción a la fuerza. Un primer ajuste polinomial en escala logarítmica (R² = 0.96) no servía en todo el rango, porque daba una curva que se devolvía por debajo de unos 250 Ω. El modelo lineal en conductancia es monótono y ajusta mejor (R² = 0.993).

**Limitaciones:**

- Se caracterizó una sola celda. Las otras 15 se asumen iguales.
- La histéresis entre carga y descarga llega hasta ≈ 14 % del fondo de escala, así que la lectura depende un poco de si la presión está subiendo o bajando.
- La presión calculada supone que la masa se reparte sobre los 2.25 cm² del cruce de cintas.

Los datos y el ajuste están en [`caracterizacion/`](caracterizacion):

- **`caracterizacion-velostat-5-capas.xlsx`:**
  - hoja *Datos*: mediciones de subida y bajada, presión e histéresis;
  - hoja *Calibracion*: conductancia, ajuste lineal, error de cada punto y tabla de conversión de resistencia a presión;
  - hoja *Graficas*: resistencia frente a presión, curva de calibración y conductancia frente a presión con su línea de tendencia.
- **`caracterizacion-velostat-1-capa.xlsx`:** caracterización inicial con una sola lámina. Se saturaba alrededor de 150 Ω por encima de 100–150 g, y eso motivó el paso a 5 capas.

## Interfaz visual

Una página web muestra el mapa de presión en tiempo real: lee el puerto USB del Arduino directamente desde Chrome o Edge, sin instalar nada. Incluye mapa de calor, historial por celda, centro de presión, modo demo y grabación de los datos en CSV.

<p align="center">
  <img src="interfaz/captura-demo.png" alt="Interfaz del mapa de presión" width="85%">
</p>

Instrucciones y detalle de las funciones en [`interfaz/`](interfaz).

## Esquemático

<p align="center">
  <img src="imagenes/esquematico.svg" alt="Esquemático de la placa de lectura del sensor de presión" width="100%">
</p>

## PCB

| Vista superior | Vista inferior (cobre) |
|---|---|
| <img src="imagenes/pcb-3d-superior.png" alt="PCB, vista superior"> | <img src="imagenes/pcb-3d-inferior.png" alt="PCB, vista inferior"> |

<p align="center">
  <img src="imagenes/pcb-3d-perspectiva.png" alt="PCB en perspectiva" width="80%">
</p>

## Archivos

| Carpeta | Contenido |
|---|---|
| [`kicad/`](kicad) | Esquemático, PCB y proyecto de KiCad. |
| [`firmware/`](firmware) | Programas del Arduino UNO. |
| [`caracterizacion/`](caracterizacion) | Datos y calibración del velostat. |
