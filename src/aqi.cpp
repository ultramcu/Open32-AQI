#include "aqi.h"

// US EPA PM2.5 AQI breakpoints (ug/m3, 24-hour average)
// https://www.airnow.gov/aqi/aqi-basics/
//
// AQI Range   | PM2.5 (ug/m3)  | Level
// 0-50        | 0.0-12.0       | Good
// 51-100      | 12.1-35.4      | Moderate
// 101-150     | 35.5-55.4      | Unhealthy for Sensitive Groups
// 151-200     | 55.5-150.4     | Unhealthy
// 201-300     | 150.5-250.4    | Very Unhealthy
// 301-500     | 250.5-500.4    | Hazardous

struct Breakpoint {
  float c_lo;
  float c_hi;
  int i_lo;
  int i_hi;
  const char *level;
  const char *color;
};

static const Breakpoint BP[] = {
  {  0.0f,  12.0f,   0,  50, "Good",                        "green"  },
  { 12.1f,  35.4f,  51, 100, "Moderate",                    "yellow" },
  { 35.5f,  55.4f, 101, 150, "Unhealthy for Sensitive",     "orange" },
  { 55.5f, 150.4f, 151, 200, "Unhealthy",                   "red"    },
  {150.5f, 250.4f, 201, 300, "Very Unhealthy",              "purple" },
  {250.5f, 500.4f, 301, 500, "Hazardous",                   "maroon" },
};

static const int BP_COUNT = sizeof(BP) / sizeof(BP[0]);

AQIResult calculateAQI(float pm25) {
  if (pm25 < 0.0f) pm25 = 0.0f;

  for (int i = 0; i < BP_COUNT; i++) {
    if (pm25 <= BP[i].c_hi) {
      int aqi = (int)(((float)(BP[i].i_hi - BP[i].i_lo) /
                        (BP[i].c_hi - BP[i].c_lo)) *
                       (pm25 - BP[i].c_lo) + BP[i].i_lo + 0.5f);
      return { aqi, BP[i].level, BP[i].color };
    }
  }

  // Beyond 500.4 ug/m3
  return { 500, "Hazardous", "maroon" };
}
