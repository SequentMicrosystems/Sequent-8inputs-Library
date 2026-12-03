/*
  Watchdog, button and diagnostics example for Sequent Microsystems Eight HV Digital Inputs HAT
    -->https://github.com/SequentMicrosystems/Sequent-8inputs-Library

  The card has a watchdog timer. If it is not reloaded within the period, the card
  cuts the power it supplies to the host for the "off period", then restores it.
  This example sets the watchdog period, reloads it regularly, prints the
  card diagnostics and the RS485 settings, and reports button pushes.
  See the inputs example for the wiring options.
*/
#include <SM_8INPUTS.h>

SM_8INPUTS card(0);

void setup() {
  uint8_t mode, stopBits, parity, address;
  uint32_t baud;

  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight HV Digital Inputs card NOT detected!");
    return;
  }
  // diagnostics are available on hardware revision 5 and up
  Serial.print("CPU voltage: ");
  Serial.print(card.readCpuVoltage());
  Serial.print(" V, input voltage: ");
  Serial.print(card.readInputVoltage());
  Serial.print(" V, temperature: ");
  Serial.print(card.readCpuTemperature());
  Serial.println(" C");

  if (card.readRS485Config(&mode, &baud, &stopBits, &parity, &address)) {
    Serial.print("RS485 mode ");
    Serial.print(mode);
    Serial.print(", ");
    Serial.print(baud);
    Serial.print(" bps, address offset ");
    Serial.println(address);
  }

  card.wdtSetPeriod(30);   // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());
}

void loop() {
  static unsigned long lastReload = 0;

  if (!card.isAlive()) {
    return;
  }
  if (millis() - lastReload > 10000) {
    lastReload = millis();
    card.wdtReload();
  }
  if (card.readButtonLatch()) {
    Serial.println("Button pushed");
  }
  delay(100);
}
