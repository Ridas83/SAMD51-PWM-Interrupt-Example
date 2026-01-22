#include <Adafruit_ZeroTimer.h>     // Ajastinkirjasto SAMD51-mikro-ohjaimelle
#include "KYC_Shield.h"             // Kirjasto, joka sisältää LEDin ja painikkeiden alustukset

// Luodaan ajastinobjekti TC3-ajastimelle
Adafruit_ZeroTimer zerotimer = Adafruit_ZeroTimer(3);

// PWM:n duty cycle (0–100 %). Alussa LED on sammuksissa.
volatile int dutyPercent = 0;

// Muuttuja LEDin tilan seuraamiseen (true = päällä, false = pois)
volatile bool ledOn = false;

// Ajastimen keskeytyskäsittelijä. Ohjaa keskeytykset oikeaan ISR-funktioon.
void TC3_Handler() {
  Adafruit_ZeroTimer::timerHandler(3);
}

// Ajastimen keskeytysfunktio, joka ohjaa LEDin tilaa duty cycle -arvon mukaan
void pwmISR() {
  // Jos kirkkaus on 0 %, pidetään LED pois päältä eikä vaihdeta tilaa
  if (dutyPercent == 0) {
    shield_led_yellow_off();
    return;
  }

  // Jos kirkkaus on 100 %, pidetään LED päällä eikä vaihdeta tilaa
  if (dutyPercent == 100) {
    shield_led_yellow_on();
    return;
  }

  // Muulloin vaihdetaan LEDin tilaa ja asetetaan seuraava ajastinjakso
  if (ledOn) {
    shield_led_yellow_off();
    ledOn = false;

    // Lasketaan OFF-aika mikrosekunteina
    int offTime = 1000 - (1000 * dutyPercent / 100);
    zerotimer.setCompare(0, offTime * 48); // 48 MHz kellolla
  } else {
    shield_led_yellow_on();
    ledOn = true;

    // Lasketaan ON-aika mikrosekunteina
    int onTime = 1000 * dutyPercent / 100;
    zerotimer.setCompare(0, onTime * 48); // 48 MHz kellolla
  }
}

// Painike 1 keskeytys: kirkastaa LEDiä nostamalla duty cyclea
void button1ISR() {
  if (dutyPercent < 100) {
    dutyPercent += 5;
    if (dutyPercent > 100) dutyPercent = 100; // Varmistetaan raja
  }
}

// Painike 2 keskeytys: himmentää LEDiä laskemalla duty cyclea
void button2ISR() {
  if (dutyPercent > 0) {
    dutyPercent -= 5;
    if (dutyPercent < 0) dutyPercent = 0; // Varmistetaan raja
  }
}

// setup(): alustaa LEDin, painikkeet ja ajastimen
void setup() {
  shield_led_yellow_init();        // LEDin alustus
  shield_button1_init();           // Painike 1 alustus
  shield_button2_init();           // Painike 2 alustus

  // Liitetään painikkeisiin keskeytyskäsittelijät
  shield_button1_attach_interrupt(button1ISR);
  shield_button2_attach_interrupt(button2ISR);

  // Ajastimen konfigurointi: ei prescaleria, 16-bittinen laskuri, PWM-aaltomuoto
  zerotimer.configure(
    TC_CLOCK_PRESCALER_DIV1,
    TC_COUNTER_SIZE_16BIT,
    TC_WAVE_GENERATION_NORMAL_PWM
  );

  // Liitetään ajastimen keskeytysfunktio
  zerotimer.setCallback(true, TC_CALLBACK_CC_CHANNEL0, pwmISR);

  // Asetetaan ensimmäinen jakso: 1 ms (48000 sykliä @ 48 MHz)
  zerotimer.setCompare(0, 48000);

  // Käynnistetään ajastin
  zerotimer.enable(true);
}

// loop(): ei tarvita, koska kaikki tapahtuu keskeytyksillä
void loop() {
  // Ei tarvita mitään loopissa
}
