#ifndef UNIPOLAR_STEPPER_H
#define UNIPOLAR_STEPPER_H

#include <Arduino.h>

// Stepping is non-blocking: step() and set_continuous() only request motion, and
// update() (called every loop()) takes at most one step each time the step
// interval has elapsed, timed with millis().
class UnipolarStepper {
public:
  // Constructor
  UnipolarStepper(
    int coil_a_pin, 
    int coil_b_pin, 
    int coil_c_pin,
    int coil_d_pin);

  // Public instance variables

  // Public functions
  void update();                    // Non-blocking: call often; takes a step when one is due
  void step(unsigned long steps);   // Non-blocking: queue steps in the current direction
  void stop();                      // Stop continuous mode and clear queued steps
  void set_direction(int dir);
  void set_continuous(bool cont);   // false also stops the motor (see stop())
  bool get_continuous();
  void set_step_interval(unsigned long msec);  // Time between steps (min 1 msec)
  unsigned long get_steps_remaining();
  bool is_moving();
  
private:
  int coil_a_pin;
  int coil_b_pin;
  int coil_c_pin;
  int coil_d_pin;
  int direction;
  bool continuous;
  unsigned long steps_remaining;   // Queued steps from step()
  unsigned long step_interval_msec;
  unsigned long last_step_msec;    // millis() timestamp of the last step taken
  uint8_t position;  // DD_CC_BB_AA
  signed long number_of_steps;

  void drive_output();
  void take_step();
};

#endif