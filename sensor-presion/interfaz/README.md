# Interfaz visual del mapa de presión

[← Sensor de presión](../README.md)

Página web que muestra el mapa de presión 4×4 en tiempo real a partir de los datos que envía el Arduino por USB. Es un solo archivo, [`mapa_calor_presion.html`](mapa_calor_presion.html): no requiere instalar nada.

<p align="center">
  <img src="captura-demo.png" alt="Interfaz del mapa de presión en modo demo" width="100%">
</p>

## Cómo usarla

1. Cargar en el Arduino el programa [`mapa_presion`](../firmware/mapa_presion/mapa_presion.ino). Sirven sus dos formatos de salida: la matriz legible (`MODO_CSV 0`) y la línea CSV (`MODO_CSV 1`).
2. **Cerrar el Monitor Serie del Arduino IDE.** Solo un programa a la vez puede usar el puerto.
3. Descargar `mapa_calor_presion.html` y abrirlo con **Google Chrome o Microsoft Edge** de escritorio. Estos navegadores incluyen Web Serial, la función que permite leer el puerto USB desde una página.
4. Hacer clic en **Conectar Arduino** y elegir el puerto del Arduino. La velocidad es de 115200 baudios.

Sin Arduino, el botón **Modo demo** genera datos simulados para probar la interfaz.

## Funciones

| Panel | Qué muestra o hace |
|---|---|
| **Mapa** | Mapa de calor de las 16 celdas, con el valor de cada una en mmHg. Las celdas por encima de 100 mmHg, fuera del rango calibrado, se marcan con borde ámbar. |
| **Lectura actual** | Presión máxima y la celda donde ocurre, promedio de las 16 celdas, número de celdas activas (≥ 2 mmHg) y cuadros por segundo recibidos. |
| **Celda seleccionada** | Al hacer clic en una celda, muestra su valor y su historial de los últimos 60 segundos. |
| **Escala de color** | Fija en 0–100, 0–50 o 0–25 mmHg, o automática según el máximo actual. |
| **Vista** | Suavizado entre celdas (interpolación bilineal), mostrar u ocultar valores, centro de presión (promedio de las posiciones de las celdas ponderado por su presión) e inversión horizontal o vertical para que el mapa coincida con la orientación física del tapete. |
| **Sesión** | Pausar la vista sin perder datos y **grabar un CSV** con el tiempo y las 16 presiones de cada cuadro. |

> La página carga sus tipografías desde Google Fonts. Sin internet funciona igual, con la tipografía del sistema.
