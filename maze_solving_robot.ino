#include <Servo.h>
Servo servoMotor;

// Ultrasonic
#define trigPin 2
#define echoPin 3

// Motor Driver
#define ENA 5
#define IN1 8
#define IN2 9
#define ENB 6
#define IN3 10
#define IN4 11

int distance = 0;
int leftDistance = 0;
int rightDistance = 0;

#define RIGHT_SPEED 145
#define LEFT_SPEED  180

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  servoMotor.attach(4);
  servoMotor.write(90);
  delay(1000);

  Serial.begin(9600);
}

void loop() {
  distance = getDistance();
  Serial.print("Forward: ");
  Serial.println(distance);

  if (distance > 25) {
    moveForward();
  } else {
    stopMotors();
    delay(300);
    moveBackward();
    delay(500);
    stopMotors();
    delay(300);

    // قياس اليمين ← معكوس
    servoMotor.write(0);
    delay(800);
    rightDistance = getDistance();
    Serial.print("Right: ");
    Serial.println(rightDistance);

    // قياس الشمال ← معكوس
    servoMotor.write(180);
    delay(800);
    leftDistance = getDistance();
    Serial.print("Left: ");
    Serial.println(leftDistance);

    // وسط
    servoMotor.write(90);
    delay(500);

    if (rightDistance < 20 && leftDistance < 20) {
      moveBackward();
      delay(600);
      turnLeft();
      delay(550);
    } else if (rightDistance >= leftDistance) {
      turnRight();
      delay(275);
    } else {
      turnLeft();
      delay(275);
    }

    stopMotors();
    delay(200);
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 100;
  return duration * 0.034 / 2;
}

void moveForward() {
  analogWrite(ENA, LEFT_SPEED);
  analogWrite(ENB, RIGHT_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, LEFT_SPEED);
  analogWrite(ENB, RIGHT_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnRight() {
  analogWrite(ENA, LEFT_SPEED);
  analogWrite(ENB, RIGHT_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  analogWrite(ENA, LEFT_SPEED);
  analogWrite(ENB, RIGHT_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}