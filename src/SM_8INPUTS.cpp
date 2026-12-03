#include "SM_8INPUTS.h"

#define SM_8INPUTS_OK 0

// Input number (bit position) to I/O expander port bit, from 8inputs-rpi inputs.c
static const uint8_t inMaskRemap[SM_8INPUTS_IN_CH_NO] =
	{0x08, 0x04, 0x02, 0x01, 0x10, 0x20, 0x40, 0x80};

// Expander port is active low: a cleared bit means the input is energised
static uint8_t IOToIn(uint8_t io)
{
	uint8_t val = 0;
	for (uint8_t i = 0; i < SM_8INPUTS_IN_CH_NO; i++)
	{
		if ((io & inMaskRemap[i]) == 0)
			val |= 1 << i;
	}
	return val;
}

SM_8INPUTS::SM_8INPUTS(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = (_stack + SM_8INPUTS_HW_I2C_BASE_ADD) ^ 0x07;
	_detected = false;
	_wire = wire;
}

bool SM_8INPUTS::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = (_stack + SM_8INPUTS_HW_I2C_BASE_ADD) ^ 0x07;
	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_CFG_REG_ADD, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_8INPUTS::isAlive()
{
	return _detected;
}

/*
 * Generic bit access, bit is 1-based (channel / LED / encoder number),
 * bit0 of the register is channel 1.
 */
bool SM_8INPUTS::writeBit(uint8_t add, uint8_t bit, bool val)
{
	uint8_t rVal = 0;

	if (SM_8INPUTS_OK != readByte(add, &rVal))
		return false;
	if (val)
		rVal |= 1 << (bit - 1);
	else
		rVal &= ~(1 << (bit - 1));
	return SM_8INPUTS_OK == writeByte(add, rVal);
}

bool SM_8INPUTS::readBit(uint8_t add, uint8_t bit)
{
	uint8_t rVal = 0;

	if (SM_8INPUTS_OK != readByte(add, &rVal))
		return false;
	return (rVal & (1 << (bit - 1))) != 0;
}

int SM_8INPUTS::readMap(uint8_t add)
{
	uint8_t rVal = 0;

	if (SM_8INPUTS_OK != readByte(add, &rVal))
		return -1;
	return rVal;
}

bool SM_8INPUTS::readInput(uint8_t channel)
{
	uint8_t rVal = 0;

	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_INPORT_REG_ADD, &rVal))
		return false;
	return (rVal & inMaskRemap[channel - 1]) == 0;
}

int SM_8INPUTS::readInput()
{
	uint8_t rVal = 0;

	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_INPORT_REG_ADD, &rVal))
		return -1;
	return IOToIn(rVal);
}

bool SM_8INPUTS::readOpto(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_OPTO, channel);
}

int SM_8INPUTS::readOpto()
{
	return readMap(SM_8INPUTS_I2C_MEM_OPTO);
}

bool SM_8INPUTS::readAcInput(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_AC_IN, channel);
}

int SM_8INPUTS::readAcInput()
{
	return readMap(SM_8INPUTS_I2C_MEM_AC_IN);
}

bool SM_8INPUTS::writeLed(uint8_t led, bool val)
{
	if (led > SM_8INPUTS_LED_CH_NO || led == 0)
		return false;
	if (val)
		return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_LED_SET, led);
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_LED_CLR, led);
}

bool SM_8INPUTS::writeLed(uint8_t val)
{
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_LEDS, val);
}

bool SM_8INPUTS::readLed(uint8_t led)
{
	if (led > SM_8INPUTS_LED_CH_NO || led == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_LEDS, led);
}

int SM_8INPUTS::readLed()
{
	return readMap(SM_8INPUTS_I2C_MEM_LEDS);
}

bool SM_8INPUTS::writeLedMode(uint8_t led, uint8_t mode)
{
	if (led > SM_8INPUTS_LED_CH_NO || led == 0)
		return false;
	if (mode > SM_8INPUTS_LED_MANUAL)
		return false;
	return writeBit(SM_8INPUTS_I2C_MEM_GP_LED_MODE, led, mode == SM_8INPUTS_LED_MANUAL);
}

bool SM_8INPUTS::writeLedMode(uint8_t val)
{
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_GP_LED_MODE, val);
}

int SM_8INPUTS::readLedMode(uint8_t led)
{
	uint8_t rVal = 0;

	if (led > SM_8INPUTS_LED_CH_NO || led == 0)
		return -1;
	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_MEM_GP_LED_MODE, &rVal))
		return -1;
	if (rVal & (1 << (led - 1)))
		return SM_8INPUTS_LED_MANUAL;
	return SM_8INPUTS_LED_AUTO;
}

