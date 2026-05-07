//
// Created by janva on 7-5-2026.
//

#include "motor.h"


void motor::setupMotor() {
    motorStepper.setSpeed(10);
}

void motor::moveForward(double speed) {
    motorStepper.step(speed * stepsPerRevolution);
}

void motor::moveBackward(double speed) {
    motorStepper.step(-stepsPerRevolution*speed);
}

void motor::stop() {
    motorStepper.step(0);
}