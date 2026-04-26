#include <AFMotor_R4.h>
#include <Servo.h>

// Motor setup
AF_DCMotor motorLeft(4);
AF_DCMotor motorRight(3);

// Servo setup
Servo servo;
int servoPos = 90;

// Ultrasonic sensor pins
const int trigPin = A1;
const int echoPin = A0;

// Function to get distance (cm)
long getDistance() {

    digitalWrite(trigPin, LOW);
    delayMicroseconds(3);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);
    long distance = duration * 0.034 / 2;

    return distance;
}

// Movement functions
void moveForward() {
    motorLeft.setSpeed(170);   
    motorRight.setSpeed(160);  
    motorLeft.run(FORWARD);
    motorRight.run(FORWARD);
}

void moveBackward() {
    motorLeft.setSpeed(170);
    motorRight.setSpeed(160);
    motorLeft.run(BACKWARD);
    motorRight.run(BACKWARD);
    delay(50);   // longer reverse to clear obstacle
}

void turnLeft(int duration = 325) {
    motorLeft.setSpeed(170);
    motorRight.setSpeed(160);
    motorLeft.run(BACKWARD);
    motorRight.run(FORWARD);
    delay(duration);
}

void turnRight(int duration = 325) {
    motorLeft.setSpeed(170);
    motorRight.setSpeed(160);
    motorLeft.run(FORWARD);
    motorRight.run(BACKWARD);
    delay(duration);
}

void stopMotors() {
    motorLeft.run(RELEASE);
    motorRight.run(RELEASE);
}

void setup() {

    Serial.begin(9600);

    servo.attach(9);
    servo.write(servoPos);

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

void loop() {

    moveForward();
    delay(80);  // smoother forward movement

    long frontDistance = getDistance();

    if (frontDistance > 0 && frontDistance < 20) {   // detect obstacle earlier

        stopMotors();
        delay(200);

        moveBackward();
        stopMotors();
        delay(0);

        // Scan LEFT
        servo.write(180);
        delay(420);
        int leftDistance = getDistance();

        // Scan RIGHT
        servo.write(0);
        delay(420);
        int rightDistance = getDistance();

        // Return to center
        servo.write(90);
        delay(300);

        if (leftDistance > 20 && rightDistance > 20) {

            if (leftDistance > rightDistance) {
                turnLeft();
            } else {
                turnRight();
            }

        }
        else if (leftDistance > 20) {
            turnLeft();
        }
        else if (rightDistance > 20) {
            turnRight();
        }
        else {
            turnLeft(660);   // U-turn
        }
    }
}