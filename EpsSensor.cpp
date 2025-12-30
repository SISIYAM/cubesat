#include "EpsSensor.h"
#include <math.h>

EpsSensor::EpsSensor(uint8_t csPin)
  : _csPin(csPin),
    _spiSettings(1000000, MSBFIRST, SPI_MODE0) {}

void EpsSensor::begin() {
  pinMode(_csPin, OUTPUT);
  digitalWrite(_csPin, HIGH);
  SPI.begin();
}

/* ================= LOW LEVEL ================= */

uint16_t EpsSensor::readADC(uint8_t channel) {
  uint16_t command = 0x4000 | (channel << 7);
  uint16_t result;

  SPI.beginTransaction(_spiSettings);
  digitalWrite(_csPin, LOW);
  SPI.transfer16(command);
  result = SPI.transfer16(0x0000);
  digitalWrite(_csPin, HIGH);
  SPI.endTransaction();

  return result & 0x0FFF;
}

float EpsSensor::adcToVoltage(uint16_t adc) {
  return (adc * ADC_REF_VOLT) / ADC_RESOLUTION;
}

/* ================= CONVERSIONS ================= */

float EpsSensor::voltageToTemp(float v) {
  if (v <= 0.01 || v >= 3.29) return -100.0;

  float r = SERIES_RESISTOR * (v / (THERM_SUPPLY - v));
  float s = r / NOMINAL_RESIST;

  s = log(s);
  s /= BETA_COEFF;
  s += 1.0 / (NOMINAL_TEMP + 273.15);
  s = 1.0 / s;
  s -= 273.15;

  return s;
}

float EpsSensor::voltageToCurrent(float v) {
  return v / (CURRENT_GAIN * SENSE_RES);
}

/* ================= READ FUNCTIONS ================= */

float EpsSensor::readTemperature(uint8_t channel) {
  return voltageToTemp(adcToVoltage(readADC(channel)));
}

float EpsSensor::readVoltage(uint8_t channel) {
  return adcToVoltage(readADC(channel));
}

float EpsSensor::readCurrent(uint8_t channel) {
  return voltageToCurrent(adcToVoltage(readADC(channel)));
}
