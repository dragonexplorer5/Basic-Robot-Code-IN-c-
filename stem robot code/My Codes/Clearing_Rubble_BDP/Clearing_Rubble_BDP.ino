#include <Servo.h>   

Servo LeftServo;   
Servo RightServo;  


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

const int EdgeSensitivity = 300;  

int BackEdgeState = 0;    
int RightEdgeState = 0;   
int LeftEdgeState = 0;    

bool EdgeSensed = false;
bool objectSensed = false;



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



void loop() {

  CheckSensors();
  if (EdgeSensed == true) {
    StayInRing();
  }
 else if (objectSensed == true) {
  Buzz();
  Pursue();
} else Search();
delay(200);
 MoveForwardSlow();
 delay(1000);
 
}

//commands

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
void objectSense() { 
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  Duration = pulseIn(echoPin, HIGH); 

  Distance = (Duration / 2) / 29.1; 

  if (Distance >= MaximumRange || Distance < MinimumRange) {
    Distance = MaximumRange;
  }
}

void CheckSensors() { 

  BackEdgeState = analogRead(EdgeBackPin);
  RightEdgeState = analogRead(EdgeRightPin);
  LeftEdgeState = analogRead(EdgeLeftPin);
  objectSense();

  if (BackEdgeState > EdgeSensitivity || RightEdgeState > EdgeSensitivity || LeftEdgeState > EdgeSensitivity) {
    EdgeSensed = true; 
  } else {
    EdgeSensed = false;
  }

  if (Distance < MaximumRange) {
    objectSensed = true; 
  } else {
    objectSensed = false;
  }


}


void StayInRing() {  
  if (RightEdgeState > EdgeSensitivity && LeftEdgeState > EdgeSensitivity) {
    MoveBackward();
    delay (random(310, 700)); 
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
    MoveForward();
    delay (1000); 
  }
}

void Pursue() { 
  MoveForward();
  delay (100);
}


void Search() { 
 TurnRight();
 delay(10);
}

int f = 30

//Movement Functions
void PivotLeft() {
  LeftServo.write(90 + 15);
  RightServo.write(90 - 70);
}

void PivotRight() {
  LeftServo.write(90 + 70);
  RightServo.write(90 - 15);
}

void RotateRight() {
  LeftServo.write(90 + 25);
  RightServo.write(90 + 25);
}

void RotateLeft() {
  LeftServo.write(90 - 25);
  RightServo.write(90 - 25);
}


void SitStill() {
  LeftServo.write(90);
  RightServo.write(90);
}
//speed keep nomarl s is speed recomend 
int s = 25;

void MoveBackward() {
  LeftServo.write(90 - s);
  RightServo.write(90 + s);
}

void MoveBackwardLeft() {
  LeftServo.write(90 - 20);
  RightServo.write(90 + 45);
}

void MoveBackwardRight() {
  LeftServo.write(90 - 45);
  RightServo.write(90 + 20);
}

void MoveForwardSlow() {
  LeftServo.write(90 + s);
  RightServo.write(90 - s);
}

void MoveForward() {
  LeftServo.write(90 + f);  
 RightServo.write(90 - f); 
}
 void TurnLeft() {
  LeftServo.write(90 + s);
  RightServo.write(90 + s);

 }

void TurnRight() {
  LeftServo.write(90 - s);
  RightServo.write(90 - s);
}
