# ESP32-S3 AI Chat Assistant

A voice-controlled AI assistant running on the ESP32-S3. This project uses OpenAI's API for Speech-to-Text (Whisper), Chat Completion (GPT-4o-mini), and Text-to-Speech (TTS).

## Features
- **Voice Activation**: Hold the BOOT button to record your voice.
- **Speech-to-Text**: Converts I2S microphone audio to text via Whisper API.
- **Conversational AI**: Powered by OpenAI GPT models.
- **Text-to-Speech**: Plays back the AI's response using I2S speaker.
- **Modular Design**: Clean separation of concerns for Audio, Network, and AI logic.

## Hardware Requirements
- **ESP32-S3** (e.g., N16R8 or similar)
- **I2S Microphone** (INMP441)
- **I2S Amplifier** (MAX98357A) or DAC (PCM5102)
- Push button (Built-in BOOT button used by default)

## Wiring

### Microphone (INMP441)
| Pin  | ESP32 GPIO |
|------|------------|
| SCK  | 15         |
| WS   | 14         |
| SD   | 13         |
| VDD  | 3.3V       |
| GND  | GND        |

### Speaker (MAX98357A)
| Pin  | ESP32 GPIO |
|------|------------|
| BCLK | 18         |
| LRC  | 17         |
| DIN  | 16         |
| SD   | 19         |
| VIN  | 5V / 3.3V  |
| GND  | GND        |

## Configuration
Edit `Config.h` to set your credentials:
```cpp
const char* WIFI_SSID     = "Your_WiFi_SSID";
const char* WIFI_PASSWORD = "Your_WiFi_Password";
const char* OPENAI_API_KEY = "sk-proj-....";
```

## Dependencies
Install the following libraries via Arduino Library Manager or PlatformIO:
- **ArduinoJson** by Benoit Blanchon
- **ESP32-audioI2S** by Schreibfaul1
- **ESP_I2S** (Expressif Systems)

## How to Run
1. Open `ESP32_AI_Voice_Chat.ino` in Arduino IDE.
2. Select your ESP32-S3 board.
3. Select the partition scheme Huge app (3MB No OTA/1MB SPIFFS).
4. Upload to the board.
5. Open Serial Monitor at 115200 baud.

## License
MIT
