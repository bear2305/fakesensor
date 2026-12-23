#undef Serial
#include <Arduino.h>

constexpr uint8_t  UART_TX_PIN      = 16;  // GP16 (physical pin 21)
constexpr uint8_t  UART_RX_PIN      = 17;  // GP17 (physical pin 22)
constexpr uint32_t UART_BAUD        = 115200;
constexpr uint32_t PING_INTERVAL_MS = 1000;

uint32_t lastPing = 0;
uint32_t counter  = 0;

void setup() {
  Serial.begin(115200);
  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) {
    delay(10);
  }

  bool ok = Serial1.setTX(UART_TX_PIN) && Serial1.setRX(UART_RX_PIN);
  if (!ok) {
    Serial.println("ERROR: invalid UART pins!");
    while (true) delay(1000);
  }
  Serial1.begin(UART_BAUD);
  Serial.println("Transmitter initialized.");
}

void loop() {
  uint32_t now = millis();
  if (now - lastPing >= PING_INTERVAL_MS) {
    lastPing = now;
    Serial1.print("PING ");
    Serial1.println(counter);
    Serial.print("Sent: PING ");
    Serial.println(counter);
    counter++;
  }
}
