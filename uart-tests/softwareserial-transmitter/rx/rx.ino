#include <SoftwareSerial.h>

SoftwareSerial mySerial(10, 11); // RX, TX

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  Serial.println("Receiver Ready. Listening for signals...");
}

void loop() {
  if (mySerial.available() > 0) {
    String incoming = mySerial.readStringUntil('\n');
    incoming.trim();
    Serial.print("Received message: ");
    Serial.println(incoming);
  }
}
