#ifndef PINS_H
#define PINS_H

#include <Arduino.h>

// Buttons
constexpr uint8_t PIN_BUTTON_MIDDLE = 2;
constexpr uint8_t PIN_BUTTON_LEFT   = 4;
constexpr uint8_t PIN_BUTTON_RIGHT  = 7;

// Motor
constexpr uint8_t PIN_MOTOR_IN1 = 0;
constexpr uint8_t PIN_MOTOR_IN2 = 0;
constexpr uint8_t PIN_MOTOR_IN3 = 0;
constexpr uint8_t PIN_MOTOR_IN4 = 0;

// Built-in LED
constexpr uint8_t PIN_STATUS_LED = LED_BUILTIN;

#endif