int SM_8INPUTS::readLedMode()
{
	return readMap(SM_8INPUTS_I2C_MEM_GP_LED_MODE);
}

bool SM_8INPUTS::writeHighSpeed(uint8_t channel, bool val)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	if (val)
		return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_HS_ENABLE, channel);
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_HS_DISABLE, channel);
}

bool SM_8INPUTS::readHighSpeed(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_HS_MODE_VAL, channel);
}

bool SM_8INPUTS::writeCountEnable(uint8_t channel, bool val)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return writeBit(SM_8INPUTS_I2C_MEM_OPTO_EDGE_ADD, channel, val);
}

bool SM_8INPUTS::readCountEnable(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_OPTO_EDGE_ADD, channel);
}

bool SM_8INPUTS::readCount(uint8_t channel, uint32_t *value)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0 || value == NULL)
		return false;
	return SM_8INPUTS_OK
		== readDWord(SM_8INPUTS_I2C_MEM_OPTO_EDGE_COUNT_ADD
			+ SM_8INPUTS_COUNTER_SIZE * (channel - 1), value);
}

bool SM_8INPUTS::resetCount(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_OPTO_CNT_RST_ADD, channel);
}

long SM_8INPUTS::readPps(uint8_t channel)
{
	uint16_t val = 0;

	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return -1;
	if (SM_8INPUTS_OK
		!= readWord(SM_8INPUTS_I2C_MEM_PPS
			+ SM_8INPUTS_OPTO_FREQUENCY_DATA_SIZE * (channel - 1), &val))
		return -1;
	return val;
}

bool SM_8INPUTS::writeEncoderEnable(uint8_t encoder, bool val)
{
	if (encoder > SM_8INPUTS_ENC_NO || encoder == 0)
		return false;
	return writeBit(SM_8INPUTS_I2C_MEM_OPTO_ENC_ENABLE_ADD, encoder, val);
}

bool SM_8INPUTS::readEncoderEnable(uint8_t encoder)
{
	if (encoder > SM_8INPUTS_ENC_NO || encoder == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_OPTO_ENC_ENABLE_ADD, encoder);
}

bool SM_8INPUTS::readEncoderCount(uint8_t encoder, int32_t *value)
{
	if (encoder > SM_8INPUTS_ENC_NO || encoder == 0 || value == NULL)
		return false;
	return SM_8INPUTS_OK
		== readSDWord(SM_8INPUTS_I2C_MEM_OPTO_ENC_COUNT_ADD
			+ SM_8INPUTS_COUNTER_SIZE * (encoder - 1), value);
}

bool SM_8INPUTS::resetEncoderCount(uint8_t encoder)
{
	if (encoder > SM_8INPUTS_ENC_NO || encoder == 0)
		return false;
	return SM_8INPUTS_OK
		== writeByte(SM_8INPUTS_I2C_MEM_OPTO_ENC_CNT_RST_ADD, encoder);
}

long SM_8INPUTS::readFrequency(uint8_t channel)
{
	uint16_t val = 0;

	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return -1;
	if (SM_8INPUTS_OK
		!= readWord(SM_8INPUTS_I2C_MEM_IN_FREQENCY
			+ SM_8INPUTS_OPTO_FREQUENCY_DATA_SIZE * (channel - 1), &val))
		return -1;
	return val;
}

float SM_8INPUTS::readFillFactor(uint8_t channel)
{
	uint16_t val = 0;

	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return -1;
	if (SM_8INPUTS_OK
		!= readWord(SM_8INPUTS_I2C_MEM_PWM_IN_FILL
			+ SM_8INPUTS_OPTO_FILL_FACTOR_DATA_SIZE * (channel - 1), &val))
		return -1;
	return (float)val / SM_8INPUTS_OPTO_FILL_FACTOR_SCALE;
}

bool SM_8INPUTS::writeInterruptEnable(uint8_t channel, bool val)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return writeBit(SM_8INPUTS_I2C_MEM_EXTI_ENABLE, channel, val);
}

bool SM_8INPUTS::writeInterruptEnable(uint8_t val)
{
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_EXTI_ENABLE, val);
}

bool SM_8INPUTS::readInterruptEnable(uint8_t channel)
{
	if (channel > SM_8INPUTS_IN_CH_NO || channel == 0)
		return false;
	return readBit(SM_8INPUTS_I2C_MEM_EXTI_ENABLE, channel);
}

int SM_8INPUTS::readInterruptEnable()
{
	return readMap(SM_8INPUTS_I2C_MEM_EXTI_ENABLE);
}

bool SM_8INPUTS::readButton()
{
	uint8_t val = 0;

	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_MEM_BUTTON, &val))
		return false;
	return (val & 0x01) != 0;
}

