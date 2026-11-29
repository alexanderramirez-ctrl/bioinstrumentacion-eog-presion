# Etapa 1 · Bioamplificación

[← Volver a la portada](../../README.md) · [Etapa 2: Filtro pasa bajas →](../02-filtro-pasa-bajas)

Primera etapa de la cadena de EOG. Capta la diferencia de potencial entre los electrodos supraorbital e infraorbital, rechaza el voltaje común a ambos (sobre todo la interferencia de la red eléctrica) y amplifica la diferencia unas **41 veces**. La señal sale con ganancia suficiente para que las etapas siguientes no agreguen ruido relevante.

## Cómo funciona

| Bloque | Componentes | Función |
|---|---|---|
| **Entradas protegidas** | R13, R14 (47 kΩ) · D1–D4 (1N4148) | Limitan la corriente hacia el paciente y hacia el circuito. Los diodos recortan cualquier sobrevoltaje en las entradas. |
| **Filtro RFI** | C5 (3.3 nF) · C6, C7 (100 pF) | Con las resistencias de 47 kΩ forma un filtro pasa bajas: ≈ 0.5 kHz para la señal diferencial y ≈ 34 kHz para el modo común. Impide que la radiofrecuencia se rectifique dentro de los op-amps. |
| **Etapa de entrada** | U2A, U2B (LM324) · R1, R2 (20 kΩ) · Rg (1 kΩ) | Dos seguidores con ganancia que forman la primera mitad de un amplificador de instrumentación de tres op-amps. Ganancia diferencial `1 + 2·20k/1k = 41`. La señal de modo común pasa con ganancia 1. |
| **Amplificador diferencial** | U2C · R3, R7, R8, R9 (10 kΩ) | Resta las dos salidas anteriores con ganancia 1 y elimina el modo común que queda. |
| **Detección de modo común** | R4, R5 (20 kΩ) · U1A (TL074) | Promedia las salidas de U2A y U2B para obtener el voltaje de modo común (VCM) y lo entrega por un seguidor. |
| **Blindaje activo** | R17 · borneras de los electrodos | Lleva VCM a la malla de los cables. Así la capacitancia del cable no convierte el ruido común en ruido diferencial. |
| **Redireccionamiento de tercer electrodo** | U1B · R6 (10 kΩ) · R10 (1 MΩ) · R11, R18 (500 kΩ) | Invierte VCM con ganancia −100 y lo inyecta al paciente por el tercer electrodo. Así cancela activamente el voltaje común del cuerpo. Las dos resistencias de 500 kΩ limitan la corriente por seguridad. |

**Ganancia total:** 41 × 1 ≈ **41**. Rg está montada en una bornera, así que la ganancia se puede cambiar sin desoldar.

## Esquemático

<p align="center">
  <img src="imagenes/esquematico.svg" alt="Esquemático del bioamplificador" width="100%">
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
| **R16 / R15** (borneras) | señal + malla | Electrodos superior o supraorbital (E_SUP, entrada V1) e inferior o infraorbital (E_INF, entrada V2), con su malla conectada al blindaje activo. Al mirar hacia arriba la salida se vuelve positiva. |
| **R12** (bornera) | señal + malla | Tercer electrodo (Hueso frontal o punto fpz). |
| **J1** | VCC · V1 · V2 · GND · VEE | Alimentación y puntos de prueba de las entradas después del filtro RFI. |
| **J2** | VOUT · VEE · GND · VCC | Salida hacia la [etapa 2](../02-filtro-pasa-bajas) y alimentación compartida. |
| **J3 / J4** | — | Puntos de prueba de VCM y de VOUT. |

## Archivos

Proyecto de KiCad en [`kicad/`](kicad): esquemático (`.kicad_sch`), PCB (`.kicad_pcb`) y proyecto (`.kicad_pro`).
