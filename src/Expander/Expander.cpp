#include "Expander.h"

// Constructor
Expander::Expander(uint8_t address) {
  this->address = address;
  initialized = false;
  used_pins = 0;
  unipolar_count = 0;
}


// Initialize the SX1509 device
bool Expander::begin(TwoWire &wire_port) {
  initialized = (gpio.begin(address, wire_port) != 0);
  return initialized;
}


// Assign 4 expander pins to a new unipolar motor and initialize it
int Expander::add_unipolar(uint8_t pin_a, uint8_t pin_b, uint8_t pin_c, uint8_t pin_d) {
  const uint8_t pins[GpioUnipolar::NUM_PHASES] = {pin_a, pin_b, pin_c, pin_d};

  if (!initialized) {
    Serial.println("ERROR: Expander::begin() must succeed before adding motors");
    return -1;
  }

  if (unipolar_count >= MAX_UNIPOLAR) {
    Serial.printf("ERROR: Expander already has the maximum of %d unipolar motors", MAX_UNIPOLAR);
    Serial.println();
    return -1;
  }

  // Check pins are valid, not repeated, and not used by another motor
  uint16_t new_pins = 0;
  for (int i = 0; i < GpioUnipolar::NUM_PHASES; i++) {
    uint16_t pin_bit = (pins[i] < SX1509_NUM_PINS) ? ((uint16_t)1 << pins[i]) : 0;

    if (pin_bit == 0 || (new_pins & pin_bit) != 0 || (used_pins & pin_bit) != 0) {
      Serial.printf("ERROR: Expander pin %d is invalid or already in use", pins[i]);
      Serial.println();
      return -1;
    }

    new_pins |= pin_bit;
  }

  used_pins |= new_pins;
  unipolar_arr[unipolar_count].attach(&gpio, pins);

  return unipolar_count++;
}


// Access a motor by the index returned from add_unipolar()
GpioUnipolar &Expander::motor(int index) {
  if (index < 0 || index >= unipolar_count) {
    return unattached_motor;
  }

  return unipolar_arr[index];
}


// Step every motor that is due (non-blocking)
void Expander::update() {
  for (int i = 0; i < unipolar_count; i++) {
    unipolar_arr[i].update();
  }
}


// Number of motors added so far
uint8_t Expander::num_unipolar() {
  return unipolar_count;
}
