#pragma once

// ================= GPIO =================
#define LM35_PIN        34
#define SDA_PIN         32
#define SCL_PIN         16

// ================= ADC =================
#define ADC_REF_VOLTAGE 3300.0
#define ADC_RESOLUTION  4096.0

// ================= TIMING =================
#define SAMPLE_INTERVAL_MS 300000           
#define SAVE_INTERVAL_MS   3600000        
#define HOUR_SAMPLES 12


// ================= PATHS =================
#define SD_TEMP_FILE "/sdcard/temp.csv"
#define NVS_NAMESPACE "TEMPLOG"
