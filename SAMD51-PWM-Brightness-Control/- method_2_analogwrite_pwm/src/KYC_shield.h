#ifndef KYC_SHIELD_H
#define KYC_SHIELD_H

#include <Arduino.h>

// --- LED Driver (Register-Level Control) ---
void shield_led_yellow_init();       // Initialize yellow LED pin
void shield_led_yellow_on();         // Turn on yellow LED
void shield_led_yellow_off();        // Turn off yellow LED
void shield_led_yellow_toggle();     // Toggle yellow LED state

// --- LED PWM Driver (Arduino API) ---
void shield_led_set_brightness(uint8_t level); // Set LED brightness (0–255)

// --- Button Driver (Arduino API) ---
void shield_button1_init();          // Initialize button 1
void shield_button2_init();          // Initialize button 2
bool shield_is_button1_pressed();    // Check if button 1 is pressed
bool shield_is_button2_pressed();    // Check if button 2 is pressed
void shield_button1_attach_interrupt(void (*user_isr)()); // Attach ISR to button 1
void shield_button2_attach_interrupt(void (*user_isr)()); // Attach ISR to button 2

#endif