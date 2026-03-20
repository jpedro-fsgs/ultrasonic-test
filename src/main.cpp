#include <Arduino.h>

#define TRIG 5
#define ECHO 18
#define BUZZER 25

const float MIN_DISTANCE_CM = 5.0;
const float MAX_DISTANCE_CM = 100.0;
const unsigned long MIN_BEEP_INTERVAL_MS = 80;
const unsigned long MAX_BEEP_INTERVAL_MS = 1000;
const unsigned long BEEP_ON_TIME_MS = 40;

unsigned long lastBeepTime = 0;

unsigned long distanceToBeepInterval(float distanceCm) {
  float clamped = constrain(distanceCm, MIN_DISTANCE_CM, MAX_DISTANCE_CM);
  long interval = map((long)clamped,
                      (long)MIN_DISTANCE_CM,
                      (long)MAX_DISTANCE_CM,
                      (long)MIN_BEEP_INTERVAL_MS,
                      (long)MAX_BEEP_INTERVAL_MS);
  return (unsigned long)interval;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  long duration;
  float distance;

  // Garante TRIG desligado
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  // Envia pulso de 10us
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  // Lê o tempo do ECHO (com timeout de segurança)
  duration = pulseIn(ECHO, HIGH, 30000); // 30ms timeout

  // Se não detectou nada
  if (duration == 0) {
    Serial.println("Sem leitura");
    digitalWrite(BUZZER, LOW);
  } else {
    // Calcula distância em cm
    distance = duration * 0.0343 / 2;

    Serial.print("Distancia: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Quanto menor a distancia, menor o intervalo entre bips.
    unsigned long beepInterval = distanceToBeepInterval(distance);
    unsigned long now = millis();

    if (now - lastBeepTime >= beepInterval) {
      digitalWrite(BUZZER, HIGH);
      delay(BEEP_ON_TIME_MS);
      digitalWrite(BUZZER, LOW);
      lastBeepTime = now;
    }
  }

  delay(30);
}