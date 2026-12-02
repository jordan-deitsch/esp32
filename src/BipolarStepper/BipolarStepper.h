#ifndef BIPOLAR_STEPPER_H
#define BIPOLAR_STEPPER_H

#include <Arduino.h>

typedef enum
{
  e_Stepper_FullStep = 0,
  e_Stepper_HalfStep,
  e_Stepper_QuarterStep,
  e_Stepper_EighthStep
} MicrostepMode_t;

// Stepping is non-blocking: step() and set_continuous() only request motion, and
// update() (called every loop()) takes at most one step each time the step
// interval has elapsed, timed with millis().
class BipolarStepper {
public:
  // Constructor
  BipolarStepper(
    int step_pin, 
    int dir_pin, 
    int enable_pin,
    int ms1_pin, 
    int ms2_pin);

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
  int step_pin;
  int dir_pin;
  int enable_pin;
  int ms1_pin;
  int ms2_pin;
  int direction;
  bool continuous;
  unsigned long steps_remaining;   // Queued steps from step()
  unsigned long step_interval_msec;
  unsigned long last_step_msec;    // millis() timestamp of the last step taken
  signed long number_of_steps;
  MicrostepMode_t microstep_mode;

  // Private functions
  void set_microstep_mode(MicrostepMode_t mode);
  void take_step();
};

#endif