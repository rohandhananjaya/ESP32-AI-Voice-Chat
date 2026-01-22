/*
 * ESP32-S3 AI Voice Chat Assistant
 * 
 * Developed by: Rohan Dhananjaya
 * Date: 2026-01-22
 * Version: 1.0
 * License: MIT
 */

#include <Arduino.h>
#include <SPIFFS.h>
#include "Config.h"
#include "NetworkManager.h"
#include "AudioInput.h"
#include "AudioOutput.h"
#include "OpenAIClient.h"

// Global Objects
AudioInput audioInput;
AudioOutput audioOutput;
OpenAIClient aiClient;

// State
bool buttonPressed = false;
bool wasButtonPressed = false;

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n\n--- ESP32-S3 AI Voice Chat Assistant ---");

    // Init SPIFFS
    if (!SPIFFS.begin(true)) {
        Serial.println("SPIFFS Mount Failed");
        return;
    }

    // Init Modules
    CustomNetworkManager::connect(WIFI_SSID, WIFI_PASSWORD);
    
    audioOutput.init();
    audioInput.init();
    
    // Init Button
    pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
    
    Serial.println("Ready! Hold BOOT button to speak.");
}

void loop() {
    audioOutput.loop();
    
    buttonPressed = (digitalRead(BOOT_BUTTON_PIN) == LOW);
    
    // Start Recording
    if (buttonPressed && !wasButtonPressed && !audioInput.isRecording()) {
        delay(50); // Debounce
        if (audioInput.startRecording()) {
            wasButtonPressed = true;
        }
    }
    
    // Stop Recording & Process
    else if (!buttonPressed && wasButtonPressed && audioInput.isRecording()) {
        audioInput.stopRecording();
        wasButtonPressed = false;
        Serial.println("Processing Audio...");
        
        size_t wavSize = 0;
        uint8_t* wavData = audioInput.createWavData(wavSize);
        
        if (wavData && wavSize > 0) {
            String text = aiClient.speechToText(wavData, wavSize);
            free(wavData); // Free buffer
            
            if (text.length() > 0) {
                String reply = aiClient.chatCompletion(text);
                if (reply.length() > 0) {
                    Serial.println("AI: " + reply);
                    if (aiClient.textToSpeech(reply, "/tts.mp3")) {
                        audioOutput.playFile("/tts.mp3");
                    }
                }
            } else {
                Serial.println("Could not hear you clearly.");
            }
        }
    }
    
    // Continue Recording Loop
    else if (buttonPressed && audioInput.isRecording()) {
        audioInput.continueRecording();
    }
    
    delay(1);
}
