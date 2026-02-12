#pragma once
#include <Wire.h>
#include <RTClib.h>
#include "config.h"

class RTCManager {
private:
  RTC_DS3231 rtc;
  bool initialized = false;
  float tempOffset = 0.0;

public:
  void beginRTC() {
    Wire.begin(SDA_PIN, SCL_PIN);

    if (rtc.begin()) {
      initialized = true;
      Serial.println("[RTC] OK");
      
      if (rtc.lostPower()) {
        Serial.println("[RTC] Lost power - time not set");
      }
    } else {
      Serial.println("[RTC] ERROR");
    }
  }

  float getTemperature() {
    if (!initialized) {
      Serial.println("[RTC] ERROR: No inicializado");
      return -127.0;
    }
    
    float temp = rtc.getTemperature();
    return temp + tempOffset;  
  }

  String getTemperatureString() {
    float temp = getTemperature();
    char buf[16];
    snprintf(buf, sizeof(buf), "%.2f°C", temp);
    return String(buf);
  }

  void setTemperatureOffset(float offset) {
    tempOffset = offset;
    Serial.printf("[RTC] Offset de temperatura: %.2f°C\n", offset);
  }

  int64_t getTimestampUTC() {
    if (!initialized) return -1;
    DateTime now = rtc.now();
    return (uint64_t)now.unixtime();
  }

  String getDateTimeString() {
    if (!initialized) return "RTC_ERROR";
    DateTime now = rtc.now();
    char buf[32];
    sprintf(buf, "%02d/%02d/%04d %02d:%02d:%02d",
            now.day(), now.month(), now.year(),
            now.hour(), now.minute(), now.second());
    return String(buf);
  }
};