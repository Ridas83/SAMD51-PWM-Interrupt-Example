#include "KYC_Shield.h"

uint8_t brightness = 0;           // PWM value for LED brightness (0–255)
const uint8_t step = 50;          // Brightness adjustment step size
bool prevButton1 = false;         // Previous state of button 1
bool prevButton2 = false;         // Previous state of button 2

void setup() {
  shield_led_yellow_init();               // Initialize yellow LED pin
  shield_button1_init();                  // Initialize button 1 pin
  shield_button2_init();                  // Initialize button 2 pin
  shield_led_set_brightness(brightness); // Set initial brightness
}

void loop() {
  bool currButton1 = shield_is_button1_pressed(); // Read current state of button 1
  bool currButton2 = shield_is_button2_pressed(); // Read current state of button 2

  // If button 1 is newly pressed, increase brightness
  if (currButton1 && !prevButton1) {
    if (brightness <= 255 - step) {
      brightness += step; // Increase brightness by step
    } else {
      brightness = 255;   // Cap brightness at maximum
    }
  }

  // If button 2 is newly pressed, decrease brightness
  if (currButton2 && !prevButton2) {
    if (brightness >= step) {
      brightness -= step; // Decrease brightness by step
    } else {
      brightness = 0;     // Minimum brightness
    }
  }

  shield_led_set_brightness(brightness); // Apply updated brightness to LED

  // Update previous button states for edge detection
  prevButton1 = currButton1;
  prevButton2 = currButton2;

  delay(20); // Debounce delay and rate-limiting for brightness changes
}