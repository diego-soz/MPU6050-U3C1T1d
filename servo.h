#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h"

void servo_init(uint gpio_pin);

void servo_set_value(int servo_value);

void servo_disable();

#endif // SERVO_H