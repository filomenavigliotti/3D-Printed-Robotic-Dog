#include <RPC.h>

#define TRIG_PIN 14
#define ECHO_PIN 13

void setup() {
  RPC.begin(); // Inizializza la comunicazione con il core M7
  Serial.begin(115200); 
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  long duration;
  float distance;

  // Trigger del sensore ad ultrasuoni
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Lettura della durata dell’eco
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.0343 / 2.0;

  // Stampa distanza sul serial monitor del core M4
  Serial.print("Distanza letta da M4: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Invia distanza al core M7
  RPC.call("distanzaLetta", distance);

  delay(200);
}
