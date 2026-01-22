#include "AudioOutput.h"

void AudioOutput::init() {
    pinMode(SPEAKER_SD_PIN, OUTPUT);
    digitalWrite(SPEAKER_SD_PIN, HIGH); // Enable Speaker

    _audio.setPinout(I2S_SPEAKER_SCK_PIN, I2S_SPEAKER_WS_PIN, I2S_SPEAKER_DATA_PIN);
    _audio.setVolume(SPEAKER_VOLUME);
}

void AudioOutput::loop() {
    _audio.loop();
}

bool AudioOutput::playFile(const char* path) {
    if (!SPIFFS.exists(path)) {
        Serial.printf("[AudioOutput] File not found: %s\n", path);
        return false;
    }
    Serial.printf("[AudioOutput] Playing: %s\n", path);
    return _audio.connecttoFS(SPIFFS, path);
}

void AudioOutput::setVolume(int volume) {
    _audio.setVolume(volume);
}

bool AudioOutput::isRunning() {
    return _audio.isRunning();
}
