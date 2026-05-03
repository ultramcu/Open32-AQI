#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"
#include "sensor_data.h"
#include "sensor_ds18b20.h"

static OneWire oneWire(DS18B20_PIN);
static DallasTemperature ds18b20(&oneWire);

void ds18b20Init() {
  ds18b20.begin();
  Serial.printf("[DS18B20] Found %d device(s)\n", ds18b20.getDeviceCount());
}

void ds18b20Read() {
  ds18b20.requestTemperatures();
  float t = ds18b20.getTempCByIndex(0);
  if (t != DEVICE_DISCONNECTED_C) {
    data.ds_temp = t;
    data.ds_ok = true;
  } else {
    data.ds_ok = false;
  }
}
