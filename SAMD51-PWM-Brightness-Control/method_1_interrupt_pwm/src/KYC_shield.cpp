#include "KYC_shield.h"

#define LED_PIN 5
#define BUTTON1_PIN 2
#define BUTTON2_PIN 3

void shield_led_yellow_init() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort]
      .DIRSET.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

void shield_led_yellow_on() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort]
      .OUTSET.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

void shield_led_yellow_off() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort]
      .OUTCLR.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

void shield_led_yellow_toggle() {
  PORT->Group[g_APinDescription[LED_PIN].ulPort]
      .OUTTGL.reg = (1 << g_APinDescription[LED_PIN].ulPin);
}

void shield_led_set_brightness(uint8_t level) {
  analogWrite(LED_PIN, level);
}

void shield_button1_init() {
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
}

void shield_button2_init() {
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
}

bool shield_is_button1_pressed() {
  return digitalRead(BUTTON1_PIN) == LOW;
}

bool shield_is_button2_pressed() {
  return digitalRead(BUTTON2_PIN) == LOW;
}

void shield_button1_attach_interrupt(void (*user_isr)()) {
  attachInterrupt(digitalPinToInterrupt(BUTTON1_PIN), user_isr, FALLING);
}

void shield_button2_attach_interrupt(void (*user_isr)()) {
  attachInterrupt(digitalPinToInterrupt(BUTTON2_PIN), user_isr, FALLING);
}

