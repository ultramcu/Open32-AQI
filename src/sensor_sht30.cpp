#include <Arduino.h>
#include <ClosedCube_SHT31D.h>
#include "sensor_data.h"
#include "sensor_sht30.h"

static ClosedCube_SHT31D sht30_1;
static ClosedCube_SHT31D sht30_2;

void sht30Init() {
  sht30_1.begin(0x44);
  sht30_2.begin(0x45);
  Serial.println("[SHT30] Initialized (0x44, 0x45)");
}

void sht30Read() {
  SHT31D result1 = sht30_1.readTempAndHumidity(SHT3XD_REPEATABILITY_HIGH,
                                                 SHT3XD_MODE_POLLING,
                                                 50);
  if (result1.error == SHT3XD_NO_ERROR) {
    data.sht1_temp = result1.t;
    data.sht1_hum  = result1.rh;
    data.sht1_ok   = true;
  } else {
    data.sht1_ok = false;
  }

  SHT31D result2 = sht30_2.readTempAndHumidity(SHT3XD_REPEATABILITY_HIGH,
                                                 SHT3XD_MODE_POLLING,
                                                 50);
  if (result2.error == SHT3XD_NO_ERROR) {
    data.sht2_temp = result2.t;
    data.sht2_hum  = result2.rh;
    data.sht2_ok   = true;
  } else {
    data.sht2_ok = false;
  }
}
