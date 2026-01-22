#ifndef KYC_SHIELD_H
#define KYC_SHIELD_H

#include <Arduino.h>

// --- LED rekisteritasolla ---
void shield_led_yellow_init();
void shield_led_yellow_on();
void shield_led_yellow_off();
void shield_led_yellow_toggle();

// --- PWM ---
void shield_led_set_brightness(uint8_t level);

// --- Nappien ohjaus ---
void shield_button1_init();
void shield_button2_init();
bool shield_is_button1_pressed();
bool shield_is_button2_pressed();
void shield_button1_attach_interrupt(void (*user_isr)());
void shield_button2_attach_interrupt(void (*user_isr)());

#endif
