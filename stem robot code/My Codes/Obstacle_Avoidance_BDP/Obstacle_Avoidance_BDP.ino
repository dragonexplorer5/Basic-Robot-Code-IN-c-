
#include <Servo.h>

Servo LeftServo;
Servo RightServo;

const int echoPin = 7;
const int trigPin = 6;
const int MaximumRange = 30; //Value in centimeters
const int MinimumRange = 0;
long Duration, Distance;


const int RightServoPin = 3;
const int LeftServoPin = 5;

const int BuzzerPin = 2;

// dont edit

void setup()
{
  RightServo.attach(RightServoPin);
  RightServo.write(90);  // Range is 0 to 180. 90 is default for 0 speed.

  LeftServo.attach(LeftServoPin);
  LeftServo.write(90);  // Range is 0 to 180. 90 is default for 0 speed.

  pinMode(BuzzerPin, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Wait();

}

// code below

void loop() {

  CheckObstacles(); // this if it cant see a object
  if (Distance > 15)
  {
    Fastforward();
  }

  if (Distance < 14) // this if it can see a object
  {
    Buzz();
    delay(2000);
    Stop();
    delay(500);
    Backward();
    delay(1000);
    turnRight();
    delay(400);
  }

}
// slow and fast for nonturn commands
int s = 20;
int f = s * 20;

//commands below

void Wait() { //SUB Will pause for 3 seconds before running the program.
  Buzz();
  delay (1000);
  Buzz();
  delay (1000);
  Buzz();
  delay (1000);
}

void Buzz() {
  digitalWrite(BuzzerPin, HIGH);
  delay(80);
  digitalWrite(BuzzerPin, LOW);
}

///Movement Commands
void Forward() { //Makes SUB drive forward
  LeftServo.write(90 + s);
  RightServo.write(90 - s);
}
void Fastforward() {
  LeftServo.write(90 + f);
  RightServo.write(90 - f);
}

void Fastbackward() {
  LeftServo.write(90 - f);
  RightServo.write(90 + f);
}

void Backward() { //Makes SUB drive backward
  LeftServo.write(90 - s);
  RightServo.write(90 + s);
}

void turnLeft() { //Makes SUB turn left
  LeftServo.write(90 - 50);
  RightServo.write(90 - 50);
}

void turnRight() { //Makes SUB turn right
  LeftServo.write(90 + 50);
  RightServo.write(90 + 50);
}

void Stop() { //Makes SUB stop
  LeftServo.write(90);
  RightServo.write(90);
}


//Use Ultrasonic Range Finder to check for obstacles
void CheckObstacles() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  Duration = pulseIn(echoPin, HIGH);
  Distance = (Duration / 2) / 29.1; // Get Distance
  delay(10);
}
