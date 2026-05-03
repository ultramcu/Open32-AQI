#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <stdint.h>

struct SensorData {
  // SPS30
  float pm1_0;
  float pm2_5;
  float pm4_0;
  float pm10;
  float numPM0_5;
  float numPM1_0;
  float numPM2_5;
  float numPM4_0;
  float numPM10;
  float partSize;
  bool sps30_ok;

  // SHT30 #1
  float sht1_temp;
  float sht1_hum;
  bool sht1_ok;

  // SHT30 #2
  float sht2_temp;
  float sht2_hum;
  bool sht2_ok;

  // DS18B20
  float ds_temp;
  bool ds_ok;

  // AQI (calculated from PM2.5)
  int aqi;
  const char *aqi_level;
  const char *aqi_color;
};

extern SensorData data;

#endif
