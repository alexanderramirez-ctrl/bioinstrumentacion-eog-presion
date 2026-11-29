# Adquisición de EOG vertical y mapa de presión con velostat

Proyecto final de **Bioinstrumentación 1** · Ingeniería Biomédica · Universidad Autónoma de Occidente. Reúne dos sistemas diseñados, fabricados y probados en placas propias:

- **Electrooculografía (EOG) vertical, completamente analógica.** Una cadena de acondicionamiento capta el potencial córneo-retiniano con electrodos colocados encima y debajo del ojo, y lo lleva desde unos pocos milivoltios hasta el rango de voltios, para verlo en el osciloscopio. Los movimientos de la mirada hacia arriba y hacia abajo y los parpadeos se distinguen con claridad.
- **Matriz de sensores de presión 4×4 hecha con velostat.** Un tapete de 10 × 10 cm se lee celda por celda con una etapa de transimpedancia por columna y un Arduino UNO. Las lecturas se convierten a presión (mmHg) con una calibración propia.

<p align="center">
  <img src="docs/diagrama-general.svg" alt="Diagrama general: cadena EOG de tres etapas y cadena de lectura del mapa de presión 4×4" width="100%">
</p>

---

## Sistema 1 · EOG vertical

El EOG mide la diferencia de potencial que se produce cuando el ojo gira: la córnea es positiva respecto a la retina. Al mirar arriba o abajo, ese dipolo cambia el voltaje entre los dos electrodos. Como interesa conservar la información de la posición de la mirada, que es una señal casi continua, la cadena **no usa filtro pasa altas**. En su lugar, el offset se compensa de forma manual en la última etapa.

| Etapa | Qué hace | Carpeta |
|---|---|---|
| **1 · Bioamplificación** | Amplificador de instrumentación discreto con circuito de pierna derecha (DRL), filtro RFI en las entradas y ganancia ≈ 40. | [`eog/01-bioamplificacion`](eog/01-bioamplificacion) |
| **2 · Filtro pasa bajas** | Filtro Sallen-Key de ganancia unitaria con corte en 33 Hz. Limpia el ruido de alta frecuencia y reduce la interferencia de la red. | [`eog/02-filtro-pasa-bajas`](eog/02-filtro-pasa-bajas) |
| **3 · Amplificación y offset** | Amplificador no inversor de ganancia 40 con su referencia ajustable mediante un trimmer multivuelta. Resta parte del offset de los electrodos y deja la línea base en un nivel ajustable en cada sesión. | [`eog/03-amplificacion-y-offset`](eog/03-amplificacion-y-offset) |

**Resultado:** parpadeos y movimientos de la mirada de 20–50 mV a la salida del bioamplificador se ven en el osciloscopio como excursiones de **0.8 a 2 V** alrededor de la línea base elegida con el trimmer.

## Sistema 2 · Mapa de presión 4×4

El velostat es un polímero cargado con carbono cuya resistencia baja al comprimirlo. El tapete combina **5 capas de velostat** con 4 tiras de cinta de cobre de 1.5 cm por cara: las filas abajo y las columnas arriba. Cada cruce de fila y columna forma una celda sensora de 2.25 cm².

| Bloque | Qué hace |
|---|---|
| **Excitación de filas** | Un CD4051 activa una fila a la vez con ≈ 0.48 V, a través de seguidores de voltaje. La referencia sale del mismo +5 V del Arduino, así que la medición es ratiométrica y no depende del valor exacto de esa fuente. |
| **Transimpedancia** | Un amplificador TL084 por columna mantiene la columna en tierra virtual (método de potencial cero). Así se evita el *ghosting* entre celdas y la corriente de cada celda se convierte en voltaje con Rf = 1 kΩ en paralelo con 10 µF. |
| **Lectura y calibración** | Un segundo CD4051 multiplexa las columnas hacia un inversor con protección por diodos y luego al ADC del Arduino UNO. El firmware resta una lectura con todas las filas apagadas y convierte la conductancia a presión con el modelo **G = b0 + b1·P**, válido entre 0 y 100 mmHg. |

Todo el sistema está en [`sensor-presion`](sensor-presion): esquemático, PCB, firmware, caracterización del velostat e [interfaz visual](sensor-presion/interfaz) para ver el mapa en tiempo real.

---

## Videos

Los archivos originales están en la carpeta [`videos`](videos).

### EOG vertical

<!-- VIDEO: eog-1.mp4 -->


https://github.com/user-attachments/assets/565dc90b-0313-4e84-b9a1-27c932a54998


### Mapa de presión

<!-- VIDEO: velostat-1.mp4 -->


https://github.com/user-attachments/assets/6cf9b325-146e-401c-aa1e-81e27d556368


<!-- VIDEO: velostat-2.mp4 -->


https://github.com/user-attachments/assets/7b71dd86-1dd9-486c-9001-d41b6d426e22


## Estructura del repositorio

```
├── docs/                         diagrama general
├── eog/
│   ├── 01-bioamplificacion/      esquemático, PCB y descripción
│   ├── 02-filtro-pasa-bajas/
│   └── 03-amplificacion-y-offset/
├── sensor-presion/               esquemático, PCB, firmware y caracterización
└── videos/                       videos de funcionamiento
```

## Herramientas

- **KiCad** para los esquemáticos y los PCB.
- **Arduino IDE** con un Arduino UNO para el firmware del mapa de presión.
- **Excel** para la caracterización y la calibración del velostat.

## Autores

| Nombre | Código |
|---|---|
| Alexander Ramirez Ariza | 2241558 |
| Nicolás Páez Ramírez | 2240521 |
| Andrés Felipe Solís Delgado | 2240424 |

- **Profesor:** John Jairo Cabrera
- **Asignatura:** Bioinstrumentación 1
- **Programa:** Ingeniería Biomédica
- **Facultad:** Ingeniería y Ciencias Básicas
- **Universidad Autónoma de Occidente**
