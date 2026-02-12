#include "MemoryController.hpp"
#include "RTC.hpp"
#include "config.h"
#include "Process.hpp"

Preferences preferences;

RTCManager rtcManager;
SDCardManager sdManager;
ProcessManager processManager;

unsigned long lastSample = 0;
unsigned long lastSave   = 0;

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\n\n=== INICIANDO SISTEMA ===");
  rtcManager.beginRTC();
  sdManager.begin();
  processManager.begin(&rtcManager, &sdManager);
  processManager.initCSV();

  Serial.println("=== SISTEMA LISTO ===\n");
}

void loop() {
  unsigned long now = millis();

  // Muestreo periódico
  if ((uint32_t)(now - lastSample) >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    processManager.sampleTemperature();
  }

  // Guardado periódico
  if ((uint32_t)(now - lastSave) >= SAVE_INTERVAL_MS) {
    lastSave = now;
    processManager.saveHourData();
  }
  delay(10);
}