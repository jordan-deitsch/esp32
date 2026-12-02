#ifndef GPIO_UNIPOLAR_H
#define GPIO_UNIPOLAR_H

#include <Arduino.h>
#include <SparkFunSX1509.h>

// A 4-phase unipolar stepper motor driven from 4 pins of an SX1509 GPIO expander.
// Instances are owned by an Expander and attached with Expander::add_unipolar();
// do not create them directly. Until a motor is attached, its methods do nothing.
class GpioUnipolar {
public:
  // Public constants
  static constexpr uint16_t STEPS_PER_REV = 4096;  // Half-steps per full revolution
  static constexpr uint16_t BUTTON_STEPS = 500;    // Tune this as needed
  static constexpr uint8_t NUM_PHASES = 4;

  // Constructor (creates an unattached motor)
  GpioUnipolar();

  // Stepper motor control functions
  void step(unsigned long steps);   // Blocking: steps * step delay
  void set_speed(int speed_rpm);
  void set_direction(int dir);
  void set_continuous(bool cont);
  bool get_continuous();
  bool is_attached();

private:
  // Only Expander may attach a motor to its SX1509 driver
  friend class Expander;

  // Private constants
  static constexpr uint16_t MIN_DELAY_PER_STEP_MSEC = 1;
  static constexpr uint16_t MAX_DELAY_PER_STEP_MSEC = 100;
  static constexpr int DEFAULT_SPEED_RPM = 5;

  // Private variables
  SX1509 *gpio;     // SparkFun SX1509 driver owned by the Expander (nullptr = unattached)
  uint8_t shift_reg;
  uint16_t step_time_msec;
  int direction;
  bool continuous;
  uint8_t pin_arr[NUM_PHASES];
  bool pin_state_arr[NUM_PHASES];

  // Private functions
  void attach(SX1509 *gpio, const uint8_t pins[NUM_PHASES]);
  void shift();
  void set_phases();
};

#endif
