/*!
 * @file SM_8INPUTS.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Eight HV Digital Inputs 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/eight-hv-digital-inputs-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the 8inputs-rpi driver:
 *   https://github.com/SequentMicrosystems/8inputs-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_8INPUTS__
#define __SM_8INPUTS__

#include <Arduino.h>
#include <Wire.h>

#define SM_8INPUTS_IN_CH_NO 8
#define SM_8INPUTS_LED_CH_NO 8
#define SM_8INPUTS_ENC_NO 4
#define SM_8INPUTS_COUNTER_SIZE 4
#define SM_8INPUTS_ENC_COUNT_SIZE 4
#define SM_8INPUTS_SCAN_FREQ_SIZE 2
#define SM_8INPUTS_OPTO_FREQUENCY_DATA_SIZE 2
#define SM_8INPUTS_OPTO_FILL_FACTOR_DATA_SIZE 2
#define SM_8INPUTS_OPTO_FILL_FACTOR_SCALE 100

#define SM_8INPUTS_HW_I2C_BASE_ADD 0x20

#define SM_8INPUTS_WDT_RESET_SIGNATURE 0xca
#define SM_8INPUTS_WDT_RESET_COUNT_SIGNATURE 0xbe
#define SM_8INPUTS_WDT_MAX_OFF_INTERVAL_S (1UL << 20)

#define SM_8INPUTS_VOLT_TO_MILIVOLT 1000
// diagnostics registers exist only on hardware major revision 5 and up
#define SM_8INPUTS_DIAG_MIN_HW_MAJOR 5

// General purpose LED modes, see writeLedMode()
#define SM_8INPUTS_LED_AUTO 0
#define SM_8INPUTS_LED_MANUAL 1

enum
{
	//retrocompatibility with IOExpander version
	SM_8INPUTS_I2C_INPORT_REG_ADD = 0,
	SM_8INPUTS_I2C_OUTPORT_REG_ADD,
	SM_8INPUTS_I2C_POLINV_REG_ADD,
	SM_8INPUTS_I2C_CFG_REG_ADD,
	//---- end retrocompatibility -----
	SM_8INPUTS_I2C_MEM_OPTO,
	SM_8INPUTS_I2C_MEM_AC_IN,
	SM_8INPUTS_I2C_MEM_LEDS,
	SM_8INPUTS_I2C_MEM_LED_SET,
	SM_8INPUTS_I2C_MEM_LED_CLR,
	SM_8INPUTS_I2C_MEM_GP_LED_MODE, //0-auto, 1 - manual;
	SM_8INPUTS_I2C_MEM_HS_MODE_VAL, //enable/disable high speed mode for each input
	SM_8INPUTS_I2C_MEM_HS_ENABLE, // enable high speed mode for one channel
	SM_8INPUTS_I2C_MEM_HS_DISABLE, // disable High speed mode for one channel
	SM_8INPUTS_I2C_MEM_OPTO_EDGE_ADD,
	SM_8INPUTS_I2C_MEM_OPTO_ENC_ENABLE_ADD,
	SM_8INPUTS_I2C_MEM_SCAN_FREQ,
	SM_8INPUTS_I2C_MEM_OPTO_EDGE_COUNT_ADD = SM_8INPUTS_I2C_MEM_SCAN_FREQ
		+ SM_8INPUTS_SCAN_FREQ_SIZE,
	SM_8INPUTS_I2C_MEM_PPS = SM_8INPUTS_I2C_MEM_OPTO_EDGE_COUNT_ADD
		+ (SM_8INPUTS_IN_CH_NO * SM_8INPUTS_COUNTER_SIZE),
	SM_8INPUTS_I2C_MEM_OPTO_ENC_COUNT_ADD = SM_8INPUTS_I2C_MEM_PPS
		+ SM_8INPUTS_IN_CH_NO * SM_8INPUTS_OPTO_FREQUENCY_DATA_SIZE,
	SM_8INPUTS_I2C_MEM_PWM_IN_FILL = SM_8INPUTS_I2C_MEM_OPTO_ENC_COUNT_ADD
		+ (SM_8INPUTS_ENC_NO * SM_8INPUTS_ENC_COUNT_SIZE),
	SM_8INPUTS_I2C_MEM_IN_FREQENCY = SM_8INPUTS_I2C_MEM_PWM_IN_FILL
		+ (SM_8INPUTS_IN_CH_NO * SM_8INPUTS_OPTO_FILL_FACTOR_DATA_SIZE),
	SM_8INPUTS_I2C_MEM_IN_FREQENCY_END = SM_8INPUTS_I2C_MEM_IN_FREQENCY
		+ (SM_8INPUTS_IN_CH_NO * SM_8INPUTS_OPTO_FREQUENCY_DATA_SIZE) - 1,
	SM_8INPUTS_I2C_MEM_OPTO_CNT_RST_ADD, //2 bytes to be one modbus register
	SM_8INPUTS_I2C_MEM_OPTO_ENC_CNT_RST_ADD = SM_8INPUTS_I2C_MEM_OPTO_CNT_RST_ADD + 2, //2 bytes to be one modbus register
	SM_8INPUTS_I2C_MODBUS_SETINGS_ADD = SM_8INPUTS_I2C_MEM_OPTO_ENC_CNT_RST_ADD + 2,
	SM_8INPUTS_I2C_NBS1,
	SM_8INPUTS_I2C_MBS2,
	SM_8INPUTS_I2C_MBS3,
	SM_8INPUTS_I2C_MODBUS_ID_OFFSET_ADD,
	SM_8INPUTS_I2C_MEM_EXTI_ENABLE,
	SM_8INPUTS_I2C_MEM_BUTTON, //bit0 - state, bit1 - latch
	SM_8INPUTS_I2C_MEM_LED_MODE,
	SM_8INPUTS_I2C_MEM_WDT_RESET_ADD,
	SM_8INPUTS_I2C_MEM_WDT_INTERVAL_SET_ADD,
	SM_8INPUTS_I2C_MEM_WDT_INTERVAL_GET_ADD = SM_8INPUTS_I2C_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_8INPUTS_I2C_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_8INPUTS_I2C_MEM_WDT_RESET_COUNT_ADD = SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_8INPUTS_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_8INPUTS_I2C_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_8INPUTS_I2C_MEM_DIAG_3V3_MV_ADD = SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4,
	SM_8INPUTS_I2C_MEM_DIAG_RASP_V = SM_8INPUTS_I2C_MEM_DIAG_3V3_MV_ADD + 2,
	SM_8INPUTS_I2C_MEM_DIAG_VIN = SM_8INPUTS_I2C_MEM_DIAG_RASP_V + 2,
	SM_8INPUTS_I2C_MEM_DIAG_TEMPERATURE_ADD = SM_8INPUTS_I2C_MEM_DIAG_VIN + 2, //one byte temperature in degC

	SM_8INPUTS_I2C_BOARD_RESET_ADD = 0xaa,

	SM_8INPUTS_I2C_MEM_REVISION_HW_MAJOR_ADD = 0xFC,
	SM_8INPUTS_I2C_MEM_REVISION_HW_MINOR_ADD,
	SM_8INPUTS_I2C_MEM_REVISION_MAJOR_ADD,
	SM_8INPUTS_I2C_MEM_REVISION_MINOR_ADD,

	SM_8INPUTS_SLAVE_BUFF_SIZE,
};

/*!
 * @brief SM_8INPUTS class
 */
