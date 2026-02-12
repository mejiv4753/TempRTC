#pragma once
#include <Arduino.h>
#include <Preferences.h>
#include "config.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "driver/sdmmc_host.h"
#include "driver/sdmmc_defs.h"

extern Preferences preferences;

// ===================== LOCAL MEMORY (NVS) =====================
class LocalMemoryController {
public:
  static void saveSample(int index, int64_t ts, float temp) {
    preferences.begin(NVS_NAMESPACE, false);
    char key[16];

    sprintf(key, "s%d_ts", index);
    preferences.putLong64(key, ts);

    sprintf(key, "s%d_t", index);
    preferences.putFloat(key, temp);

    preferences.end();
  }

  static void clear() {
    preferences.begin(NVS_NAMESPACE, false);
    preferences.clear();
    preferences.end();
  }
};

// ===================== SD CARD MANAGER (SDMMC NATIVE) =====================
class SDCardManager {

private:
  sdmmc_card_t* card;

public:
  SDCardManager() {}

  bool begin() {

    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.flags = SDMMC_HOST_FLAG_1BIT;   // 1-bit mode
    host.max_freq_khz = SDMMC_FREQ_PROBING;

    sdmmc_slot_config_t slot_config = SDMMC_SLOT_CONFIG_DEFAULT();

    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
      .format_if_mount_failed = false,
      .max_files = 5
    };

    esp_err_t ret = esp_vfs_fat_sdmmc_mount("/sdcard", &host, &slot_config, &mount_config, &card);
    if (ret != ESP_OK) {
      Serial.printf("[SD] Mount failed: %s\n", esp_err_to_name(ret));
      return false;
    }

    Serial.println("[SD] SDMMC mounted OK");
    return true;
  }

  bool fileExists(const char* path) {
    struct stat st;
    return (stat(path, &st) == 0);
  }

  void appendLine(const char* path, const char* line) {
    FILE* f = fopen(path, "a");
    if (!f) {
      Serial.println("[SD] Write error");
      return;
    }
    fprintf(f, "%s\n", line);
    fclose(f);
  }
};
