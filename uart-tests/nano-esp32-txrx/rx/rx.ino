#include <Arduino.h>

HardwareSerial mySerial(1);

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600, SERIAL_8N1, 21, 38);
  Serial.println("Receiver Ready. Listening for signals...");
}

void loop() {
  while (mySerial.available() > 0) {
    int b = mySerial.read();
    Serial.print("Byte: ");
    Serial.print(b);
    Serial.print(" | HEX: 0x");
    Serial.println(b, HEX);
  }
}
