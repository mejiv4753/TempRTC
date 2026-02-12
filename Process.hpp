#pragma once
#include "RTC.hpp"
#include "MemoryController.hpp"
#include "config.h"

struct Sample {
  int64_t ts;
  float temp;
};

class ProcessManager {
private:
  RTCManager* rtc;
  SDCardManager* sd;

  Sample samples[HOUR_SAMPLES];
  int sampleIndex = 0;

public:
  void begin(RTCManager* rtcManager, SDCardManager* sdManager) {
    rtc = rtcManager;
    sd  = sdManager;

    memset(samples, 0, sizeof(samples));
  }

  void initCSV() {
    if (!sd->fileExists(SD_TEMP_FILE)) {
      sd->appendLine(SD_TEMP_FILE, "timestamp,tempC");
    }
  }

  // ===== TEMPERATURA DESDE RTC DS3231 =====
  float readTemperature() {
    if (!rtc) {
      Serial.println("[ERROR] RTC no inicializado");
      return -127.0;
    }
    
    // Leer temperatura directamente del DS3231
    float tempC = rtc->getTemperature();
    return tempC;
  }

  void sampleTemperature() {
    float temp = readTemperature();
    int64_t ts = rtc->getTimestampUTC();

    if (temp < -40.0 || temp > 100.0) {
      Serial.printf("[WARN] Temperatura fuera de rango: %.2f°C\n", temp);
      return;
    }

    samples[sampleIndex] = {ts, temp};

    // Optional local backup
    LocalMemoryController::saveSample(sampleIndex, ts, temp);

    Serial.printf("[SAMPLE] %lld, %.2f°C (DS3231)\n", ts, temp);

    sampleIndex++;
    if (sampleIndex >= HOUR_SAMPLES) sampleIndex = 0;
  }

  void saveHourData() {
    char line[64];
    int savedCount = 0;

    for (int i = 0; i < HOUR_SAMPLES; i++) {
      if (samples[i].ts == 0) continue;
      
      snprintf(line, sizeof(line), "%lld,%.2f", samples[i].ts, samples[i].temp);
      sd->appendLine(SD_TEMP_FILE, line);
      savedCount++;
    }

    LocalMemoryController::clear();
    memset(samples, 0, sizeof(samples));
    sampleIndex = 0;

    Serial.printf("[SD] %d muestras guardadas en %s\n", savedCount, SD_TEMP_FILE);
  }

};