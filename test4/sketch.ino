
#include <Arduino_LED_Matrix.h>
#include <Arduino_RouterBridge.h>
#include <math.h>

Arduino_LED_Matrix matrix;

// 8 x 13 Heart Mask
const uint8_t heartMask[104] = {
  0,0,0,0,1,0,0,0,1,0,0,0,0,
  0,0,0,1,1,1,0,1,1,1,0,0,0,
  0,0,1,1,1,1,1,1,1,1,1,0,0,
  0,1,1,1,1,1,1,1,1,1,1,1,0,
  0,1,1,1,1,1,1,1,1,1,1,1,0,
  0,0,1,1,1,1,1,1,1,1,1,0,0,
  0,0,0,1,1,1,1,1,1,1,0,0,0,
  0,0,0,0,1,1,1,1,1,0,0,0,0
};

// Grayscale display buffer
uint8_t frame[104];

// Animation settings
volatile bool heartbeatEnabled = true;
volatile int heartbeatBPM = 72;

unsigned long previousFrame = 0;

const unsigned long frameInterval = 25;

// Receive commands from Python
void setHeartbeat(bool enabled, int bpm) {

  heartbeatEnabled = enabled;

  if (bpm < 40) bpm = 40;
  if (bpm > 140) bpm = 140;

  heartbeatBPM = bpm;
}

// Draw smooth heartbeat
void updateHeart() {

  unsigned long now = millis();

  if (now - previousFrame < frameInterval) {
    return;
  }

  previousFrame = now;

  if (!heartbeatEnabled) {

    for (int i = 0; i < 104; i++) {
      frame[i] = 0;
    }

    matrix.draw(frame);
    return;
  }

  // Calculate heartbeat phase
  float frequency = heartbeatBPM / 60.0;

  float phase = 2.0 * PI * frequency *
                (now / 1000.0);

  // Smooth brightness wave
  float wave = (sin(phase) + 1.0) / 2.0;

  // Map brightness to 1-7
  uint8_t brightness = 1 + (uint8_t)(wave * 6.0);

  // Apply brightness to heart pixels
  for (int i = 0; i < 104; i++) {

    if (heartMask[i] == 1) {
      frame[i] = brightness;
    } else {
      frame[i] = 0;
    }
  }

  matrix.draw(frame);
}

void setup() {

  matrix.begin();

  // Enable 3-bit grayscale (8 levels)
  matrix.setGrayscaleBits(3);

  // Start Arduino Bridge
  Bridge.begin();

  // Register Python command
  Bridge.provide_safe("set_heartbeat", setHeartbeat);
}

void loop() {

  updateHeart();

}
