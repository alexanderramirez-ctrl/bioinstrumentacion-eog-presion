/*
  Mapa de presion 4x4 con velostat - Arduino UNO
  ------------------------------------------------
  Placa: SENSOR DE PRESION (CD4051 de filas U1, CD4051 de columnas U2,
         TIAs U6 TL084, inversor U8A, salida VSAL con clamp D1/D2).

  Conexiones (placa -> Arduino UNO):
    J2.1  +5V    -> 5V
    J2.2  GND    -> GND
    J2.3  FIL_A  -> D2   (U1 pin 11, A)
    J2.4  FIL_B  -> D3   (U1 pin 10, B)
    J2.5  FIL_C  -> D4   (U1 pin 9, C)  ** requiere cortar U1.9 de GND **
    J13.1 COL_A  -> D5   (U2 pin 11, A)
    J13.2 COL_B  -> D6   (U2 pin 10, B)
    J4.1  VSAL   -> A0
    (GND de la fuente +-V y GND del Arduino deben ser el mismo)

  Mapeo de canales segun el esquematico:
    Filas  : X4->F1, X5->F2, X6->F3, X7->F4  (C=1). Con C=0 se eligen
             X0..X3, que estan a GND -> todas las filas en 0 V (lectura de cero).
    Columnas: X0->OUT4, X1->OUT3, X2->OUT2, X3->OUT1 (orden invertido).

  Medicion ratiometrica: Vfila y el ADC salen del mismo +5V, asi que
  G_celda = (n/1023) / (K_DIV * RF)   [S], sin depender del valor exacto de 5V.
  Calibracion (Excel 5 capas, 2.25 cm^2):  G[mS] = b0 + b1 * P[mmHg]
*/

// ---------------- Pines ----------------
const uint8_t PIN_FIL_A = 2;
const uint8_t PIN_FIL_B = 3;
const uint8_t PIN_FIL_C = 4;
const uint8_t PIN_COL_A = 5;
const uint8_t PIN_COL_B = 6;
const uint8_t PIN_VSAL  = A0;

// ---------------- Hardware ----------------
const float RF    = 1000.0;    // ohm, resistencia de realimentacion de los TIAs
const float R_TOP = 30000.0;   // ohm, R9  (+5V -> VREF_DIV)
const float R_BOT = 3200.0;    // ohm, R11 (VREF_DIV -> GND)
const float K_DIV = R_BOT / (R_TOP + R_BOT);   // Vfila / 5V

// ---------------- Calibracion ----------------
const float B0_mS        = 0.75376;   // Calibracion!B6
const float B1_mS_mmHg   = 0.037426;  // Calibracion!B5
const float G_MIN_mS     = 0.20;      // por debajo: sin contacto -> P = 0
const float P_MAX_mmHg   = 100.0;     // rango calibrado

// ---------------- Tiempos ----------------
// Asentamiento del TIA tras cambiar de fila: ~6*RF*CF.
// CF = 10 uF -> 60 ms ; CF = 1 uF -> 8 ms
const uint16_t T_ASENT_MS = 60;
const uint32_t T_PROM_US  = 16667;    // 1 periodo de 60 Hz (usar 20000 si la red es de 50 Hz)

// ---------------- Salida ----------------
// 1: una linea CSV con 16 valores (mmHg) por cuadro, para Python/Excel/Serial Plotter
// 0: matriz legible en el Monitor Serie
#define MODO_CSV 0

float cero[4];        // lectura con todas las filas en 0 V (cuentas ADC)
float crudo[4][4];    // [fila][columna] en cuentas ADC
float presion[4][4];  // [fila][columna] en mmHg

// ---------- Seleccion de canales ----------
void seleccionarFila(uint8_t fila) {          // fila 0..3 -> canal 4..7
  digitalWrite(PIN_FIL_A, fila & 1);
  digitalWrite(PIN_FIL_B, (fila >> 1) & 1);
  digitalWrite(PIN_FIL_C, HIGH);
}

