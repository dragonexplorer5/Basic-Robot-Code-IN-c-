// varyables (make it ezer to change multipul values at once)

//servo's
//calabatoin n = normal r = range or more range in turn angle.
//both are used in random just n is used ever where as well

int n = 90;
int r = 130;

// speeds s = slow f = fast
// these are comman

int s = 25;
int f = 45;
// delay times in milla seconds

int A = 250;
int B = 500;
int C = 750;
int D = 1000;

// D is used in the WAIT command AND in FASTFORWARD command.
// so far C B AND A are NOT used in code







// code start
#include <Servo.h>   

Servo LeftServo;   
Servo RightServo;  

// dont change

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

// start up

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

// code (important)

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

//commands

void Wait(){
  Buzz();
  delay (D);
  Buzz();
  delay (D);
  Buzz();
  delay (D);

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
    delay (D); 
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
  LeftServo.write(n + 15);
  RightServo.write(n - 70);
}

void PivotRight() {
  LeftServo.write(n + 70);
  RightServo.write(n - 15);
}

void RotateRight() {
  LeftServo.write(n + s);
  RightServo.write(n + s);
}

void RotateLeft() {
  LeftServo.write(n - s);
  RightServo.write(n - s);
}


void SitStill() {
  LeftServo.write(n);
  RightServo.write(n);
}

void MoveBackward() {
  LeftServo.write(n - s);
  RightServo.write(n + s);
}

void MoveBackwardLeft() {
  LeftServo.write(n - 20);
  RightServo.write(n + 45);
}

void MoveBackwardRight() {
  LeftServo.write(n - 45);
  RightServo.write(n + 20);
}

void MoveForwardSlow() {
  LeftServo.write(n + 18);
  RightServo.write(n - 10);
}

void MoveForwardFast() {
  LeftServo.write(180);  
  RightServo.write(0); 
}

void MoveRandom() {
  LeftServo.write(random(n, r));
  RightServo.write(random(n, r));
}
