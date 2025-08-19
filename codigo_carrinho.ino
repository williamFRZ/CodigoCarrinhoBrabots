#include <SoftwareSerial.h>

// Pinos da Ponte H
#define ENA 10
#define IN1 9
#define IN2 8
#define IN3 7
#define IN4 6
#define ENB 5

// Pinos do HC-06 via SoftwareSerial
#define BT_RX 2  // RX do Arduino (vai no TX do HC-06)
#define BT_TX 3  // TX do Arduino (vai no RX do HC-06, com divisor)

SoftwareSerial bluetooth(BT_RX, BT_TX); // RX, TX

int velocidade = 200; // Velocidade inicial dos motores

void setup() {
  // Configura os pinos dos motores como saída
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Inicia a serial e bluetooth
  Serial.begin(9600);
  bluetooth.begin(9600);

  // Para os motores no início
  pararMotores();
}

void loop() {
  if (bluetooth.available()) {
    char comando = bluetooth.read();
    Serial.write(comando);  // Mostra comando no monitor serial (debug)

    switch (comando) {
      case 'F': moverFrente(); break;
      case 'B': moverTras(); break;
      case 'L': virarEsquerda(); break;
      case 'R': virarDireita(); break;
      case 'S': pararMotores(); break;
      case '+': aumentarVelocidade(); break;
      case '-': reduzirVelocidade(); break;
    }
  }
}

// Funções dos movimentos

void moverFrente() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, velocidade);
  analogWrite(ENB, velocidade);
}

void moverTras() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, velocidade);
  analogWrite(ENB, velocidade);
}

void virarEsquerda() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, velocidade);
  analogWrite(ENB, velocidade);
}

void virarDireita() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, velocidade);
  analogWrite(ENB, velocidade);
}

void pararMotores() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void aumentarVelocidade() {
  velocidade = min(255, velocidade + 25);
}

void reduzirVelocidade() {
  velocidade = max(100, velocidade - 25);
}
