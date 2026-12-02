#include "GpioUnipolar.h"

// Constructor (creates an unattached motor)
GpioUnipolar::GpioUnipolar() {
  gpio = nullptr;
  shift_reg = 0x03; // Phase A = 8'b0000_0011
  step_time_msec = MIN_DELAY_PER_STEP_MSEC;
  direction = 1;
  continuous = false;

  for (int i = 0; i < NUM_PHASES; i++) {
    pin_arr[i] = 0;
    pin_state_arr[i] = false;
  }
}


// Attach to an SX1509 driver and put the motor in a known state (called by Expander)
void GpioUnipolar::attach(SX1509 *gpio, const uint8_t pins[NUM_PHASES]) {
  this->gpio = gpio;

  // Set pinMode of GPIO expander pins
  for (int i = 0; i < NUM_PHASES; i++) {
    pin_arr[i] = pins[i];
    gpio->pinMode(pin_arr[i], OUTPUT);
  }

  // Initialize stepper motor in known state (A)
  shift_reg = 0x03; // Phase A = 8'b0000_0011
  for (int i = 0; i < NUM_PHASES; i++) {
    pin_state_arr[i] = (i == 0);
    gpio->digitalWrite(pin_arr[i], pin_state_arr[i] ? HIGH : LOW);
  }

  // Set default stepper speed
  set_speed(DEFAULT_SPEED_RPM);
}


// Move the stepper a number of half-steps in the current direction (blocking)
void GpioUnipolar::step(unsigned long steps) {
  if (gpio == nullptr) {
    return;
  }

  for (unsigned long i = 0; i < steps; i++) {
    shift();
    set_phases();
    delay(step_time_msec);
  }
}


// Set the stepper speed in RPM (clamped to the min/max step delay)
void GpioUnipolar::set_speed(int speed_rpm) {
  if (speed_rpm <= 0) {
    Serial.println("ERROR: Stepper motor speed must be > 0 RPM");
    return;
  }

  step_time_msec = (uint16_t)(60000.0f / ((float)STEPS_PER_REV * (float)speed_rpm));

  if (step_time_msec < MIN_DELAY_PER_STEP_MSEC) {
    step_time_msec = MIN_DELAY_PER_STEP_MSEC;
  }
  else if (step_time_msec > MAX_DELAY_PER_STEP_MSEC) {
    step_time_msec = MAX_DELAY_PER_STEP_MSEC;
  }

  Serial.printf("Stepper delay at %d RPM = %d msec", speed_rpm, step_time_msec);
  Serial.println();
}


// Set motor direction
void GpioUnipolar::set_direction(int dir) {
  if (dir == 1 || dir == -1) direction = dir;
  else Serial.println("ERROR: Stepper motor invalid direction");
}


// Update continuous private variable
void GpioUnipolar::set_continuous(bool cont) {
  continuous = cont;
}


// Get continuous private variable (always false for an unattached motor)
bool GpioUnipolar::get_continuous() {
  return continuous && (gpio != nullptr);
}


// True once the motor has been added to an Expander
bool GpioUnipolar::is_attached() {
  return gpio != nullptr;
}


// Rotate the shift register one bit in the current direction
void GpioUnipolar::shift() {
  uint8_t wrap_bit;

  if (direction > 0) {
    wrap_bit = (shift_reg >> 7) & 0x1;  // Get only the MSB of shift reg
    shift_reg = shift_reg << 1;         // shift register 1 bit left
  }
  else {
    wrap_bit = (shift_reg & 0x1) << 7;  // Get only the LSB of shift reg
    shift_reg = shift_reg >> 1;         // shift register 1 bit right
  }

  shift_reg = shift_reg | wrap_bit;
}


// Translate the shift register into expander pin outputs (only writes changed pins)
void GpioUnipolar::set_phases() {
  uint8_t phase_mask = 0x3;

  for (int i = 0; i < NUM_PHASES; i++) {
    if ((shift_reg & phase_mask) != 0) {
      if (pin_state_arr[i] == false) {
        gpio->digitalWrite(pin_arr[i], HIGH);
        pin_state_arr[i] = true;
      }
    }
    else {
      if (pin_state_arr[i] == true) {
        gpio->digitalWrite(pin_arr[i], LOW);
        pin_state_arr[i] = false;
      }
    }

    phase_mask = phase_mask << 2;
  }
}