void apagarFilas() {                          // canal 0..3 = GND
  digitalWrite(PIN_FIL_A, LOW);
  digitalWrite(PIN_FIL_B, LOW);
  digitalWrite(PIN_FIL_C, LOW);
}

void seleccionarColumna(uint8_t col) {        // col 0..3 -> canal 3..0
  uint8_t ch = 3 - col;
  digitalWrite(PIN_COL_A, ch & 1);
  digitalWrite(PIN_COL_B, (ch >> 1) & 1);
}

// Lee las 4 columnas promediando durante un periodo de red completo.
// Recorre las columnas en ronda para que cada una quede muestreada
// uniformemente a lo largo de todo el periodo (rechaza 60 Hz).
void leerColumnas(float salida[4]) {
  uint32_t suma[4] = {0, 0, 0, 0};
  uint16_t n[4]    = {0, 0, 0, 0};
  uint8_t col = 0;
  uint32_t t0 = micros();
  while (micros() - t0 < T_PROM_US) {
    seleccionarColumna(col);
    delayMicroseconds(20);          // asentamiento del mux + inversor
    analogRead(PIN_VSAL);           // descarta: carga el capacitor de muestreo
    suma[col] += analogRead(PIN_VSAL);
    n[col]++;
    col = (col + 1) & 3;
  }
  for (uint8_t j = 0; j < 4; j++) salida[j] = (float)suma[j] / n[j];
}

float cuentasAPresion(float cuentas) {
  if (cuentas < 0) cuentas = 0;
  float G_mS = 1000.0 * (cuentas / 1023.0) / (K_DIV * RF);
  if (G_mS < G_MIN_mS) return 0.0;
  float P = (G_mS - B0_mS) / B1_mS_mmHg;
  if (P < 0) P = 0;
  return P;
}

void setup() {
  pinMode(PIN_FIL_A, OUTPUT);
  pinMode(PIN_FIL_B, OUTPUT);
  pinMode(PIN_FIL_C, OUTPUT);
  pinMode(PIN_COL_A, OUTPUT);
  pinMode(PIN_COL_B, OUTPUT);
  analogReference(DEFAULT);         // 5V: medicion ratiometrica
  apagarFilas();
  Serial.begin(115200);
}

void loop() {
  // 1) Cero: todas las filas en 0 V -> offset de cada TIA con la carga actual
  apagarFilas();
  delay(T_ASENT_MS);
  leerColumnas(cero);

  // 2) Barrido de filas
  for (uint8_t i = 0; i < 4; i++) {
    seleccionarFila(i);
    delay(T_ASENT_MS);
    leerColumnas(crudo[i]);
  }
  apagarFilas();

  // 3) Conversion a presion
  for (uint8_t i = 0; i < 4; i++)
    for (uint8_t j = 0; j < 4; j++)
      presion[i][j] = cuentasAPresion(crudo[i][j] - cero[j]);

  // 4) Envio
#if MODO_CSV
  for (uint8_t i = 0; i < 4; i++)
    for (uint8_t j = 0; j < 4; j++) {
      Serial.print(presion[i][j], 1);
      Serial.print((i == 3 && j == 3) ? '\n' : ',');
    }
#else
  Serial.println(F("        C1      C2      C3      C4   [mmHg]"));
  for (uint8_t i = 0; i < 4; i++) {
    Serial.print(F("F")); Serial.print(i + 1); Serial.print(F(" "));
    for (uint8_t j = 0; j < 4; j++) {
      float p = presion[i][j];
      if (p > P_MAX_mmHg) Serial.print(F("  >100* "));
      else { Serial.print(F("  ")); Serial.print(p, 1); Serial.print(p < 10 ? F("    ") : F("   ")); }
    }
    Serial.println();
  }
  Serial.println();
#endif
}
