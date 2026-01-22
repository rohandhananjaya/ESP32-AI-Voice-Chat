#ifndef AUDIO_INPUT_H
#define AUDIO_INPUT_H

#include <Arduino.h>
#include <ESP_I2S.h>
#include <vector>
#include "Config.h"

class AudioInput {
public:
    void init();
    bool startRecording();
    void continueRecording(); // Must be called in loop
    void stopRecording();
    
    bool isRecording() const { return _isRecording; }
    
    // Returns pointer to raw WAV data and sets size
    uint8_t* createWavData(size_t& outSize); 

private:
    I2SClass _i2s;
    std::vector<int16_t> _buffer;
    bool _isRecording = false;

    // Helper to calculate WAV headers
    size_t calculateWAVSize(size_t numSamples);
    uint8_t* createWAVBuffer(int16_t* samples, size_t numSamples);
};

#endif // AUDIO_INPUT_H
