#include <Servo.h>

Servo myServo;

const int servoPin = 3;
int servoAngle = 90;

int angle = 90;

const int trigPinL = 4;
const int echoPinL = 5;

float durationL, distanceL;

const int trigPinR = 6;
const int echoPinR = 7;

float durationR, distanceR;

int led = 13;
float threshold = .5;
bool detect = false;

float detectionDistance = 100.0;
bool somethingDetected = false;

float direct = 1;

void setup() {
  Serial.begin(9600);

  myServo.attach(servoPin);
  myServo.write(servoAngle);

  pinMode(trigPinL, OUTPUT);
  pinMode(echoPinL, INPUT);

  pinMode(trigPinR, OUTPUT);
  pinMode(echoPinR, INPUT);

  pinMode(led, OUTPUT);
}

void loop() {
   digitalWrite(trigPinL, LOW);
  digitalWrite(trigPinR, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPinL, HIGH);
  digitalWrite(trigPinR, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPinL, LOW);
  digitalWrite(trigPinR, LOW);

  durationL = pulseIn(echoPinL, HIGH);
  distanceL = (durationL*.0343)/2;
  durationR = pulseIn(echoPinR, HIGH);
  distanceR = (durationR*.0343)/2;
  Serial.print("Distance: ");
  Serial.println(distanceL, distanceR);
  if (distanceL < detectionDistance || distanceR < detectionDistance) {
    somethingDetected = true;
  } else {
    somethingDetected = false;
  }
  if (somethingDetected == true) {
    digitalWrite(led, HIGH);
    float difference = distanceL - distanceR;
    if (difference > 0.5) {
      angle = angle + 2;
    } else if (difference < -0.5) {
      angle = angle - 2;
    } else {
      angle = angle;
    }
    if (angle > 180) {
      angle = 180;
    }
    if (angle < 0) {
      angle = 0;
    }
    myServo.write(angle);

  } else {
    digitalWrite(led, LOW);

    angle = angle + direct * 2;
    if (angle >= 180) {
      angle = 180;
      direct = -1;
    }
    if (angle <= 0) {
      angle = 0;
      direct = 1;
    }
    myServo.write(angle);
  }
 
  delay(10);

}
//remember this
//  myStepper.step(stepsPerRevolution)
//   digitalWrite(trigPinL, LOW);
//   digitalWrite(trigPinR, LOW);
//   delayMicroseconds(2);
//   digitalWrite(trigPinL, HIGH);
//   digitalWrite(trigPinR, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(trigPinL, LOW);
//   digitalWrite(trigPinR, LOW);

//   durationL = pulseIn(echoPinL, HIGH);
//   distanceL = (durationL*.0343)/2;
//   durationR = pulseIn(echoPinR, HIGH);
//   distanceR = (durationR*.0343)/2;
//   Serial.print("Distance: ");
//   Serial.println(distanceL, distanceR);
//   delay(10);

//   double Result = distanceL-distanceR;

//   //if (abs)
//   myStepper.setSpeed(Result)
