// for varables go to commands
#include <Servo.h>   

Servo LeftServo;   
Servo RightServo;    

//pins below

const int echoPin = 7; 
const int trigPin = 6; 
const int MaximumRange = 20; 
const int MinimumRange = 0; 
long Duration, Distance; 

const int RightServoPin = 3; 
const int LeftServoPin = 5;  

const int EdgeBackPin = 3;  
const int EdgeRightPin = 4;  
const int EdgeLeftPin = 5;  

const int BuzzerPin = 2; 

const int EdgeSensitivity = 500;  

int BackEdgeState = 0;    
int RightEdgeState = 0;   
int LeftEdgeState = 0;    

bool EdgeSensed = false;

// dont edit setup

void setup()
{
  Serial.begin(9600);        
  pinMode(trigPin, OUTPUT);  
  pinMode(echoPin, INPUT);    

  RightServo.attach(RightServoPin);  
  RightServo.write(90);  

  LeftServo.attach(LeftServoPin);  
  LeftServo.write(90);   

  pinMode(BuzzerPin, OUTPUT);

  Wait();
}

//mian code
// u may edit this

void loop() {

  CheckSensors();
  if (EdgeSensed == true) {
    StayInRing();
  }
else MoveForwardSlow();

}


void Wait(){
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


//Behavior Functions
// AKA commands

void CheckSensors() { 

  BackEdgeState = analogRead(EdgeBackPin);
  RightEdgeState = analogRead(EdgeRightPin);
  LeftEdgeState = analogRead(EdgeLeftPin);


  if (BackEdgeState > EdgeSensitivity || RightEdgeState > EdgeSensitivity || LeftEdgeState > EdgeSensitivity) {
    EdgeSensed = true; //Edge positively sensed
  } else {
    EdgeSensed = false;
  }

}


void StayInRing() {  
  if (RightEdgeState > EdgeSensitivity && LeftEdgeState > EdgeSensitivity) {
    MoveBackward();
    delay (random(300, 700)); 
    RotateRight();
    delay (random(10, 550)); 
  } else if (RightEdgeState > EdgeSensitivity) {
    MoveBackwardRight();
    delay (random(300, 700)); 
    RotateLeft();
    delay (random(10, 550)); 
  } else if (LeftEdgeState > EdgeSensitivity) {
    MoveBackwardLeft();
    delay (random(300, 700)); 
    RotateRight();
    delay (random(10, 550)); 
  }
  if (BackEdgeState > EdgeSensitivity ) {
    MoveForwardFast();
    delay (1000); 
  }
}



void Search() { 
  MoveForwardSlow();
  delay (50); 
}




//Movement Functions
// movement commands

//varables for commands

int n = 90


void PivotLeft() {
  LeftServo.write(n + 15);
  RightServo.write(n - 70);
}

void PivotRight() {
  LeftServo.write(n + 70);
  RightServo.write(n - 15);
}

void RotateRight() {
  LeftServo.write(n + 25);
  RightServo.write(n + 25);
}

void RotateLeft() {
  LeftServo.write(n - 25);
  RightServo.write(n - 25);
}

void SitStill() {
  LeftServo.write(n);
  RightServo.write(n);
}

void MoveBackward() {
  LeftServo.write(n - 25);
  RightServo.write(n + 25);
}

void MoveBackwardLeft() {
  LeftServo.write(n - 20);
  RightServo.write(n + 45);
}

void MoveBackwardRight() {
  LeftServo.write(n - 45);
  RightServo.write(90 + 20);
}

void MoveForwardSlow() {
  LeftServo.write(90 + 18);
  RightServo.write(90 - 10);
}

void MoveForwardFast() {
  LeftServo.write(180);  
  RightServo.write(0); 
}

void MoveRandom() {
  LeftServo.write(random(0, 180));
  RightServo.write(random(0, 180));
}
