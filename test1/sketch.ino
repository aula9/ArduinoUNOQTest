
#include <Arduino_LED_Matrix.h>

// Create LED Matrix object
Arduino_LED_Matrix matrix;

// Small heart frame (8 x 13)
uint8_t heartSmall[104] = {
  0,0,0,0,0,0,0,0,0,0,0,0,0,
  0,0,0,0,1,0,0,0,1,0,0,0,0,
  0,0,0,1,1,1,0,1,1,1,0,0,0,
  0,0,1,1,1,1,1,1,1,1,1,0,0,
  0,0,0,1,1,1,1,1,1,1,0,0,0,
  0,0,0,0,1,1,1,1,1,0,0,0,0,
  0,0,0,0,0,1,1,1,0,0,0,0,0,
  0,0,0,0,0,0,1,0,0,0,0,0,0
};

// Big heart frame (8 x 13)
uint8_t heartBig[104] = {
  0,0,0,0,1,0,0,0,1,0,0,0,0,
  0,0,0,1,1,1,0,1,1,1,0,0,0,
  0,0,1,1,1,1,1,1,1,1,1,0,0,
  0,1,1,1,1,1,1,1,1,1,1,1,0,
  0,1,1,1,1,1,1,1,1,1,1,1,0,
  0,0,1,1,1,1,1,1,1,1,1,0,0,
  0,0,0,1,1,1,1,1,1,1,0,0,0,
  0,0,0,0,1,1,1,1,1,0,0,0,0
};

// Empty frame
uint8_t blankFrame[104] = {0};

// Timing variables
unsigned long previousMillis = 0;

const unsigned long beatDuration = 180;
const unsigned long pauseDuration = 250;

// Animation control
uint8_t animationStep = 0;

// Display frame
void showFrame(uint8_t *frame) {
  matrix.draw(frame);
}

void setup() {

  // Initialize LED matrix
  matrix.begin();

  // Start with small heart
  showFrame(heartSmall);
}

void loop() {

  unsigned long currentMillis = millis();

  unsigned long interval;

  // Set timing for each animation step
  if (animationStep == 0 || animationStep == 2) {
    interval = beatDuration;
  } else {
    interval = pauseDuration;
  }

  // Non-blocking animation
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    switch (animationStep) {

      case 0:
        showFrame(heartBig);
        break;

      case 1:
        showFrame(heartSmall);
        break;

      case 2:
        showFrame(heartBig);
        break;

      case 3:
        showFrame(heartSmall);
        break;

      case 4:
        showFrame(blankFrame);
        break;
    }

    // Move to next animation step
    animationStep++;

    // Repeat animation
    if (animationStep > 4) {
      animationStep = 0;
    }
  }
}
