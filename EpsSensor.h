#ifndef EPS_SENSOR_H
#define EPS_SENSOR_H

#include <Arduino.h>
#include <SPI.h>

/* ================= ADC CONFIG ================= */
#define ADC_REF_VOLT     2.5
#define ADC_RESOLUTION  4095.0   // 12-bit

/* ================= THERMISTOR CONFIG ================= */
#define SERIES_RESISTOR 10000.0
#define NOMINAL_RESIST 10000.0
#define NOMINAL_TEMP   25.0
#define BETA_COEFF     3950.0
#define THERM_SUPPLY   3.3

/* ================= CURRENT CONFIG ================= */
#define CURRENT_GAIN  20.0
#define SENSE_RES     0.033

class EpsSensor {
public:
  EpsSensor(uint8_t csPin);

  void begin();

  float readTemperature(uint8_t channel);
  float readVoltage(uint8_t channel);
  float readCurrent(uint8_t channel);

private:
  uint8_t _csPin;
  SPISettings _spiSettings;

  uint16_t readADC(uint8_t channel);
  float adcToVoltage(uint16_t adc);
  float voltageToTemp(float v);
  float voltageToCurrent(float v);
};

#endif
