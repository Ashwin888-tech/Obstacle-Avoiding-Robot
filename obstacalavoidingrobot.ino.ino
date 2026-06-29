#include <AFMotor.h>  // Adafruit Motor Shield library
#include <Servo.h>    // Standard Arduino Servo library

// Ultrasonic Sensor Pins
#define TRIG_PIN A5  // Trigger Pin connected to Pin A5
#define ECHO_PIN A4  // Echo Pin connected to Pin A4

// IR Sensor Pins
#define LEFT_IR_PIN 8   // Left IR sensor connected to digital pin 8
#define RIGHT_IR_PIN 7  // Right IR sensor connected to digital pin 7

// Motor objects (using L293D Motor Shield)
AF_DCMotor motor1(1);  // Motor 1 on M1
AF_DCMotor motor2(2);  // Motor 2 on M2
AF_DCMotor motor3(3);  // Motor 3 on M3
AF_DCMotor motor4(4);  // Motor 4 on M4

// Servo object
Servo servo;

// Speed of the motors
#define MOTOR_SPEED 160

// Servo positions
#define SERVO_CENTER 90
#define SERVO_RIGHT 45
#define SERVO_FAR_RIGHT 0
#define SERVO_LEFT 135
#define SERVO_FAR_LEFT 180

// Delay time for servo movement stabilization
#define SERVO_DELAY 300
#define TURN_DELAY 1000  // Delay to rotate the bot before moving forward
#define REVERSE_DELAY 2000  // Delay to reverse for ~30 cm

void setup() {
  Serial.begin(9600);  // Start Serial Monitor

  // Configure ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configure IR sensor pins
  pinMode(LEFT_IR_PIN, INPUT);
  pinMode(RIGHT_IR_PIN, INPUT);

  // Attach servo to SERVO_2 pin (Motor Shield pin 9)
  servo.attach(9);
  servo.write(SERVO_CENTER);

  // Set motor speed for all motors
  motor1.setSpeed(MOTOR_SPEED);
  motor2.setSpeed(MOTOR_SPEED);
  motor3.setSpeed(MOTOR_SPEED);
  motor4.setSpeed(MOTOR_SPEED);

}

void loop() {
  // Check for black line detection
  if (digitalRead(LEFT_IR_PIN) == LOW) {
    Serial.println("Left IR sensor detected black line. Adjusting...");
    avoidLine("LEFT");
  } else if (digitalRead(RIGHT_IR_PIN) == LOW) {
    Serial.println("Right IR sensor detected black line. Adjusting...");
    avoidLine("RIGHT");
  } else {
    int distance = getDistance();  // Measure distance from ultrasonic sensor

    if (distance > 15) {  // If no object within 15 cm
      moveForward();
      Serial.print("No object detected. Moving forward. Distance: ");
      Serial.print(distance);
      Serial.println(" cm");
    } else {  // Object detected within 15 cm
      stopMotors();
      Serial.print("Object detected within 15 cm. Stopping. Distance: ");
      Serial.print(distance);
      Serial.println(" cm");

      // Check surroundings using servo
      scanAndDecide();
    }
  }

  delay(100);  // Small delay for stability
}

// Function to scan surroundings with servo and decide the next action
void scanAndDecide() {
  int distanceFarRight, distanceRight, distanceLeft, distanceFarLeft;

  // Scan multiple angles for better coverage
  distanceFarRight = scanAtAngle(SERVO_FAR_RIGHT);
  distanceRight = scanAtAngle(SERVO_RIGHT);
  distanceLeft = scanAtAngle(SERVO_LEFT);
  distanceFarLeft = scanAtAngle(SERVO_FAR_LEFT);

  // Return servo to center after scanning
  servo.write(SERVO_CENTER);
  delay(SERVO_DELAY);

  // Log distances
  Serial.print("Distances - Far Right: ");
  Serial.print(distanceFarRight);
  Serial.print(", Right: ");
  Serial.print(distanceRight);
  Serial.print(", Left: ");
  Serial.print(distanceLeft);
  Serial.print(", Far Left: ");
  Serial.print(distanceFarLeft);
  Serial.println(" cm");

  // Decide movement based on sensor data
  if (distanceFarRight > 15 && distanceRight > 15 && distanceLeft <= 15) {
    Serial.println("Path is clear to the right. Turning right.");
    turnRight();
  } else if (distanceFarLeft > 15 && distanceLeft > 15 && distanceRight <= 15) {
    Serial.println("Path is clear to the left. Turning left.");
    turnLeft();
  } else if (distanceFarRight > 15 || distanceFarLeft > 15) {
    Serial.println("Path is partially clear. Moving in the best direction.");
    distanceFarRight > distanceFarLeft ? turnRight() : turnLeft();
  } else {
    Serial.println("Obstacle on all sides. Reversing...");
    reverseBot();
  }
}

// Function to scan at a specific servo angle
int scanAtAngle(int angle) {
  servo.write(angle);
  delay(SERVO_DELAY);
  return getDistance();
}

// Function to handle black line detection
void avoidLine(String side) {
  stopMotors();
  if (side == "LEFT") {
    turnRight();
  } else if (side == "RIGHT") {
    turnLeft();
  }
}

// Function to reverse the bot for 30 cm
void reverseBot() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
  delay(REVERSE_DELAY);
  stopMotors();
}

// Function to get distance from Ultrasonic Sensor
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);  // Measure pulse duration
  int distance = duration * 0.034 / 2;      // Convert to distance in cm
  return distance;
}

// Motor control functions
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void stopMotors() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void turnRight() {
  motor1.run(FORWARD);
  motor3.run(FORWARD);
  motor2.run(BACKWARD);
  motor4.run(BACKWARD);
  delay(TURN_DELAY);
  stopMotors();
}

void turnLeft() {
  motor2.run(FORWARD);
  motor4.run(FORWARD);
  motor1.run(BACKWARD);
  motor3.run(BACKWARD);
  delay(TURN_DELAY);
  stopMotors();
}