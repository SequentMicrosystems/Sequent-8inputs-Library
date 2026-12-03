# Sequent-8inputs-Library
Arduino library for Sequent Microsystems [Eight HV Digital Inputs 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/eight-hv-digital-inputs-for-raspberry-pi)

The register map and behaviour are ported from the card's Raspberry Pi driver, [8inputs-rpi](https://github.com/SequentMicrosystems/8inputs-rpi).

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_8INPUTS* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-8inputs-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-8inputs-Library), rename the uncompressed folder to "SM_8INPUTS"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_8INPUTS inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_8INPUTS > and choose your example to run.

## Usage
There are three ways to control the Eight HV Digital Inputs HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL, +5V and GND, as shown in the following table.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Eight HV Digital Inputs HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Eight HV Digital Inputs HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **inputs**: read the inputs and the AC input flags, drive a general purpose LED.
- **counters**: edge counting, pulses per second, quadrature encoder, PWM frequency and fill factor.
- **watchdog**: set and reload the card watchdog, read the button, the diagnostics and the RS485 settings.

## Functions prototypes
Input, LED and encoder numbers are 1-based as printed on the card. Bitmaps use bit 0 for channel 1.

```C++
SM_8INPUTS(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// Inputs
bool readInput(uint8_t channel);   // I/O expander compatible register, all card revisions
int readInput();                   // bitmap, -1 on error
bool readOpto(uint8_t channel);    // processor register
int readOpto();                    // bitmap, -1 on error
bool readAcInput(uint8_t channel); // AC signal present on the input
int readAcInput();                 // bitmap, -1 on error

// General purpose LEDs; modes: SM_8INPUTS_LED_AUTO (follows the input), SM_8INPUTS_LED_MANUAL
bool writeLed(uint8_t led, bool val);
bool writeLed(uint8_t val);        // all LEDs as a bitmap
bool readLed(uint8_t led);
int readLed();                     // bitmap, -1 on error
bool writeLedMode(uint8_t led, uint8_t mode);
bool writeLedMode(uint8_t val);    // bitmap, bit set = manual
int readLedMode(uint8_t led);      // mode, -1 on error
int readLedMode();                 // bitmap, -1 on error

// Input scan speed
bool writeHighSpeed(uint8_t channel, bool val); // true = high speed
bool readHighSpeed(uint8_t channel);

// Edge counters
bool writeCountEnable(uint8_t channel, bool val);
bool readCountEnable(uint8_t channel);
bool readCount(uint8_t channel, uint32_t *value);
bool resetCount(uint8_t channel);
long readPps(uint8_t channel);     // pulses per second, -1 on error

// Quadrature encoders: encoder 1 on inputs 1-2, encoder 2 on inputs 3-4 ... [1..4]
bool writeEncoderEnable(uint8_t encoder, bool val);
bool readEncoderEnable(uint8_t encoder);
bool readEncoderCount(uint8_t encoder, int32_t *value);
bool resetEncoderCount(uint8_t encoder);

// PWM input measurement
long readFrequency(uint8_t channel);   // Hz, -1 on error
float readFillFactor(uint8_t channel); // percent, negative on error

// External interrupt generation
bool writeInterruptEnable(uint8_t channel, bool val);
bool writeInterruptEnable(uint8_t val);  // bitmap
bool readInterruptEnable(uint8_t channel);
int readInterruptEnable();               // bitmap, -1 on error

// Button
bool readButton();                 // true = pushed
bool readButtonLatch();            // true if pushed since the last call, clears the latch

// Board info and diagnostics (diagnostics need hardware revision 5 and up)
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);
bool readHardwareVersion(uint8_t *major, uint8_t *minor);
float readCpuVoltage();            // volts
float readRaspberryVoltage();      // volts
float readInputVoltage();          // volts
int readCpuTemperature();          // degrees Celsius

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled, 1 = Modbus RTU; parity 0 = none, 1 = even, 2 = odd
// address is the slave address offset [1..254], added to the stack level; baud [1200..115200]
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
```
