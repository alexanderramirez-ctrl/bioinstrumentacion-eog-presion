# Etapa 2 · Filtro pasa bajas

[← Etapa 1: Bioamplificación](../01-bioamplificacion) · [Portada](../../README.md) · [Etapa 3: Amplificación y offset →](../03-amplificacion-y-offset)

Segunda etapa de la cadena de EOG. Recibe la salida del bioamplificador y elimina lo que está por encima de la banda útil del EOG: ruido de alta frecuencia, actividad muscular e interferencia de la red eléctrica de 60 Hz. Deja pasar la señal **sin modificar su amplitud ni su nivel DC**, porque la posición de la mirada se codifica justamente en ese nivel casi continuo.

## Cómo funciona

Filtro **Sallen-Key pasa bajas de segundo orden** con ganancia unitaria, montado sobre un amplificador del LM324.

| Elemento | Bornera | Valor | Función |
|---|---|---|---|
| **R1** | Z1 | 150 kΩ | Resistencia de entrada, desde la salida del bioamplificador. |
| **R2** | Z2 | 150 kΩ | Segunda resistencia, hacia la entrada no inversora. |
| **C1** | Z3 | 22 nF | Capacitor de la entrada no inversora a tierra. |
| **C2** | Z4 | 47 nF | Capacitor de realimentación, desde la salida al nodo entre R1 y R2. Da la forma de segundo orden a la respuesta. |
| **Rf** | Rf1 | 300 kΩ | Resistencia entre la salida y la entrada inversora. El amplificador trabaja como seguidor (ganancia 1). Como Rf = R1 + R2, las dos entradas ven la misma resistencia en DC y la corriente de polarización no genera offset. |

**Frecuencia de corte**

```
fc = 1 / (2π · √(R1·R2·C1·C2)) = 1 / (2π · 150 kΩ · √(22 nF · 47 nF)) ≈ 33.0 Hz
```

**Factor de calidad**

```
Q = √(R1·R2·C1·C2) / ((R1 + R2) · C1) ≈ 0.73
```

Q queda muy cerca de 0.707, el valor de un filtro **Butterworth**: la banda de paso es plana, sin pico de resonancia.

**Por qué 33 Hz:** el EOG tiene su información por debajo de unos 30 Hz. Con el corte en 33 Hz la señal útil pasa intacta, y a 60 Hz la interferencia de la red ya queda atenuada unas **3.4 veces (≈ −10.6 dB)**. La pendiente después del corte es de −40 dB por década.

**Componentes en borneras:** todos los componentes que fijan la respuesta están montados en borneras de tornillo, así que la frecuencia de corte se puede cambiar sin desoldar.

## Esquemático

<p align="center">
  <img src="imagenes/esquematico.svg" alt="Esquemático del filtro pasa bajas Sallen-Key" width="100%">
</p>

## PCB

| Vista superior | Vista inferior (cobre) |
|---|---|
| <img src="imagenes/pcb-3d-superior.png" alt="PCB, vista superior"> | <img src="imagenes/pcb-3d-inferior.png" alt="PCB, vista inferior"> |

<p align="center">
  <img src="imagenes/pcb-3d-perspectiva.png" alt="PCB en perspectiva" width="80%">
</p>

> Las borneras usan la huella `TerminalBlock_MaiXu_MX126-5.0-02P_1x02_P5.00mm`. KiCad no publica un modelo 3D para esa referencia, así que en las vistas se muestra el de una bornera Phoenix MKDS del mismo paso (5.00 mm) como representación.

## Conectores

| Conector | Pines | Uso |
|---|---|---|
| **J2** (entrada) | VCC · VEE · GND · V_OUT | Alimentación y señal que llega del [bioamplificador](../01-bioamplificacion). |
| **J4** (salida) | V_OUT2 · GND · VEE · VCC | Señal filtrada y alimentación hacia la [etapa 3](../03-amplificacion-y-offset). |
| **J1 / J5 / J3** | — | Puntos de prueba de la entrada, de la salida y de tierra. |

## Archivos

Proyecto de KiCad en [`kicad/`](kicad): esquemático (`.kicad_sch`), PCB (`.kicad_pcb`) y proyecto (`.kicad_pro`).
