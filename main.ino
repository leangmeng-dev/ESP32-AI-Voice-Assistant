#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <driver/i2s.h>
#include <ArduinoJson.h>

// 1. YOUR CREDENTIALS
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* google_api_key = "YOUR_GOOGLE_CLOUD_API_KEY"; 

// 2. WIRING PINOUTS (Update these to match your board)
// INMP441 Microphone Pins
#define I2S_MIC_WS 2
#define I2S_MIC_SD 41
#define I2S_MIC_SCK 42

// MAX98357A Speaker Pins
#define I2S_SPEAKER_BCLK 12
#define I2S_SPEAKER_LRC 13
#define I2S_SPEAKER_DOUT 14

void setup() {
  Serial.begin(115200);
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  // Initialize I2S for Microphone (Input)
  initMicrophone();
  
  // Initialize I2S for Speaker (Output)
  initSpeaker();
}

void loop() {
  // 1. Wait for a trigger (e.g., loud noise or a button press)
  if (detectVoiceOrButtonPress()) {
    
    // 2. Record audio to PSRAM buffer
    byte* audioBuffer = recordAudio(); 
    
    // 3. Send to Google Speech-to-Text
    String userText = getSpeechToText(audioBuffer);
    Serial.println("You said: " + userText);
    
    // 4. Send text to Gemini API
    String geminiResponse = getGeminiResponse(userText);
    Serial.println("Gemini says: " + geminiResponse);
    
    // 5. Send text to Google Text-to-Speech and stream to speaker
    playTextToSpeech(geminiResponse);
  }
}

// ... (Functions for HTTPClient POST requests and I2S config go here)