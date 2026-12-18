#include <Arduino.h>

// Ajuste os pinos se o seu circuito usar outras ligações.
const int MOTOR_ESQ_PWM = 5;
const int MOTOR_ESQ_IN1 = 4;
const int MOTOR_ESQ_IN2 = 7;
const int MOTOR_DIR_PWM = 6;
const int MOTOR_DIR_IN1 = 10;
const int MOTOR_DIR_IN2 = 11;

// Encoders nos pinos de interrupção externa do Arduino Uno.
const int ENCODER_ESQ = 2;
const int ENCODER_DIR = 3;

const int sensores[] = {A0, A1, A2, A3, A4};
const int pesos[] = {-2, -1, 0, 1, 2};
const int QUANTIDADE_SENSORES = 5;
const int LIMIAR = 500;

const int VELOCIDADE_BASE = 120;
const int VELOCIDADE_MAXIMA = 255;

// Ganhos iniciais. Eles devem ser ajustados durante o teste.
const int KP = 35;
const int KI = 0;
const int KD = 20;
const int K_ENCODER = 8;

int erroAnterior = 0;
int integral = 0;
volatile long pulsosEsquerda = 0;
volatile long pulsosDireita = 0;
long pulsosEsquerdaAnterior = 0;
long pulsosDireitaAnterior = 0;
unsigned long ultimaLeitura = 0;

void contarEncoderEsquerdo() {
  pulsosEsquerda++;
}

void contarEncoderDireito() {
  pulsosDireita++;
}

void motor(int pwm, int in1, int in2, int velocidade) {
  velocidade = constrain(velocidade, -VELOCIDADE_MAXIMA, VELOCIDADE_MAXIMA);

  digitalWrite(in1, velocidade >= 0 ? HIGH : LOW);
  digitalWrite(in2, velocidade >= 0 ? LOW : HIGH);
  analogWrite(pwm, abs(velocidade));
}

int lerErroDaLinha() {
  long soma = 0;
  long total = 0;

  for (int i = 0; i < QUANTIDADE_SENSORES; i++) {
    int leitura = analogRead(sensores[i]);

    if (leitura > LIMIAR) {
      soma += (long)leitura * pesos[i];
      total += leitura;
    }
  }

  // Se perder a linha, continua procurando no último sentido conhecido.
  if (total == 0) {
    return erroAnterior;
  }

  return (int)((soma * 100) / total);
}

void seguirLinha() {
  if (millis() - ultimaLeitura < 20) {
    return;
  }
  ultimaLeitura = millis();

  int erro = lerErroDaLinha();

  integral = constrain(integral + erro, -1000, 1000);
  int derivada = erro - erroAnterior;
  int correcaoLinha = (KP * erro + KI * integral + KD * derivada) / 100;

  noInterrupts();
  long esquerda = pulsosEsquerda;
  long direita = pulsosDireita;
  interrupts();

  long velocidadeEsquerda = esquerda - pulsosEsquerdaAnterior;
  long velocidadeDireita = direita - pulsosDireitaAnterior;
  pulsosEsquerdaAnterior = esquerda;
  pulsosDireitaAnterior = direita;

  // Se um lado girar mais, reduz sua potência para manter o robô reto.
  int correcaoEncoder = K_ENCODER * (velocidadeEsquerda - velocidadeDireita);

  int comandoEsquerdo = VELOCIDADE_BASE + correcaoLinha - correcaoEncoder;
  int comandoDireito = VELOCIDADE_BASE - correcaoLinha + correcaoEncoder;

  motor(MOTOR_ESQ_PWM, MOTOR_ESQ_IN1, MOTOR_ESQ_IN2, comandoEsquerdo);
  motor(MOTOR_DIR_PWM, MOTOR_DIR_IN1, MOTOR_DIR_IN2, comandoDireito);

  erroAnterior = erro;
}

void setup() {
  pinMode(MOTOR_ESQ_PWM, OUTPUT);
  pinMode(MOTOR_ESQ_IN1, OUTPUT);
  pinMode(MOTOR_ESQ_IN2, OUTPUT);
  pinMode(MOTOR_DIR_PWM, OUTPUT);
  pinMode(MOTOR_DIR_IN1, OUTPUT);
  pinMode(MOTOR_DIR_IN2, OUTPUT);
  pinMode(ENCODER_ESQ, INPUT_PULLUP);
  pinMode(ENCODER_DIR, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_ESQ), contarEncoderEsquerdo,
                  RISING);
  attachInterrupt(digitalPinToInterrupt(ENCODER_DIR), contarEncoderDireito,
                  RISING);
}

void loop() {
  seguirLinha();
}
