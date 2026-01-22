#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ----------------------------------------------------------------------------
// WiFi Credentials
// ----------------------------------------------------------------------------
#define WIFI_SSID     "Your WiFi SSID"
#define WIFI_PASSWORD "Your WiFi Password"

// ----------------------------------------------------------------------------
// OpenAI / API Configuration
// ----------------------------------------------------------------------------
#define OPENAI_API_KEY  "Your OpenAI API Key"
#define OPENAI_BASE_URL "https://api.openai.com"

// ----------------------------------------------------------------------------
// System Prompt
// ----------------------------------------------------------------------------
#define AI_SYSTEM_PROMPT "Your answers should not exceed 30 words."

// ----------------------------------------------------------------------------
// Pin Definitions
// ----------------------------------------------------------------------------

// Speaker (MAX98357A / PCM5102)
#define I2S_SPEAKER_DATA_PIN      16  // DIN
#define I2S_SPEAKER_WS_PIN        17  // LRCLK
#define I2S_SPEAKER_SCK_PIN       18  // BCLK
#define SPEAKER_SD_PIN            19  // SD (Shutdown/Enable)

// Microphone (INMP441)
#define I2S_MIC_DATA_PIN          13  // SD (Mic Data)
#define I2S_MIC_WS_PIN            14  // WS
#define I2S_MIC_SCK_PIN           15  // SCK

// Control
#define BOOT_BUTTON_PIN           0

// ----------------------------------------------------------------------------
// Audio Settings
// ----------------------------------------------------------------------------
#define MIC_SAMPLE_RATE           8000
#define MIC_BUFFER_SIZE           512
#define SPEAKER_VOLUME            15

#endif // CONFIG_H
