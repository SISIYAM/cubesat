#include <SPI.h>
#include <math.h>


#define PIN_CS_ADC   8     // CS_ADC_PWR
#define PIN_SPI_SCK  52
#define PIN_SPI_MOSI 51
#define PIN_SPI_MISO 50

#define PIN_EN_SOLAR 6

#define PIN_PGSOLAR  5
#define PIN_PGCHGR   4
#define PIN_PG_PA    3
#define PIN_STAT1    22
#define PIN_STAT2    23


/* =====================================================
   ADC CONFIGURATION
   ===================================================== */

#define ADC_REF_VOLT     2.5
#define ADC_RESOLUTION  4095.0   // 12-bit



// Temperature
#define CH_T_CELL1   0
#define CH_T_CELL2   1
#define CH_T_CELL3   2
#define CH_T_CELL4   3
#define CH_T_BOARD   4

// Solar / auxiliary
#define CH_SP0       5
#define CH_SP1       6
#define CH_SP2       7
#define CH_SP3       8
#define CH_CTG       9

// Current sensors
#define CH_I_STM     10
#define CH_I_CHGR    11
#define CH_I_PA      12


/* =====================================================
   THERMISTOR CONFIG
   ===================================================== */

#define SERIES_RESISTOR 10000.0   // 10k
#define NOMINAL_RESIST 10000.0   // 10k @25°C
#define NOMINAL_TEMP   25.0
#define BETA_COEFF     3950.0
#define THERM_SUPPLY   3.3


/* =====================================================
   CURRENT SENSE CONFIG
   ===================================================== */

#define CURRENT_GAIN  20.0
#define SENSE_RES     0.033      // 33 mΩ


/* =====================================================
   SPI SETTINGS
   ===================================================== */

SPISettings adcSPI(1000000, MSBFIRST, SPI_MODE0);


/* =====================================================
   FUNCTIONS
   ===================================================== */

uint16_t readADC(uint8_t channel) {
  uint16_t command = 0x4000 | (channel << 7);
  uint16_t result;

  SPI.beginTransaction(adcSPI);
  digitalWrite(PIN_CS_ADC, LOW);
  SPI.transfer16(command);
  result = SPI.transfer16(0x0000);
  digitalWrite(PIN_CS_ADC, HIGH);
  SPI.endTransaction();

  return result & 0x0FFF;
}

float adcToVoltage(uint16_t adc) {
  return (adc * ADC_REF_VOLT) / ADC_RESOLUTION;
}

/* Convert Voltage -> Temperature (°C) */
float voltageToTemp(float v) {
  if (v <= 0.01 || v >= 3.29) return -100.0;

  float resistance = SERIES_RESISTOR * (v / (THERM_SUPPLY - v));
  float steinhart;

  steinhart = resistance / NOMINAL_RESIST;
  steinhart = log(steinhart);
  steinhart /= BETA_COEFF;
  steinhart += 1.0 / (NOMINAL_TEMP + 273.15);
  steinhart = 1.0 / steinhart;
  steinhart -= 273.15;

  return steinhart;
}

/* Convert Voltage -> Current (A) */
float voltageToCurrent(float v) {
  return v / (CURRENT_GAIN * SENSE_RES);
}


/* =====================================================
   SETUP
   ===================================================== */

void setup() {
  Serial.begin(115200);

  pinMode(PIN_CS_ADC, OUTPUT);
  digitalWrite(PIN_CS_ADC, HIGH);

  pinMode(PIN_EN_SOLAR, OUTPUT);
  digitalWrite(PIN_EN_SOLAR, HIGH);

  pinMode(PIN_PGSOLAR, INPUT);
  pinMode(PIN_PGCHGR, INPUT);
  pinMode(PIN_PG_PA, INPUT);
  pinMode(PIN_STAT1, INPUT);
  pinMode(PIN_STAT2, INPUT);

  SPI.begin();

  Serial.println("EPS SENSOR SYSTEM STARTED");
}


/* =====================================================
   LOOP
   ===================================================== */

void loop() {

  /* -------- TEMPERATURE (°C) -------- */
  float t_cell1 = voltageToTemp(adcToVoltage(readADC(CH_T_CELL1)));
  float t_cell2 = voltageToTemp(adcToVoltage(readADC(CH_T_CELL2)));
  float t_cell3 = voltageToTemp(adcToVoltage(readADC(CH_T_CELL3)));
  float t_cell4 = voltageToTemp(adcToVoltage(readADC(CH_T_CELL4)));
  float t_board = voltageToTemp(adcToVoltage(readADC(CH_T_BOARD)));

  /* -------- SOLAR / AUX (V) -------- */
  float sp0 = adcToVoltage(readADC(CH_SP0));
  float sp1 = adcToVoltage(readADC(CH_SP1));
  float sp2 = adcToVoltage(readADC(CH_SP2));
  float sp3 = adcToVoltage(readADC(CH_SP3));
  float ctg = adcToVoltage(readADC(CH_CTG));

  /* -------- CURRENT (A) -------- */
  float i_stm  = voltageToCurrent(adcToVoltage(readADC(CH_I_STM)));
  float i_chg  = voltageToCurrent(adcToVoltage(readADC(CH_I_CHGR)));
  float i_pa   = voltageToCurrent(adcToVoltage(readADC(CH_I_PA)));

  Serial.println("\n--- EPS SENSOR VALUES ---");

  Serial.println("Temperature (°C)");
  Serial.print("CELL1 : "); Serial.println(t_cell1, 1);
  Serial.print("CELL2 : "); Serial.println(t_cell2, 1);
  Serial.print("CELL3 : "); Serial.println(t_cell3, 1);
  Serial.print("CELL4 : "); Serial.println(t_cell4, 1);
  Serial.print("BOARD : "); Serial.println(t_board, 1);

  Serial.println("\nSolar / Aux (V)");
  Serial.print("SP0 : "); Serial.println(sp0, 2);
  Serial.print("SP1 : "); Serial.println(sp1, 2);
  Serial.print("SP2 : "); Serial.println(sp2, 2);
  Serial.print("SP3 : "); Serial.println(sp3, 2);
  Serial.print("CTG : "); Serial.println(ctg, 2);

  Serial.println("\nCurrent (A)");
  Serial.print("I_STM  : "); Serial.println(i_stm, 2);
  Serial.print("I_CHGR : "); Serial.println(i_chg, 2);
  Serial.print("I_PA   : "); Serial.println(i_pa, 2);

  delay(1000);
}