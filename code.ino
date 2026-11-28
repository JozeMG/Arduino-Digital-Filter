//all code is writing in spanish, if you can read more about on english, go to readme.md on the repository
//this code contains a lowpass and highpass filter which command using buttons
// Pines

const int pinEntrada = A1;      // Entrada analógica (ADC)
const int pinBtnHP = A2;        // Botón pasa altas
const int pinBtnLP = A3;        // Botón pasa bajas
const int pinDAC = A0;          // Salida DAC real
const int LedR = 10;
const int LedV = 11;
const int LedA = 12;

// Variables de filtro
float x_actual = 0, x_anterior = 0;
float y_actual = 0, y_anterior = 0;

// Coeficientes para 10kHz cutoff, Fs = 20kHz (calculados)
const float a0_lp = 0.392;
const float a1_lp = 0.392;
const float b1_lp = 0.216;

// HPF
const float a0_hp = 0.696;
const float a1_hp = -0.696;
const float b1_hp = 0.216;

void setup() {
  pinMode(pinBtnHP, INPUT_PULLUP);
  pinMode(pinBtnLP, INPUT_PULLUP);
  pinMode(LedR, OUTPUT);
  pinMode(LedV, OUTPUT);
  pinMode(LedA, OUTPUT);
  analogWriteResolution(12); // DAC a 12 bits
}

void loop() {
  bool hp = digitalRead(pinBtnHP) == LOW;
  bool lp = digitalRead(pinBtnLP) == LOW;

  int lectura = analogRead(pinEntrada);
  x_actual = (float)lectura;

  if (hp && !lp) {
    y_actual = a0_hp * x_actual + a1_hp * x_anterior + b1_hp * y_anterior;
    digitalWrite(LedR, HIGH);
    digitalWrite(LedV, HIGH);
    digitalWrite(LedA, LOW);
  } else if (!hp && lp) {
    y_actual = a0_lp * x_actual + a1_lp * x_anterior + b1_lp * y_anterior;
    digitalWrite(LedR, LOW);
    digitalWrite(LedV, HIGH);
    digitalWrite(LedA, HIGH);
  } else if (hp && lp) {
    y_actual = x_actual;
    digitalWrite(LedR, HIGH);
    digitalWrite(LedV, HIGH);
    digitalWrite(LedA, HIGH);
  } else {
    y_actual = 0;
    digitalWrite(LedR, HIGH);
    digitalWrite(LedV, LOW);
    digitalWrite(LedA, LOW);
  }

  x_anterior = x_actual;
  y_anterior = y_actual;

  // Aplicar ganancia para evitar saturación
  float ganancia = 0.378;  // Puedes ajustar este valor
  y_actual *= ganancia;

  int salidaDAC = constrain((int)y_actual, 0, 4095);
  analogWrite(pinDAC, salidaDAC);

  delayMicroseconds(50);  // ~20kHz
}
