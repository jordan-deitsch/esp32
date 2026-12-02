#ifndef EXPANDER_H
#define EXPANDER_H

#include <Arduino.h>
#include <Wire.h>
#include <SparkFunSX1509.h>
#include "GpioUnipolar.h"

// One SX1509 GPIO expander on the I2C bus, driving up to MAX_UNIPOLAR unipolar
// stepper motors (4 expander pins each). For more motors, create another
// Expander with a different I2C address.
//
// Usage (in Arduino setup(), after Wire.begin()):
//   sx1509.begin();
//   int m = sx1509.add_unipolar(0, 1, 2, 3);   // returns motor index, or -1
//   sx1509.motor(m).set_direction(1);
// and in Arduino loop(), call sx1509.update() so the motors keep stepping.
class Expander {
public:
  // Public constants
  static constexpr uint8_t MAX_UNIPOLAR = 4;

  // Constructor (does not touch I2C; call begin() after Wire.begin())
  Expander(uint8_t address);

  // General driver functions
  bool begin(TwoWire &wire_port = Wire);  // Returns false if the device is not found

  // Motor management functions
  int add_unipolar(uint8_t pin_a, uint8_t pin_b, uint8_t pin_c, uint8_t pin_d);  // Returns motor index, or -1 on error
  GpioUnipolar &motor(int index);       // Out-of-range index returns an unattached motor that does nothing
  uint8_t num_unipolar();
  void update();  // Non-blocking: call every loop() to step all motors that are due

private:
  // Private constants
  static constexpr uint8_t SX1509_NUM_PINS = 16;
  static constexpr uint8_t SX1509_MAX_PWM = 0;    // Inverted, so PWM = 0 results in 100% duty cycle
  static constexpr uint8_t SX1509_MIN_PWM = 255;  // Inverted, so PWM = 255 results in 0% duty cycle

  // Private variables
  SX1509 gpio;    // SparkFun SX1509 driver
  uint8_t address;
  bool initialized;
  uint16_t used_pins;   // Bit n set = expander pin n is assigned to a motor
  uint8_t unipolar_count;
  GpioUnipolar unipolar_arr[MAX_UNIPOLAR];
  GpioUnipolar unattached_motor;  // Returned for invalid motor() indices
};

#endif
