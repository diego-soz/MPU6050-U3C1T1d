#include "servo.h"
#include "hardware/pwm.h"

#define SERVO_MIN_PULSE 500
#define SERVO_MAX_PULSE 2500

static uint servo_gpio_pin;
static uint slice_num;
static pwm_config pwm_conf;

void servo_init(uint gpio_pin) {
    servo_gpio_pin = gpio_pin;
    gpio_set_function(servo_gpio_pin, GPIO_FUNC_PWM);
    slice_num = pwm_gpio_to_slice_num(servo_gpio_pin);
    
    pwm_conf = pwm_get_default_config();

    pwm_config_set_clkdiv(&pwm_conf, 125.0f);
    pwm_config_set_wrap(&pwm_conf, 20000);

    pwm_init(slice_num, &pwm_conf, true);
    pwm_set_enabled(slice_num, true);
}

void servo_set_value(int servo_value) {
    if (servo_value < 0) servo_value = 0;
    if (servo_value > 180) servo_value = 180;
    
    uint32_t pulse_width_us = (servo_value * (SERVO_MAX_PULSE - SERVO_MIN_PULSE) / 180) + SERVO_MIN_PULSE;

    pwm_set_gpio_level(servo_gpio_pin, pulse_width_us);
}

void servo_disable() {
    pwm_set_enabled(slice_num, false);
}