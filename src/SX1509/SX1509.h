#ifndef SX1509_H
#define SX1509_H

#include <Arduino.h>
#include <Wire.h>
#include <SparkFunSX1509.h>

// The SparkFun library already defines a global class named SX1509, so this
// class lives in the Expander namespace to avoid a name collision.
// Refer to it as Expander::SX1509; the SparkFun driver is ::SX1509.
namespace Expander {

class SX1509 {
public:
  // Public constants
  static constexpr uint16_t STEPPER_STEPS_PER_REV = 4096;  // Half-steps per full revolution
  static constexpr uint16_t STEPPER_BUTTON_STEPS = 500;    // Tune this as needed

  // Constructor (does not touch I2C; call setup() after Wire.begin())
  SX1509(
    uint8_t address,
    uint8_t pin_a,
    uint8_t pin_b,
    uint8_t pin_c,
    uint8_t pin_d);

  // General driver functions
  bool setup(TwoWire &wire_port = Wire);  // Returns false if the device is not found

  // Stepper motor control functions
  void stepper_move(int num_steps);
  void set_stepper_speed(int speed_rpm);

private:
  // Private constants
  static constexpr uint8_t SX1509_MAX_PWM = 0;    // Inverted, so PWM = 0 results in 100% duty cycle
  static constexpr uint8_t SX1509_MIN_PWM = 255;  // Inverted, so PWM = 255 results in 0% duty cycle
  static constexpr uint16_t STEPPER_MIN_DELAY_PER_STEP_MSEC = 1;
  static constexpr uint16_t STEPPER_MAX_DELAY_PER_STEP_MSEC = 100;
  static constexpr uint8_t STEPPER_NUM_PHASES = 4;

  // Private variables
  ::SX1509 gpio;  // SparkFun SX1509 driver
  uint8_t address;
  uint8_t stepper_pin_arr[STEPPER_NUM_PHASES];
  uint8_t stepper_shift_reg;
  uint16_t step_time_msec;
  bool gpio_pin_state_arr[STEPPER_NUM_PHASES];

  // Private functions
  void stepper_shift(int dir);
  void stepper_set_phases();
};

} // namespace Expander

#endif
