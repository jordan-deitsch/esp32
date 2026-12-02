#include "DeviceSetup.h"
#include "Wire.h"
#include "Website.h"
#include "src/Expander/Expander.h"
#include "src/BipolarStepper/BipolarStepper.h"
#include "src/UnipolarStepper/UnipolarStepper.h"
#include <ESP32Servo.h>

void setup() {
  // Allow allocation of all timers
	ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
	myservo.setPeriodHertz(50);    // standard 50 hz servo
	myservo.attach(SERVO_PIN, SERVO_MIN_US, SERVO_MAX_US);
  myservo.write(servo_angle);

  // Setup serial port
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY);

  // Initialize GPIO expander
  if (sx1509.begin() == true)
  {
    Serial.println("SX1509 device found. I2C connections are good.");
  }
  else
  {
    Serial.println("SX1509 device not found. Check wiring.");
    while (1); // stall out forever
  }

  // Add unipolar motors to the GPIO expander
  sx1509_motor_1 = sx1509.add_unipolar(SX1509_M1_A_PIN, SX1509_M1_B_PIN, SX1509_M1_C_PIN, SX1509_M1_D_PIN);
  if (sx1509_motor_1 < 0) Serial.println("SX1509 motor 1 could not be added.");

  // Setup webserver
  Website_setup();

  Serial.println("Board configured");
}

void loop() {
  Website_loop();

  if(bipolar_stepper.get_continuous()) bipolar_stepper.step(1);
  if(unipolar_stepper.get_continuous()) unipolar_stepper.step(1);
  for (int i = 0; i < sx1509.num_unipolar(); i++) {
    if(sx1509.motor(i).get_continuous()) sx1509.motor(i).step(1);
  }
  
  delay(10);
}


