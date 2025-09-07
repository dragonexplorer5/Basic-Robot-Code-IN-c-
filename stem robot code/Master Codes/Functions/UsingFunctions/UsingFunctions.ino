#include <Servo.h>

Servo LeftServo;
Servo RightServo;

const int RightServoPin = 3;
const int LeftServoPin = 5;
const int BuzzerPin = 2;

void setup() {
  RightServo.attach(RightServoPin);
  RightServo.write(90);

  LeftServo.attach(LeftServoPin);
  LeftServo.write(90);

  pinMode(BuzzerPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  Forward();
  delay(4000);
  turnLeft();
  delay(375);
  Forward();
  delay(400);
  turnLeft();
  delay(375);
  Stop();
  delay(2000);
}

void Stop() {
  LeftServo.write(90);
  RightServo.write(90);
}

void Forward() {
  LeftServo.write(90 + 50);
  RightServo.write(90 - 50);
}

void ForwardFast() {
  LeftServo.write(90 + 80);
  RightServo.write(90 - 80);
}
void Backward() {
  LeftServo.write(90 - 50);
  RightServo.write(90 + 50);
}

void turnRight() {
  LeftServo.write(90 + 50);
  RightServo.write(90 + 50);
}

void turnLeft() {
  LeftServo.write(90 - 50);
  RightServo.write(90 - 50);
}

void Buzz() {
  digitalWrite(BuzzerPin, HIGH);
  delay(80);
  digitalWrite(BuzzerPin, LOW);
}

void Wait() {
  Buzz();
  delay(1000);
  Buzz();
  delay(1000);
  Buzz();
  delay(1000);
}
