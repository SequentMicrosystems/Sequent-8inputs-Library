/*
  Counters, encoders and PWM measurement example for Sequent Microsystems Eight HV Digital Inputs HAT
    -->https://github.com/SequentMicrosystems/Sequent-8inputs-Library
    Requirements: Any arduino card with I2C, Eight HV Digital Inputs HAT from Sequent Microsystems

    Method 1:
      Connect I2C bus, 5V and GND from Arduino card to the Eight HV Digital Inputs HAT, pin map below
     SIGNAL  CONNECTOR    SIGNAL
      ---------------------------
           -- 1|O O| 2--  +5V
   I2C SDA -- 3|O O| 4--  +5V
   I2C SCL -- 5|O O| 6--  GND
           -- 7|O O| 8--
       GND -- 9|O O|10--
           --11|O O|12--
           --13|O O|14--  GND
           --15|O O|16--
           --17|O O|18--
           --19|O O|20--  GND
           --21|O O|22--
           --23|O O|24--
       GND --25|O O|26--
           --27|O O|28--
           --29|O O|30--  GND
           --31|O O|32--
           --33|O O|34--  GND
           --35|O O|36--
           --37|O O|38--
       GND --39|O O|40--

    Method 2:
    Use Sequent Microsystems Uno, Nano, Teensy, Feather, ESP32 Raspberry Pi Replacement Kit with your preferred arduino processor
    -->https://sequentmicrosystems.com/products/raspberry-pi-replacement-card

    Method 3:
     Use the Sequent Microsystems ESP32-Pi Raspberry Pi replacement connected directly to the Eight HV Digital Inputs card.
     Set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1
     -->https://sequentmicrosystems.com/products/esp32-pi-low-cost-replacement-for-raspberry-pi
*/
#include <SM_8INPUTS.h>

SM_8INPUTS card(0); // stack level 0 (all DIP switches off)

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight HV Digital Inputs card NOT detected!");
    return;
  }
  // count the edges on input 1
  card.writeCountEnable(1, true);
  card.resetCount(1);
  // scan input 2, where the PWM signal is measured, in high speed mode
  card.writeHighSpeed(2, true);
  // quadrature encoder 2 on inputs 3 and 4
  card.writeEncoderEnable(2, true);
  card.resetEncoderCount(2);
}

void loop() {
  uint32_t count = 0;
  int32_t position = 0;

  if (!card.isAlive()) {
    return;
  }
  if (card.readCount(1, &count)) {
    Serial.print("Input 1 count: ");
    Serial.print(count);
    Serial.print(", ");
    Serial.print(card.readPps(1));
    Serial.println(" pulses/s");
  }
  Serial.print("Input 2 frequency: ");
  Serial.print(card.readFrequency(2));
  Serial.print(" Hz, fill factor: ");
  Serial.print(card.readFillFactor(2));
  Serial.println(" %");
  if (card.readEncoderCount(2, &position)) {
    Serial.print("Encoder 2: ");
    Serial.println(position);
  }
  delay(1000);
}
