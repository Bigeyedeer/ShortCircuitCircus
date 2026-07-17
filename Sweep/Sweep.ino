#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 2;

void setup() {
  myServo.setPeriodHertz(50);        // standard 50 Hz servo
  myServo.attach(servoPin, 500, 2400); // pin, min µs, max µs
}

void loop() {
  for (int pos = 0; pos <= 180; pos++) {
    myServo.write(pos);
    delay(15);
  }
  for (int pos = 180; pos >= 0; pos--) {
    myServo.write(pos);
    delay(15);
  }
}