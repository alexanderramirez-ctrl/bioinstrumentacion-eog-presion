/*
  Prueba estatica de la placa SENSOR DE PRESION - Arduino UNO
  ------------------------------------------------------------
  Deja fijos los CD4051 en el estado que elijas para medir con el
  multimetro con calma. Mismas conexiones que mapa_presion.ino:
    D2 FIL_A, D3 FIL_B, D4 FIL_C, D5 COL_A, D6 COL_B, A0 VSAL

  Comandos por Monitor Serie (115200, "Sin ajuste de linea" o "Nueva linea"):
    0      -> todas las filas apagadas (C=0, canales X0..X3 = GND)
    1..4   -> enciende solo la fila F1..F4
    a..d   -> selecciona la columna C1..C4 en el mux de salida
    m      -> alterna el monitoreo continuo de A0 (cada 0.5 s)
    ?      -> muestra el estado actual
*/

const uint8_t PIN_FIL_A = 2;
const uint8_t PIN_FIL_B = 3;
const uint8_t PIN_FIL_C = 4;
const uint8_t PIN_COL_A = 5;
const uint8_t PIN_COL_B = 6;
const uint8_t PIN_VSAL  = A0;

int8_t filaActual = -1;   // -1 = todas apagadas
uint8_t colActual = 0;
bool monitoreo = true;

void ponerFila(int8_t fila) {          // fila 0..3 -> canal 4..7 ; -1 -> canal 0 (GND)
  filaActual = fila;
  if (fila < 0) {
    digitalWrite(PIN_FIL_A, LOW);
    digitalWrite(PIN_FIL_B, LOW);
    digitalWrite(PIN_FIL_C, LOW);
  } else {
    digitalWrite(PIN_FIL_A, fila & 1);
    digitalWrite(PIN_FIL_B, (fila >> 1) & 1);
    digitalWrite(PIN_FIL_C, HIGH);
  }
}

void ponerColumna(uint8_t col) {        // col 0..3 -> canal 3..0 (X3=OUT1 ... X0=OUT4)
  colActual = col;
  uint8_t ch = 3 - col;
  digitalWrite(PIN_COL_A, ch & 1);
  digitalWrite(PIN_COL_B, (ch >> 1) & 1);
}

void mostrarEstado() {
  Serial.println(F("----------------------------------------"));
  if (filaActual < 0) {
    Serial.println(F("Filas: TODAS APAGADAS (U1 canal X0, C=0)"));
    Serial.println(F("  Esperado: F1..F4 = 0 V"));
  } else {
    Serial.print(F("Fila encendida: F")); Serial.print(filaActual + 1);
    Serial.print(F("  (U1 canal X")); Serial.print(filaActual + 4);
    Serial.println(F(", C=1)"));
    Serial.print(F("  Esperado: F")); Serial.print(filaActual + 1);
    Serial.println(F(" = ~0.49 V, las otras filas = 0 V"));
  }
  Serial.print(F("Columna en el mux: C")); Serial.print(colActual + 1);
  Serial.print(F("  (U2 canal X")); Serial.print(3 - colActual);
  Serial.print(F(", OUT")); Serial.print(colActual + 1); Serial.println(F(")"));
  Serial.print(F("Pines: D2(A)=")); Serial.print(digitalRead(PIN_FIL_A));
  Serial.print(F(" D3(B)="));       Serial.print(digitalRead(PIN_FIL_B));
  Serial.print(F(" D4(C)="));       Serial.print(digitalRead(PIN_FIL_C));
  Serial.print(F(" | D5(COL_A)=")); Serial.print(digitalRead(PIN_COL_A));
  Serial.print(F(" D6(COL_B)="));   Serial.println(digitalRead(PIN_COL_B));
  Serial.println(F("Comandos: 0 apagar filas | 1-4 fila | a-d columna | m monitoreo | ? estado"));
  Serial.println(F("----------------------------------------"));
}

void setup() {
  pinMode(PIN_FIL_A, OUTPUT);
  pinMode(PIN_FIL_B, OUTPUT);
  pinMode(PIN_FIL_C, OUTPUT);
  pinMode(PIN_COL_A, OUTPUT);
  pinMode(PIN_COL_B, OUTPUT);
  analogReference(DEFAULT);
  Serial.begin(115200);
  ponerFila(-1);          // arranca con todas las filas apagadas
  ponerColumna(0);
  delay(200);
  Serial.println(F("Prueba estatica - placa SENSOR DE PRESION"));
  mostrarEstado();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r' || c == ' ') continue;
    if (c == '0')                    { ponerFila(-1);          mostrarEstado(); }
    else if (c >= '1' && c <= '4')   { ponerFila(c - '1');     mostrarEstado(); }
    else if (c >= 'a' && c <= 'd')   { ponerColumna(c - 'a');  mostrarEstado(); }
    else if (c >= 'A' && c <= 'D')   { ponerColumna(c - 'A');  mostrarEstado(); }
    else if (c == 'm' || c == 'M')   { monitoreo = !monitoreo;
                                       Serial.println(monitoreo ? F("Monitoreo ON") : F("Monitoreo OFF")); }
    else if (c == '?')               { mostrarEstado(); }
    else { Serial.print(F("Comando no valido: ")); Serial.println(c); }
  }

  static uint32_t t = 0;
  if (monitoreo && millis() - t >= 500) {
    t = millis();
    uint32_t s = 0;
    analogRead(PIN_VSAL);
    for (uint8_t i = 0; i < 32; i++) s += analogRead(PIN_VSAL);
    float n = s / 32.0;
    Serial.print(F("F")); if (filaActual < 0) Serial.print(F("-")); else Serial.print(filaActual + 1);
    Serial.print(F(" C")); Serial.print(colActual + 1);
    Serial.print(F("  A0 = ")); Serial.print(n, 1);
    Serial.print(F(" cuentas = ")); Serial.print(n * 5.0 / 1023.0, 3);
    Serial.println(F(" V"));
  }
}
