#include <Arduino.h>

HardwareSerial mySerial(1);

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600, SERIAL_8N1, 21, 38);
  Serial.println("Transmitter Initialized.");
}

void loop() {
  mySerial.println("PING");
  Serial.println("Sent: PING");
  delay(1000);
}
