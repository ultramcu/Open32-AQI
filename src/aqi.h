#ifndef AQI_H
#define AQI_H

struct AQIResult {
  int aqi;             // 0-500
  const char *level;   // "Good", "Moderate", etc.
  const char *color;   // "green", "yellow", "red", etc.
};

// Calculate US EPA AQI from PM2.5 concentration (ug/m3)
AQIResult calculateAQI(float pm25);

#endif
