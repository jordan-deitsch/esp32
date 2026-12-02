#include "BipolarStepper.h"

#define DEFAULT_STEP_INTERVAL_MSEC (10)  // Matches the previous blocking loop timing
#define STEP_PULSE_USEC (5)              // STEP high time; driver needs ~1-2 usec minimum

// Constructor
BipolarStepper::BipolarStepper(
      int step_pin, 
      int dir_pin, 
      int enable_pin,
      int ms1_pin, 
      int ms2_pin) {
  this->step_pin = step_pin;
  this->dir_pin = dir_pin;
  this->enable_pin = enable_pin;
  this->ms1_pin = ms1_pin;
  this->ms2_pin = ms2_pin;

  // Initialize step counter
  number_of_steps = 0;
  continuous = false;
  steps_remaining = 0;
  step_interval_msec = DEFAULT_STEP_INTERVAL_MSEC;
  last_step_msec = 0;

  // Set pin mode for all control pins
  pinMode(step_pin, OUTPUT);
  pinMode(dir_pin, OUTPUT);
  pinMode(enable_pin, OUTPUT);
  pinMode(ms1_pin, OUTPUT);
  pinMode(ms2_pin, OUTPUT);

  set_direction(1); // Set default direction
  set_microstep_mode(e_Stepper_FullStep); // Set default mode
  digitalWrite(enable_pin, LOW);  // Active low enable
}


// Take one step if motion is requested and the step interval has elapsed (non-blocking)
void BipolarStepper::update() {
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
void BipolarStepper::step(unsigned long steps) {
  steps_remaining += steps;
}


// Stop continuous mode and clear any queued steps
void BipolarStepper::stop() {
  continuous = false;
  steps_remaining = 0;
}


// Generate a single step pulse
void BipolarStepper::take_step() {
  digitalWrite(step_pin, HIGH);
  delayMicroseconds(STEP_PULSE_USEC);
  digitalWrite(step_pin, LOW);

  // Increment step counter for absolute position measurement
  number_of_steps = number_of_steps + direction;
}


// Set motor direction
void BipolarStepper::set_direction(int dir) {
  if (dir == 1 || dir == -1) direction = dir;
  else {
    Serial.println("ERROR: Stepper motor invalid direction");
    return;
  }

  digitalWrite(dir_pin, (direction == 1) ? HIGH : LOW);
}


// Update continuous private variable (false stops the motor immediately)
void BipolarStepper::set_continuous(bool cont) {
  if (cont) {
    continuous = true;
  }
  else {
    stop();
  }
}


// Get continuous private variable
bool BipolarStepper::get_continuous() {
  return continuous;
}


// Set the time between steps in msec (min 1 msec)
void BipolarStepper::set_step_interval(unsigned long msec) {
  step_interval_msec = (msec < 1) ? 1 : msec;
}


// Number of queued steps left from step()
unsigned long BipolarStepper::get_steps_remaining() {
  return steps_remaining;
}


// True while the motor is running continuously or has queued steps
bool BipolarStepper::is_moving() {
  return continuous || steps_remaining > 0;
}


// Set microstep mode
void BipolarStepper::set_microstep_mode(MicrostepMode_t mode) {
    microstep_mode = mode;

  switch(mode) {
    case e_Stepper_FullStep:
      digitalWrite(ms1_pin, LOW);
      digitalWrite(ms2_pin, LOW);
      break;
    
    case e_Stepper_HalfStep:
      digitalWrite(ms1_pin, HIGH);
      digitalWrite(ms2_pin, LOW);
      break;
    
    case e_Stepper_QuarterStep:
      digitalWrite(ms1_pin, LOW);
      digitalWrite(ms2_pin, HIGH);
      break;
    
    case e_Stepper_EighthStep:
      digitalWrite(ms1_pin, HIGH);
      digitalWrite(ms2_pin, HIGH);
      break;
    
    // Deafult ot Full Step mode
    default:
      digitalWrite(ms1_pin, LOW);
      digitalWrite(ms2_pin, LOW);
      microstep_mode = e_Stepper_FullStep;
      break;
  }
}