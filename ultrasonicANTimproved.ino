#include <Servo.h>

Servo myServo;

const int servoPin = 9;

const int trigPinL = 4;
const int echoPinL = 5;

const int trigPinR = 6;
const int echoPinR = 7;

const int ledPin = 13;

const float detectDist = 20.0; //cm
const float tol = 0.5;
const int servoStep = 2; //degrees per movement
const int minAngle = 0;
const int maxAngle = 180;

int prev_angle = 90;

int angle = 90;
int scanDirection = 1;

float duration, distance;

float readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  //timeout = 25000 us so 4.3m max range
  // long duration = pulseIn(echoPin, HIGH, 25000);
  duration = pulseIn(echoPin, HIGH);
  if (duration ==0){
    return 698965968;
  }
  distance = duration * 0.0343 / 2.0;
  if (distance < 2 || distance > 400) {
    return 6767;
  }
  return distance;
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPinL, OUTPUT);
  pinMode(echoPinL, INPUT);

  pinMode(trigPinR, OUTPUT);
  pinMode(echoPinR, INPUT);

  pinMode(ledPin, OUTPUT);

  myServo.attach(servoPin);
  myServo.write(angle);
}

void loop() {
  float distanceL = readDistanceCM(trigPinL, echoPinL);
  delay(3);

  float distanceR = readDistanceCM(trigPinR, echoPinR);

  Serial.print("left:");
  Serial.print(distanceL);
  Serial.print("cm | right:");
  Serial.print(distanceR);
  Serial.println("cm");


  bool objectDetected = distanceL < detectDist || distanceR < detectDist;

  if (objectDetected) {
    digitalWrite(ledPin, HIGH);

    float difference = distanceL - distanceR;

    if (difference > tol) {
      angle += servoStep;
    } 
    else if (difference < -tol) {
      angle -= servoStep;
    }

  } else {
    digitalWrite(ledPin, LOW);

    angle += scanDirection * servoStep;

    if (angle >= maxAngle) {
      angle = maxAngle;
      scanDirection = -1;
    } 
    else if (angle <= minAngle) {
      angle = minAngle;
      scanDirection = 1;
    }
  }

  bool both_detected = distanceL < detectDist && distanceR < detectDist;

  if (both_detected) {
    angle  = prev_angle;
  }

  angle = constrain(angle, minAngle, maxAngle);
  myServo.write(angle);

  delay(2);

  prev_angle = angle;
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
