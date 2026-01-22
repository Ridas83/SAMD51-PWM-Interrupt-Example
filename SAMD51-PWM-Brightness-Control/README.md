Comparison of the Two PWM Methods

This repository contains two different implementations of LED brightness control on the Adafruit Metro M4 (SAMD51). Both approaches achieve the same functional goal, but they differ significantly in architecture, complexity, and level of hardware control.

Method 1 — Interrupt‑Driven PWM (Low‑Level Approach)
Located in: method_1_interrupt_pwm/
- Implements PWM manually using the TC3 hardware timer
- Uses compare interrupts to toggle the LED at precise microsecond intervals
- Button presses are handled using external interrupts
- The loop() function remains empty
- Provides full control over:
- PWM frequency
- Duty cycle timing
- LED ON/OFF phases
- Suitable for learning microcontroller internals or building timing‑critical systems

Method 2 — analogWrite‑Based PWM (High‑Level Approach)
Located in: method_2_analogwrite_pwm/
- Uses Arduino’s built‑in analogWrite() function
- PWM generation is handled by the microcontroller’s default hardware PWM module
- Button presses are read in the loop() using polling
- Includes a small delay for debouncing
- Much simpler and easier to understand
- Suitable for beginners or quick prototyping
