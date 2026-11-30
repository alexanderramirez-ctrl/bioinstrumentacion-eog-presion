# Etapa 3 · Amplificación y offset

[← Etapa 2: Filtro pasa bajas](../02-filtro-pasa-bajas) · [Portada](../../README.md) · [Sensor de presión →](../../sensor-presion)

Última etapa de la cadena de EOG. A la salida del filtro, la señal de la mirada (20–50 mV) viaja montada sobre un offset DC de **300–400 mV** que aportan los electrodos y que cambia en cada sesión. Si se amplificara tal cual, el offset saturaría la salida. Esta etapa **resta la mayor parte de ese offset y amplifica 40 veces en un solo paso**, dejando la señal en el rango de voltios alrededor de una línea base que se ajusta con un trimmer.

## Cómo funciona

Un TL072 con sus dos amplificadores, alimentado con **±5 V**:

| Bloque | Componentes | Función |
|---|---|---|
| **Referencia ajustable** | R3, R4 (39 kΩ) · TR1 (trimmer multivuelta 3296W, 10 kΩ) | Divisor entre VCC y VEE. El cursor del trimmer entrega un voltaje VC entre unos **−0.6 V y +0.6 V**. R3 y R4 limitan el recorrido a la zona útil, así cada vuelta del trimmer da un ajuste fino. |
| **Seguidor** | U1B | Copia VC con impedancia de salida casi nula. Sin él, la resistencia del trimmer se sumaría a R6 y cambiaría la ganancia. |
| **Amplificador no inversor con referencia desplazada** | U1A · R5 (39 kΩ) · R6 (1 kΩ) | La señal entra por la entrada no inversora. R6, en lugar de ir a tierra, va a VC. |
| **Aislamiento de salida** | R9 (100 Ω) | Separa la salida del op-amp de la capacitancia del cable y de la punta del osciloscopio para evitar oscilaciones. |

Por superposición, la salida es:

```
Vout = (1 + R5/R6) · Vin − (R5/R6) · VC
     = 40 · Vin − 39 · VC
     = 40 · (Vin − VC) + VC
```

En palabras: la etapa **resta VC a la entrada, amplifica la diferencia por 40 y vuelve a sumar VC**. El offset nunca se amplifica por separado, porque dentro del lazo la entrada inversora sigue a la no inversora. Así ningún nodo interno se acerca a la saturación.

### Dónde poner la línea base

Con ±5 V el TL072 no llega a los rieles: su salida satura alrededor de **±3.5 V**. Por eso la línea base es ajustable y no fija: hay que dejar espacio para que la señal se mueva en ambos sentidos sin recortarse. Con ganancia 40, las excursiones esperadas son:

| Evento | Amplitud a la entrada | Excursión a la salida |
|---|---|---|
| Mirada hacia arriba | 30–50 mV | +1.2 a +2.0 V |
| Parpadeo | 20–30 mV | +0.8 a +1.2 V |
| Mirada hacia abajo | 30–40 mV | −1.2 a −1.6 V |

Una línea base de **0.5 V** mantiene todos los eventos dentro del rango: el pico más alto llega a +2.5 V y el más bajo a −1.1 V, con al menos 1 V de margen antes de saturar. En las pruebas se usaron distintas líneas base para comprobar que el ajuste de offset funcionara en todo su recorrido.

**Ejemplo** con 350 mV de offset y la línea base en 0.5 V:

```
VC = (40 · 0.35 − 0.5) / 39 ≈ 0.346 V
```

La diferencia que se amplifica es de unos 12.5 mV, que a la salida son los 0.5 V de la línea base. Sobre ella, parpadeos y movimientos de la mirada aparecen con las excursiones de la tabla.

### Rango del trimmer

Con ±5 V, el recorrido teórico del cursor es:

```
VC = ±5 V · TR1 / (R3 + TR1 + R4) = ±5 · 10k / 88k ≈ ±0.57 V
```

En la placa se midió **±0.62 V**. La diferencia (≈ 9 %) se debe a la tolerancia del trimmer: el 3296W tiene ±10 % en su resistencia total, y un trimmer de 11 kΩ con las mismas resistencias de 39 kΩ da exactamente ±0.62 V.

Ese rango cubre con margen el ajuste necesario: para offsets de 300 a 400 mV y una línea base de 0.5 V, VC va de 0.30 a 0.40 V.

## Ajuste en cada sesión

1. Conectar la salida (VOUTAC) al osciloscopio con **acoplamiento DC**.
2. Con el sujeto mirando al frente, girar TR1 hasta llevar la línea base al nivel deseado (por ejemplo, 0.5 V).
3. Si el offset de los electrodos cambia durante la sesión, retocar el trimmer.

## Esquemático

<p align="center">
  <img src="imagenes/esquematico.svg" alt="Esquemático de la etapa de amplificación y offset" width="100%">
</p>

## PCB

| Vista superior | Vista inferior (cobre) |
|---|---|
| <img src="imagenes/pcb-3d-superior.png" alt="PCB, vista superior"> | <img src="imagenes/pcb-3d-inferior.png" alt="PCB, vista inferior"> |

<p align="center">
  <img src="imagenes/pcb-3d-perspectiva.png" alt="PCB en perspectiva" width="80%">
</p>

## Conectores

| Conector | Pines | Uso |
|---|---|---|
| **J1** (entrada) | VCC · GND · VEE · VOUT | Alimentación y señal que llega del [filtro pasa bajas](../02-filtro-pasa-bajas). |
| **J2** (salida) | VCC · GND · VEE · VOUTAC | Señal final hacia el osciloscopio. |

## Archivos

Proyecto de KiCad en [`kicad/`](kicad): esquemático (`.kicad_sch`), PCB (`.kicad_pcb`) y proyecto (`.kicad_pro`).

> **Antes de fabricar desde este archivo.** El DRC de KiCad marca dos conexiones que en el archivo del PCB no quedaron unidas:
> - un tramo de la pista de **VCC** en la cara superior (F.Cu) no se conecta con la pista de VCC de la cara inferior;
> - el pad de tierra de **C3** no queda unido al plano de tierra.
> - Ambos inconvenientes se solucionaron soldando un cable por debajo de la placa ya revelada para cada tramo no conectado.
>
