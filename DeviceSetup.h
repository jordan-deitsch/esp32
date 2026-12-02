#ifndef DEVICE_SETUP_H
#define DEVICE_SETUP_H

#include "src/BipolarStepper/BipolarStepper.h"
#include "src/UnipolarStepper/UnipolarStepper.h"
#include "src/Expander/Expander.h"
#include <ESP32Servo.h>

// ===========================
// Define ESP32 I2C pins and frequency
// ===========================
inline constexpr uint32_t I2C_SCL_PIN = 23;
inline constexpr uint32_t I2C_SDA_PIN = 22;
inline constexpr uint32_t I2C_FREQUENCY = 400000;

// ===========================
// Define Bipolar Stepper Motor Driver pins
// ===========================
#define STEP_PIN    (14) 
#define DIR_PIN     (27)
#define MS1_PIN     (26) 
#define MS2_PIN     (25)
#define ENABLE_PIN  (33) 

// ===========================
// Define Unipolar Stepper Motor Driver pins
// ===========================
#define COIL_A_PIN (4)
#define COIL_B_PIN (16)   // RX2
#define COIL_C_PIN (17)   // TX2
#define COIL_D_PIN (18)

// ===========================
// Define Servo pins and timing values
// ===========================
#define SERVO_PIN (32)
#define SERVO_MIN_US (720)    // Measured 0 deg position (stall below ~667 usec)
#define SERVO_MAX_US (2190)   // Measured 180 deg position (stall above ~2389 usec)

// ===========================
// Declare motor instances
// ===========================
extern BipolarStepper bipolar_stepper;
extern UnipolarStepper unipolar_stepper;
extern Servo myservo;
extern int servo_angle;      // servo position in degrees

// ===========================
// Define SX1509 I2C address and pin usage
// Each unipolar motor uses 4 expander pins (up to 4 motors on pins 0-15)
// ===========================
inline constexpr uint8_t SX1509_ADDRESS = 0x3E; // SX1509 I2C address: set by ADDR1 and ADDR0 pins
inline constexpr uint8_t SX1509_M1_A_PIN = 0;   // Unipolar motor 1
inline constexpr uint8_t SX1509_M1_B_PIN = 1;
inline constexpr uint8_t SX1509_M1_C_PIN = 2;
inline constexpr uint8_t SX1509_M1_D_PIN = 3;

// ===========================
// Declare SX1509 GPIO expander instance
// ===========================
extern Expander sx1509;
extern int sx1509_motor_1;   // Motor index from sx1509.add_unipolar() (-1 = not added)

#endif