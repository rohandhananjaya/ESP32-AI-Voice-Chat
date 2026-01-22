#include "AudioInput.h"

void AudioInput::init() {
    _i2s.setPins(I2S_MIC_SCK_PIN, I2S_MIC_WS_PIN, -1, I2S_MIC_DATA_PIN);
}

bool AudioInput::startRecording() {
    if (_isRecording) return false;

    Serial.println("[AudioInput] Starting Recording...");
    _buffer.clear();

    // Init I2S Driver
    if (!_i2s.begin(I2S_MODE_STD, MIC_SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
        Serial.println("[AudioInput] Failed to initialize I2S!");
        return false;
    }

    _isRecording = true;
    return true;
}

void AudioInput::continueRecording() {
    if (!_isRecording) return;

    int16_t samples[MIC_BUFFER_SIZE];
    size_t bytesRead = _i2s.readBytes((char*)samples, MIC_BUFFER_SIZE * sizeof(int16_t));

    if (bytesRead > 0) {
        size_t count = bytesRead / sizeof(int16_t);
        for (size_t i = 0; i < count; i++) {
            _buffer.push_back(samples[i]);
        }
    }
}

void AudioInput::stopRecording() {
    if (!_isRecording) return;
    
    _i2s.end();
    _isRecording = false;
    Serial.printf("[AudioInput] Recording finished. Samples: %d\n", _buffer.size());
}

uint8_t* AudioInput::createWavData(size_t& outSize) {
    if (_buffer.empty()) {
        outSize = 0;
        return nullptr;
    }
    uint8_t* wav = createWAVBuffer(_buffer.data(), _buffer.size());
    if (wav) {
        outSize = calculateWAVSize(_buffer.size());
    } else {
        outSize = 0;
    }
    return wav;
}

size_t AudioInput::calculateWAVSize(size_t numSamples) {
    return 44 + numSamples * 2;
}

uint8_t* AudioInput::createWAVBuffer(int16_t* samples, size_t numSamples) {
    size_t wavSize = calculateWAVSize(numSamples);
    uint8_t* buf = (uint8_t*)malloc(wavSize);
    if (!buf) return nullptr;

    // WAV Header
    uint8_t header[44] = {
        'R','I','F','F', 0,0,0,0, 'W','A','V','E', 'f','m','t',' ',
        16,0,0,0, 1,0, 1,0, 0,0,0,0, 0,0,0,0, 2,0, 16,0, 'd','a','t','a', 0,0,0,0
    };
    uint32_t chunkSize = wavSize - 8;
    uint32_t sampleRate = MIC_SAMPLE_RATE;
    uint32_t byteRate = sampleRate * 2;
    uint32_t dataSize = numSamples * 2;

    memcpy(&header[4], &chunkSize, 4);
    memcpy(&header[24], &sampleRate, 4);
    memcpy(&header[28], &byteRate, 4);
    memcpy(&header[40], &dataSize, 4);

    memcpy(buf, header, 44);
    memcpy(buf + 44, samples, dataSize);
    return buf;
}