bool SM_8INPUTS::readButtonLatch()
{
	uint8_t val = 0;

	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_MEM_BUTTON, &val))
		return false;
	if ((val & 0x02) == 0)
		return false;
	// clear the latch
	return SM_8INPUTS_OK == writeByte(SM_8INPUTS_I2C_MEM_BUTTON, 0);
}

bool SM_8INPUTS::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_8INPUTS_OK != readBuff(SM_8INPUTS_I2C_MEM_REVISION_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

bool SM_8INPUTS::readHardwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_8INPUTS_OK
		!= readBuff(SM_8INPUTS_I2C_MEM_REVISION_HW_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

// 8inputs-rpi board.c reads the diagnostics only if hardware major >= 5
bool SM_8INPUTS::diagAvailable()
{
	uint8_t hwMajor = 0;

	if (SM_8INPUTS_OK
		!= readByte(SM_8INPUTS_I2C_MEM_REVISION_HW_MAJOR_ADD, &hwMajor))
		return false;
	return hwMajor >= SM_8INPUTS_DIAG_MIN_HW_MAJOR;
}

float SM_8INPUTS::readDiagVoltage(uint8_t add)
{
	int16_t val = 0;

	if (!diagAvailable())
		return -1;
	if (SM_8INPUTS_OK != readSWord(add, &val))
		return -1;
	return (float)val / SM_8INPUTS_VOLT_TO_MILIVOLT;
}

float SM_8INPUTS::readCpuVoltage()
{
	return readDiagVoltage(SM_8INPUTS_I2C_MEM_DIAG_3V3_MV_ADD);
}

float SM_8INPUTS::readRaspberryVoltage()
{
	return readDiagVoltage(SM_8INPUTS_I2C_MEM_DIAG_RASP_V);
}

float SM_8INPUTS::readInputVoltage()
{
	return readDiagVoltage(SM_8INPUTS_I2C_MEM_DIAG_VIN);
}

int SM_8INPUTS::readCpuTemperature()
{
	uint8_t val = 0;

	if (!diagAvailable())
		return -273;
	if (SM_8INPUTS_OK != readByte(SM_8INPUTS_I2C_MEM_DIAG_TEMPERATURE_ADD, &val))
		return -273;
	return val;
}

bool SM_8INPUTS::wdtReload()
{
	return SM_8INPUTS_OK
		== writeByte(SM_8INPUTS_I2C_MEM_WDT_RESET_ADD, SM_8INPUTS_WDT_RESET_SIGNATURE);
}

bool SM_8INPUTS::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_8INPUTS_OK == writeWord(SM_8INPUTS_I2C_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_8INPUTS::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_8INPUTS_OK != readWord(SM_8INPUTS_I2C_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_8INPUTS::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_8INPUTS_OK
		== writeWord(SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_8INPUTS::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_8INPUTS_OK
		!= readWord(SM_8INPUTS_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_8INPUTS::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_8INPUTS_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_8INPUTS_OK
		== writeDWord(SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_8INPUTS::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_8INPUTS_OK
		!= readDWord(SM_8INPUTS_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_8INPUTS::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_8INPUTS_OK != readWord(SM_8INPUTS_I2C_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_8INPUTS::wdtClearResetCount()
{
	return SM_8INPUTS_OK
		== writeByte(SM_8INPUTS_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_8INPUTS_WDT_RESET_COUNT_SIGNATURE);
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_8INPUTS::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (mode > 1)
		return false;
	if (mode == 0)
	{
		// disable Modbus and free the RS485 port, defaults as in 8inputs-rpi
		baud = 38400;
		parity = 0;
		stopBits = 1;
		address = 1;
	}
	else
	{
		if (address < 1 || address > 254)
			return false;
		if (baud > 115200 || baud < 1200)
			return false;
		if (stopBits < 1 || stopBits > 2)
			return false;
		if (parity > 2)
			return false;
	}
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_8INPUTS_OK == writeBuff(SM_8INPUTS_I2C_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_8INPUTS::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_8INPUTS_OK != readBuff(SM_8INPUTS_I2C_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 */
int SM_8INPUTS::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_8INPUTS::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_8INPUTS::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_8INPUTS::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_8INPUTS::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_8INPUTS::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_8INPUTS::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_8INPUTS::readSWord(uint8_t add, int16_t *value)
{
	uint16_t val = 0;

	if (value == NULL)
		return -1;
	if (0 != readWord(add, &val))
		return -1;
	*value = (int16_t)val;
	return 0;
}

int SM_8INPUTS::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}

int SM_8INPUTS::readSDWord(uint8_t add, int32_t *value)
{
	uint32_t val = 0;

	if (value == NULL)
		return -1;
	if (0 != readDWord(add, &val))
		return -1;
	*value = (int32_t)val;
	return 0;
}
