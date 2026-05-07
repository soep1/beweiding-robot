//
// Created by janva on 7-5-2026.
//

#ifndef UNTITLED_MOTOR_H
#define UNTITLED_MOTOR_H
#include <Arduino.h>
#include <Stepper.h>
#include "pins.h"


class motor {
private:
    const int stepsPerRevolution = 2048;

    Stepper motorStepper;

public:
    motor()
        : motorStepper(stepsPerRevolution, PIN_MOTOR_IN1, PIN_MOTOR_IN2, PIN_MOTOR_IN3, PIN_MOTOR_IN4) {
    }

    void setupMotor();

    void moveForward(double speed = 1);
    void moveBackward(double speed = 1);
    void stop();
};


#endif //UNTITLED_MOTOR_H
