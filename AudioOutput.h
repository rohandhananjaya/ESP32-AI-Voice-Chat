#ifndef AUDIO_OUTPUT_H
#define AUDIO_OUTPUT_H

#include <Arduino.h>
#include <Audio.h>
#include <SPIFFS.h>
#include "Config.h"

class AudioOutput {
public:
    void init();
    void loop();
    bool playFile(const char* path);
    void setVolume(int volume);
    bool isRunning();

private:
    Audio _audio;
};

#endif // AUDIO_OUTPUT_H
