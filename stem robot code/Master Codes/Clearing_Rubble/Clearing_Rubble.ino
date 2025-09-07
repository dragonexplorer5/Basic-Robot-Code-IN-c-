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

void Pursue() { 
  MoveForwardFast();
  delay (100); 
}


void Search() { 
  MoveForwardSlow();
  delay (50); 
}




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

void MoveBackward() {
  LeftServo.write(90 - 25);
  RightServo.write(90 + 25);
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
