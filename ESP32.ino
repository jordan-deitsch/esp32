#include "DeviceSetup.h"
#include "Wire.h"
#include "Website.h"
#include "src/SX1509/SX1509.h"
#include "src/BipolarStepper/BipolarStepper.h"
#include "src/UnipolarStepper/UnipolarStepper.h"
#include <ESP32Servo.h>
#include <SparkFunSX1509.h>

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
  if (gpio.begin(SX1509_ADDRESS) == true)
  {
    Serial.println("SX1509 device found. I2C connections are good.");
    SX1509_setup();
  }
  else
  {
    Serial.println("SX1509 device not found. Check wiring.");
    while (1); // stall out forever
  }

  // Setup webserver
  Website_setup();

  Serial.println("Board configured");
}

void loop() {
  Website_loop();

  if(bipolar_stepper.get_continuous()) bipolar_stepper.step(1);
  if(unipolar_stepper.get_continuous()) unipolar_stepper.step(1);
  
  delay(10);
}


