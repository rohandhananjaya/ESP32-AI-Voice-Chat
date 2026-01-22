#ifndef OPENAI_CLIENT_H
#define OPENAI_CLIENT_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <SPIFFS.h>
#include "Config.h"

class OpenAIClient {
public:
    OpenAIClient();
    
    // Converts WAV data to text
    String speechToText(uint8_t* wavData, size_t size);
    
    // Sends text to LLM and gets response
    String chatCompletion(String message);
    
    // Converts text to speech and saves to SPIFFS
    bool textToSpeech(String text, const char* savePath);

private:
    String _apiKey;
    String _apiBaseUrl;
    String _chatUrl;
    String _ttsUrl;
    String _sttUrl;

    String _buildChatPayload(String message);
    String _extractChatResponse(String jsonResponse);
};

#endif // OPENAI_CLIENT_H
