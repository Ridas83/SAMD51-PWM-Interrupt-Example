#include "KYC_Shield.h"

// Define pin numbers for LED and buttons
#define LED_PIN 5
#define BUTTON1_PIN 3
#define BUTTON2_PIN 2

// --- LED Control Using Registers ---

// Configure LED pin as output using direct register access
void shield_led_yellow_init() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort].DIRSET.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

// Set LED pin high to turn on the LED
void shield_led_yellow_on() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort].OUTSET.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

// Set LED pin low to turn off the LED
void shield_led_yellow_off() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort].OUTCLR.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

// Toggle LED state (on/off)
void shield_led_yellow_toggle() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort].OUTTGL.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

// --- LED Brightness Control Using PWM ---

// Set LED brightness using Arduino's analogWrite (PWM)
void shield_led_set_brightness(uint8_t level) {
  analogWrite(LED_PIN, level); // Level range: 0 (off) to 255 (full brightness)
}

// --- Button Initialization and Reading ---

// Configure button 1 pin as input with internal pull-up resistor
void shield_button1_init() {
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
}

// Configure button 2 pin as input with internal pull-up resistor
void shield_button2_init() {
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
}

// Return true if button 1 is pressed (active low)
bool shield_is_button1_pressed() {
  return digitalRead(BUTTON1_PIN) == LOW;
}

// Return true if button 2 is pressed (active low)
bool shield_is_button2_pressed() {
  return digitalRead(BUTTON2_PIN) == LOW;
}

// Attach external interrupt to button 1 (triggered on falling edge)
void shield_button1_attach_interrupt(void (*user_isr)()) {
  attachInterrupt(digitalPinToInterrupt(BUTTON1_PIN), user_isr, FALLING);
}

// Attach external interrupt to button 2 (triggered on falling edge)
void shield_button2_attach_interrupt(void (*user_isr)()) {
  attachInterrupt(digitalPinToInterrupt(BUTTON2_PIN), user_isr, FALLING);
}