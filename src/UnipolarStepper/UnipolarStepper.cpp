#include "UnipolarStepper.h"

#define UNIPOLAR_COIL_A_MASK (0x03)
#define UNIPOLAR_COIL_B_MASK (0x0C)
#define UNIPOLAR_COIL_C_MASK (0x30)
#define UNIPOLAR_COIL_D_MASK (0xC0)

#define DEFAULT_STEP_INTERVAL_MSEC (10)  // Matches the previous blocking loop timing

// Constructor
UnipolarStepper::UnipolarStepper(
      int coil_a_pin,
      int coil_b_pin,
      int coil_c_pin,
      int coil_d_pin) {
  this->coil_a_pin = coil_a_pin;
  this->coil_b_pin = coil_b_pin;
  this->coil_c_pin = coil_c_pin;
  this->coil_d_pin = coil_d_pin;

  position = UNIPOLAR_COIL_A_MASK;  // Initialize position
  number_of_steps = 0;  // Initialize step counter
  continuous = false; // Initialize to not run in continuous mode
  steps_remaining = 0;
  step_interval_msec = DEFAULT_STEP_INTERVAL_MSEC;
  last_step_msec = 0;

  // Set pin mode for all control pins
  pinMode(coil_a_pin, OUTPUT);
  pinMode(coil_b_pin, OUTPUT);
  pinMode(coil_c_pin, OUTPUT);
  pinMode(coil_d_pin, OUTPUT);

  set_direction(1); // Set default direction
  drive_output(); // Initialize output coils
}


// Take one step if motion is requested and the step interval has elapsed (non-blocking)
void UnipolarStepper::update() {
  if (!is_moving()) {
    return;
  }

  unsigned long now = millis();
  if (now - last_step_msec < step_interval_msec) {  // Unsigned subtraction handles millis() rollover
    return;
  }

  last_step_msec = now;
  take_step();

  if (!continuous && steps_remaining > 0) {
    steps_remaining--;
  }
}


// Queue a number of steps in the current direction (non-blocking)
void UnipolarStepper::step(unsigned long steps) {
  steps_remaining += steps;
}


// Stop continuous mode and clear any queued steps
void UnipolarStepper::stop() {
  continuous = false;
  steps_remaining = 0;
}


// Advance the coil pattern one half-step in the current direction
void UnipolarStepper::take_step() {
  if (direction == 1) {
    position = (position << 1) | (position >> 7);
  }
  else if (direction == -1) {
    position = (position >> 1) | (position << 7);
  }

  number_of_steps = number_of_steps + direction;

  drive_output();
}


// Set motor direction
void UnipolarStepper::set_direction(int dir) {
  if (dir == 1 || dir == -1) direction = dir;
  else Serial.println("ERROR: Stepper motor invalid direction");
}


// Update continuous private variable (false stops the motor immediately)
void UnipolarStepper::set_continuous(bool cont) {
  if (cont) {
    continuous = true;
  }
  else {
    stop();
  }
}


// Get continuous private variable
bool UnipolarStepper::get_continuous() {
  return continuous;
}


// Set the time between steps in msec (min 1 msec)
void UnipolarStepper::set_step_interval(unsigned long msec) {
  step_interval_msec = (msec < 1) ? 1 : msec;
}


// Number of queued steps left from step()
unsigned long UnipolarStepper::get_steps_remaining() {
  return steps_remaining;
}


// True while the motor is running continuously or has queued steps
bool UnipolarStepper::is_moving() {
  return continuous || steps_remaining > 0;
}


// Translate position byte into pin outputs
void UnipolarStepper::drive_output() {
  ((position & UNIPOLAR_COIL_A_MASK) != 0) ? digitalWrite(coil_a_pin, HIGH) : digitalWrite(coil_a_pin, LOW);
  ((position & UNIPOLAR_COIL_B_MASK) != 0) ? digitalWrite(coil_b_pin, HIGH) : digitalWrite(coil_b_pin, LOW);
  ((position & UNIPOLAR_COIL_C_MASK) != 0) ? digitalWrite(coil_c_pin, HIGH) : digitalWrite(coil_c_pin, LOW);
  ((position & UNIPOLAR_COIL_D_MASK) != 0) ? digitalWrite(coil_d_pin, HIGH) : digitalWrite(coil_d_pin, LOW);
}