class SM_8INPUTS
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_8INPUTS(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence.
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Read one input state from the I/O expander compatible register.
	 *        Works with all card revisions.
	 * @param channel - input number 1..8 as printed on the card
	 * @return true if the input is energised, false if off or on error
	 */
	bool readInput(uint8_t channel);

	/*!
	 * @brief Read all inputs from the I/O expander compatible register
	 *        as an 8 bits bitmap (bit0 = input 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readInput();

	/*!
	 * @brief Read one optocoupled input state from the processor register
	 *        (card with on-board processor)
	 * @param channel - input number 1..8
	 * @return true if the input is energised, false if off or on error
	 */
	bool readOpto(uint8_t channel);

	/*!
	 * @brief Read all optocoupled inputs from the processor register
	 *        as an 8 bits bitmap (bit0 = input 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readOpto();

	/*!
	 * @brief Read the AC (filtered) state of one input
	 * @param channel - input number 1..8
	 * @return true if an AC signal is present on the input, false if not or on error
	 */
	bool readAcInput(uint8_t channel);

	/*!
	 * @brief Read the AC (filtered) state of all inputs as a bitmap (bit0 = input 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readAcInput();

	/*!
	 * @brief Set one general purpose LED state
	 * @param led - LED number 1..8
	 * @param val - true: LED on
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t led, bool val);

	/*!
	 * @brief Write all general purpose LEDs as an 8 bits bitmap (bit0 = LED 1)
	 * @param val - the bitmap of the LEDs states
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t val);

	/*!
	 * @brief Read one general purpose LED state
	 * @param led - LED number 1..8
	 * @return true if the LED is on, false if off or on error
	 */
	bool readLed(uint8_t led);

	/*!
	 * @brief Read all general purpose LEDs as an 8 bits bitmap (bit0 = LED 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readLed();

	/*!
	 * @brief Set the working mode of one general purpose LED
	 * @param led - LED number 1..8
	 * @param mode - SM_8INPUTS_LED_AUTO (the LED follows the input) or
	 *        SM_8INPUTS_LED_MANUAL (the LED is controlled with writeLed())
	 * @return Returns true if successful
	 */
	bool writeLedMode(uint8_t led, uint8_t mode);

	/*!
	 * @brief Set the working mode of all general purpose LEDs as a bitmap
	 * @param val - bitmap, bit0 = LED 1; bit set: manual, bit clear: auto
	 * @return Returns true if successful
	 */
	bool writeLedMode(uint8_t val);

	/*!
	 * @brief Read the working mode of one general purpose LED
	 * @param led - LED number 1..8
	 * @return SM_8INPUTS_LED_AUTO, SM_8INPUTS_LED_MANUAL or -1 on error
	 */
	int readLedMode(uint8_t led);

	/*!
	 * @brief Read the working mode of all general purpose LEDs as a bitmap
	 * @return bitmap [0..255] (bit set: manual) or -1 on error
	 */
	int readLedMode();

	/*!
	 * @brief Set the scan speed of one input
	 * @param channel - input number 1..8
	 * @param val - true: high speed, false: low speed
	 * @return Returns true if successful
	 */
	bool writeHighSpeed(uint8_t channel, bool val);

	/*!
	 * @brief Read the scan speed of one input
	 * @param channel - input number 1..8
	 * @return true if the input is in high speed mode, false if low speed or on error
	 */
	bool readHighSpeed(uint8_t channel);

	/*!
	 * @brief Enable/disable edge counting on one input
	 * @param channel - input number 1..8
	 * @param val - true: count enabled
	 * @return Returns true if successful
	 */
	bool writeCountEnable(uint8_t channel, bool val);

	/*!
	 * @brief Read if edge counting is enabled on one input
	 * @param channel - input number 1..8
	 * @return true if enabled, false if disabled or on error
	 */
	bool readCountEnable(uint8_t channel);

	/*!
	 * @brief Read the edge counter of one input
	 * @param channel - input number 1..8
	 * @param value - pointer to store the 32 bits unsigned count
	 * @return Returns true if successful
	 */
	bool readCount(uint8_t channel, uint32_t *value);

	/*!
	 * @brief Reset the edge counter of one input
	 * @param channel - input number 1..8
	 * @return Returns true if successful
	 */
	bool resetCount(uint8_t channel);

	/*!
	 * @brief Read the pulses per second counted on one input
	 * @param channel - input number 1..8
	 * @return pulses per second [0..65535] or -1 on error
	 */
	long readPps(uint8_t channel);

	/*!
	 * @brief Enable/disable one quadrature encoder. Encoder 1 uses inputs 1 and 2,
	 *        encoder 2 inputs 3 and 4 and so on.
	 * @param encoder - encoder number 1..4
	 * @param val - true: enabled
	 * @return Returns true if successful
	 */
	bool writeEncoderEnable(uint8_t encoder, bool val);

	/*!
	 * @brief Read if one quadrature encoder is enabled
	 * @param encoder - encoder number 1..4
	 * @return true if enabled, false if disabled or on error
	 */
	bool readEncoderEnable(uint8_t encoder);

	/*!
	 * @brief Read the counter of one quadrature encoder
	 * @param encoder - encoder number 1..4
	 * @param value - pointer to store the 32 bits signed count
	 * @return Returns true if successful
	 */
	bool readEncoderCount(uint8_t encoder, int32_t *value);

	/*!
	 * @brief Reset the counter of one quadrature encoder
	 * @param encoder - encoder number 1..4
	 * @return Returns true if successful
	 */
	bool resetEncoderCount(uint8_t encoder);

	/*!
	 * @brief Read the frequency of the signal applied to one input
	 * @param channel - input number 1..8
	 * @return frequency in Hz [0..65535] or -1 on error
	 */
	long readFrequency(uint8_t channel);

	/*!
	 * @brief Read the PWM fill factor of the signal applied to one input
	 * @param channel - input number 1..8
	 * @return fill factor in percent (0.01 % resolution), negative on error
	 */
	float readFillFactor(uint8_t channel);

	/*!
	 * @brief Enable/disable the external interrupt generation for one input
	 * @param channel - input number 1..8
	 * @param val - true: enabled
	 * @return Returns true if successful
	 */
	bool writeInterruptEnable(uint8_t channel, bool val);

	/*!
	 * @brief Enable/disable the external interrupt generation for all inputs as a bitmap
	 * @param val - bitmap, bit0 = input 1
	 * @return Returns true if successful
	 */
	bool writeInterruptEnable(uint8_t val);

	/*!
	 * @brief Read if the external interrupt generation is enabled for one input
	 * @param channel - input number 1..8
	 * @return true if enabled, false if disabled or on error
	 */
	bool readInterruptEnable(uint8_t channel);

	/*!
	 * @brief Read the external interrupt enable bitmap (bit0 = input 1)
	 * @return bitmap [0..255] or -1 on error
	 */
	int readInterruptEnable();

	/*!
	 * @brief Read the current state of the button on the card
	 * @return true if pushed, false if released or on error
	 */
	bool readButton();

	/*!
	 * @brief Read the button latch and clear it
	 * @return true if the button was pushed since the last call, false if not or on error
	 */
	bool readButtonLatch();

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card hardware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readHardwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card CPU supply voltage (hardware revision 5 and up)
	 * @return voltage in volts, negative on error
	 */
	float readCpuVoltage();

	/*!
	 * @brief Read the Raspberry Pi (host) supply voltage (hardware revision 5 and up)
	 * @return voltage in volts, negative on error
	 */
	float readRaspberryVoltage();

	/*!
	 * @brief Read the card input supply voltage (hardware revision 5 and up)
	 * @return voltage in volts, negative on error
	 */
	float readInputVoltage();

	/*!
	 * @brief Read the card CPU temperature (hardware revision 5 and up)
	 * @return temperature in degrees Celsius, -273 on error
	 */
	int readCpuTemperature();

	/*!
	 * @brief Reload the card watchdog timer (must be called before the period expires)
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..1048576]
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has reset the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        With mode 0 the other parameters are ignored and the card defaults
	 *        (38400 bps, 1 stop bit, no parity, address offset 1) are written.
	 * @param mode - 0: disabled (port free for the host serial port), 1: Modbus RTU
	 * @param baud - [1200..115200]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: even, 2: odd
	 * @param address - Modbus slave address offset [1..254], added to the stack level
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool writeBit(uint8_t add, uint8_t bit, bool val);
	bool readBit(uint8_t add, uint8_t bit);
	int readMap(uint8_t add);
	bool diagAvailable();
	float readDiagVoltage(uint8_t add);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readSWord(uint8_t add, int16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
	int readSDWord(uint8_t add, int32_t *value);
};

#endif //__SM_8INPUTS__
