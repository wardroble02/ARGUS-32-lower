#include <Arduino.h>

// Pines Etapa 1
const int PIN_TRIG = 5;
const int PIN_ECHO = 18;
const int PIN_MOTOR = 19;

// Variables para temporización no bloqueante (millis)
unsigned long tiempoAnteriorSensor = 0;
unsigned long tiempoAnteriorMotor = 0;
bool estadoMotor = LOW;
long distanciaCm = 999;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_MOTOR, OUTPUT);
  digitalWrite(PIN_MOTOR, LOW);

  Serial.println("=== ARGUS-32: PRUEBA ETAPA 1 (ULTRASONIDO + VIBRACION) ===");
}

long medirDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracion = pulseIn(PIN_ECHO, HIGH, 25000); // Timeout 25ms (~4m)
  if (duracion == 0) return 999;
  return duracion * 0.034 / 2;
}

void loop() {
  unsigned long ahora = millis();

  // 1. Leer distancia cada 100 ms
  if (ahora - tiempoAnteriorSensor >= 100) {
    tiempoAnteriorSensor = ahora;
    distanciaCm = medirDistancia();
    Serial.print("Distancia: ");
    Serial.print(distanciaCm);
    Serial.println(" cm");
  }

  // 2. Controlar cadencia del motor según la distancia
  if (distanciaCm > 80) {
    // Lejos: motor apagado
    digitalWrite(PIN_MOTOR, LOW);
    estadoMotor = LOW;
  } 
  else if (distanciaCm <= 30) {
    // Muy cerca (Peligro): vibración continua
    digitalWrite(PIN_MOTOR, HIGH);
    estadoMotor = HIGH;
  } 
  else {
    // Rango intermedio (31 cm a 80 cm): pulso proporcional
    // A 80 cm parpadea cada 600ms; a 31 cm cada 80ms
    unsigned long intervalo = map(distanciaCm, 31, 80, 80, 600);
    if (ahora - tiempoAnteriorMotor >= intervalo) {
      tiempoAnteriorMotor = ahora;
      estadoMotor = !estadoMotor;
      digitalWrite(PIN_MOTOR, estadoMotor);
    }
  }
}