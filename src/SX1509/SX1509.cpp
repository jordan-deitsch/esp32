#include "SX1509.h"

namespace Expander {

// Constructor
SX1509::SX1509(
      uint8_t address,
      uint8_t pin_a,
      uint8_t pin_b,
      uint8_t pin_c,
      uint8_t pin_d) {
  this->address = address;

  stepper_pin_arr[0] = pin_a;
  stepper_pin_arr[1] = pin_b;
  stepper_pin_arr[2] = pin_c;
  stepper_pin_arr[3] = pin_d;

  stepper_shift_reg = 0x03; // Phase A = 8'b0000_0011
  step_time_msec = 1;

  for (int i = 0; i < STEPPER_NUM_PHASES; i++) {
    gpio_pin_state_arr[i] = false;
  }
}


// Initialize the SX1509 device and put the stepper in a known state
bool SX1509::setup(TwoWire &wire_port) {
  if (gpio.begin(address, wire_port) == false) {
    return false;
  }

  // Set pinMode of GPIO expander pins
  for (int i = 0; i < STEPPER_NUM_PHASES; i++) {
    gpio.pinMode(stepper_pin_arr[i], OUTPUT);
  }

  // Initialize stepper motor in known state (A)
  stepper_shift_reg = 0x03; // Phase A = 8'b0000_0011
  for (int i = 0; i < STEPPER_NUM_PHASES; i++) {
    gpio_pin_state_arr[i] = (i == 0);
    gpio.digitalWrite(stepper_pin_arr[i], gpio_pin_state_arr[i] ? HIGH : LOW);
  }

  // Set default stepper speed
  set_stepper_speed(5);

  return true;
}


// Move the stepper a signed number of half-steps (blocking)
void SX1509::stepper_move(int num_steps) {
  if (num_steps == 0) {
    return;
  }

  for (int i = 0; i < abs(num_steps); i++) {
    stepper_shift(num_steps);
    stepper_set_phases();
    delay(step_time_msec);
  }
}


// Set the stepper speed in RPM (clamped to the min/max step delay)
void SX1509::set_stepper_speed(int speed_rpm) {
  step_time_msec = (uint16_t)(60000.0f / ((float)STEPPER_STEPS_PER_REV * (float)speed_rpm));

  if (step_time_msec < STEPPER_MIN_DELAY_PER_STEP_MSEC) {
    step_time_msec = STEPPER_MIN_DELAY_PER_STEP_MSEC;
  }
  else if (step_time_msec > STEPPER_MAX_DELAY_PER_STEP_MSEC) {
    step_time_msec = STEPPER_MAX_DELAY_PER_STEP_MSEC;
  }

  Serial.printf("Stepper delay at %d RPM = %d msec", speed_rpm, step_time_msec);
  Serial.println();
}


// Rotate the shift register one bit in the given direction
void SX1509::stepper_shift(int dir) {
  uint8_t wrap_bit;

  if (dir > 0) {
    wrap_bit = (stepper_shift_reg >> 7) & 0x1;  // Get only the MSB of shift reg
    stepper_shift_reg = stepper_shift_reg << 1; // shift register 1 bit left
  }
  else {
    wrap_bit = (stepper_shift_reg & 0x1) << 7;  // Get only the LSB of shift reg
    stepper_shift_reg = stepper_shift_reg >> 1; // shift register 1 bit right
  }

  stepper_shift_reg = stepper_shift_reg | wrap_bit;
}


// Translate the shift register into expander pin outputs (only writes changed pins)
void SX1509::stepper_set_phases() {
  uint8_t phase_mask = 0x3;

  for (int i = 0; i < STEPPER_NUM_PHASES; i++) {
    if ((stepper_shift_reg & phase_mask) != 0) {
      if (gpio_pin_state_arr[i] == false) {
        gpio.digitalWrite(stepper_pin_arr[i], HIGH);
        gpio_pin_state_arr[i] = true;
      }
    }
    else {
      if (gpio_pin_state_arr[i] == true) {
        gpio.digitalWrite(stepper_pin_arr[i], LOW);
        gpio_pin_state_arr[i] = false;
      }
    }

    phase_mask = phase_mask << 2;
  }
}

} // namespace Expander
