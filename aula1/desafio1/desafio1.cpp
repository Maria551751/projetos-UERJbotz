#include <Arduino.h>

// Desafio 1 - Aula 1: andar e girar
const int ESQ_PWM = 5;
const int ESQ_IN1 = 2;
const int ESQ_IN2 = 3;
const int DIR_PWM = 6;
const int DIR_IN1 = 4;
const int DIR_IN2 = 7;

const int VELOCIDADE = 200;
const int TEMPO_POR_CM = 10;
const int TEMPO_POR_GRAU = 8;

void parar() {
  analogWrite(ESQ_PWM, 0);
  analogWrite(DIR_PWM, 0);
}

void andar(int cm) {
  digitalWrite(ESQ_IN1, cm > 0);
  digitalWrite(ESQ_IN2, cm < 0);
  digitalWrite(DIR_IN1, cm > 0);
  digitalWrite(DIR_IN2, cm < 0);

  analogWrite(ESQ_PWM, VELOCIDADE);
  analogWrite(DIR_PWM, VELOCIDADE);
  delay(abs(cm) * TEMPO_POR_CM);
  parar();
}

void girar(int ang) {
  digitalWrite(ESQ_IN1, ang > 0);
  digitalWrite(ESQ_IN2, ang < 0);
  digitalWrite(DIR_IN1, ang < 0);
  digitalWrite(DIR_IN2, ang > 0);

  analogWrite(ESQ_PWM, VELOCIDADE);
  analogWrite(DIR_PWM, VELOCIDADE);
  delay(abs(ang) * TEMPO_POR_GRAU);
  parar();
}

void setup() {
  pinMode(ESQ_PWM, OUTPUT);
  pinMode(ESQ_IN1, OUTPUT);
  pinMode(ESQ_IN2, OUTPUT);
  pinMode(DIR_PWM, OUTPUT);
  pinMode(DIR_IN1, OUTPUT);
  pinMode(DIR_IN2, OUTPUT);
}

void loop() {
  andar(200);
  delay(2000);
  girar(90);
  delay(2000);
}
