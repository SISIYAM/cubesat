#include "EpsSensor.h"

/* ================= PINS ================= */
#define PIN_CS_ADC   8

#define PIN_EN_SOLAR 6
#define PIN_PGSOLAR  5
#define PIN_PGCHGR   4
#define PIN_PG_PA    3
#define PIN_STAT1    22
#define PIN_STAT2    23

/* ================= CHANNELS ================= */
// Temperature
#define CH_T_CELL1   0
#define CH_T_CELL2   1
#define CH_T_CELL3   2
#define CH_T_CELL4   3
#define CH_T_BOARD   4

// Voltage
#define CH_SP0       5
#define CH_SP1       6
#define CH_SP2       7
#define CH_SP3       8
#define CH_CTG       9

// Current
#define CH_I_STM     10
#define CH_I_CHGR    11
#define CH_I_PA      12

EpsSensor eps(PIN_CS_ADC);

void setup() {
  Serial.begin(115200);

  pinMode(PIN_EN_SOLAR, OUTPUT);
  digitalWrite(PIN_EN_SOLAR, HIGH);

  pinMode(PIN_PGSOLAR, INPUT);
  pinMode(PIN_PGCHGR, INPUT);
  pinMode(PIN_PG_PA, INPUT);
  pinMode(PIN_STAT1, INPUT);
  pinMode(PIN_STAT2, INPUT);

  eps.begin();

  Serial.println("EPS SENSOR SYSTEM STARTED (OOP)");
}

void loop() {

  Serial.println("\n--- TEMPERATURE (°C) ---");
  Serial.println(eps.readTemperature(CH_T_CELL1), 1);
  Serial.println(eps.readTemperature(CH_T_CELL2), 1);
  Serial.println(eps.readTemperature(CH_T_CELL3), 1);
  Serial.println(eps.readTemperature(CH_T_CELL4), 1);
  Serial.println(eps.readTemperature(CH_T_BOARD), 1);

  Serial.println("\n--- VOLTAGE (V) ---");
  Serial.println(eps.readVoltage(CH_SP0), 2);
  Serial.println(eps.readVoltage(CH_SP1), 2);
  Serial.println(eps.readVoltage(CH_SP2), 2);
  Serial.println(eps.readVoltage(CH_SP3), 2);
  Serial.println(eps.readVoltage(CH_CTG), 2);

  Serial.println("\n--- CURRENT (A) ---");
  Serial.println(eps.readCurrent(CH_I_STM), 2);
  Serial.println(eps.readCurrent(CH_I_CHGR), 2);
  Serial.println(eps.readCurrent(CH_I_PA), 2);

  delay(1000);
}
