#include <Servo.h>

Servo LeftServo;
Servo RightServo;

const int RightServoPin = 3;
const int LeftServoPin = 5;

void setup() {
  RightServo.attach(RightServoPin);
  RightServo.write(90);

  LeftServo.attach(LeftServoPin);
  LeftServo.write(90);
}

void loop() {
  // put your main code here, to run repeatedly:
  //forward
  LeftServo.write(90 + 50);
  RightServo.write(90 - 50);
  delay(2000);

  //backward
  LeftServo.write(90 - 50);
  RightServo.write(90 + 50);
  delay(2000);

  //turnRight
  LeftServo.write(90 + 50);
  RightServo.write(90 + 50);
  delay(2000);

  //turnLeft
  LeftServo.write(90 - 50);
  RightServo.write(90 - 50);
  delay(2000);
}

void forward {
  
}