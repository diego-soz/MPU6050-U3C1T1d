#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "ssd1306.h"
#include "mpu6050.h"
#include "main.h"
#include "servo.h"
#include <stdlib.h>

// Variável global para a instância do display
static ssd1306_t disp;

// Fator de sensibilidade para a escala do acelerômetro
#define ACCEL_SENSITIVITY 16384.0
// Valor da aceleração da gravidade em m/s^2
#define GRAVITY_MS2 9.80665

int acc_to_servo_value(int x, int in_min, int in_max, int out_min, int out_max) {
    long result = (long)(x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
    
    //Garante que o resultado final esteja dentro da faixa de saída esperada
    if (result < out_min) return out_min;
    if (result > out_max) return out_max;
    
    return (int)result;
}

void setup(){

    stdio_init_all();

    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_PIN);
    gpio_pull_up(I2C_SCL_PIN);

    // Inicializa a comunicação I2C do SSD1306
    i2c_init(I2C_PORT_OLED, 400 * 1000);
    gpio_set_function(I2C_SDA_PIN_OLED, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN_OLED, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_PIN_OLED);
    gpio_pull_up(I2C_SCL_PIN_OLED);

    // Inicializa o display SSD1306
    disp.external_vcc = false;
    ssd1306_init(&disp, 128, 64, OLED_ADDR, I2C_PORT_OLED);
    ssd1306_clear(&disp);

    servo_init(SERVO_PIN);
}

int main() {
    
    setup();

    mpu6050_reset();

    int16_t acceleration[3], gyro[3], temp;
    float acceleration_ms2[3];

    while (1) {
        mpu6050_read_raw(acceleration, gyro, &temp);

        // Converte os valores brutos para m/s^2
        for (int i = 0; i < 3; i++) {
            acceleration_ms2[i] = (acceleration[i] / ACCEL_SENSITIVITY) * GRAVITY_MS2;
        }

        printf("Acc. X = %.2f, Y = %.2f, Z = %.2f\n", acceleration_ms2[0], acceleration_ms2[1], acceleration_ms2[2]);
        
        
        if (acceleration_ms2[0]>4.0)
        {
            int servo_value = acc_to_servo_value(abs(acceleration_ms2[0]), MIN_Acc, MAX_Acc, 0, 180);
            servo_set_value(servo_value);
            printf("%d", servo_value);
        }
        else
        {
            servo_set_value(90);
        }
        

        snprintf(linha_buf[1], sizeof(linha_buf[1]), "X = %.2f m/s2", acceleration_ms2[0]);
        linha_buf[1][31] = '\0';
        snprintf(linha_buf[2], sizeof(linha_buf[2]), "Y = %.2f m/s2", acceleration_ms2[1]);
        linha_buf[2][31] = '\0';
        snprintf(linha_buf[3], sizeof(linha_buf[3]), "Z = %.2f m/s2", acceleration_ms2[2]);
        linha_buf[3][31] = '\0';

        if ((acceleration_ms2[2]<2.0))
        {
            snprintf(linha_buf[0], sizeof(linha_buf[0]), "ALERTA! (AccZ < 2)");
        }
        else
        {
            snprintf(linha_buf[0], sizeof(linha_buf[0]), " ");
        }
        linha_buf[0][31] = '\0';


        ssd1306_clear(&disp);
        ssd1306_draw_string(&disp, 15, LINHA_TITULO_Y, 1, linha_buf[0]);
        ssd1306_draw_string(&disp, 0, LINHA_1_Y, 1, linha_buf[1]);
        ssd1306_draw_string(&disp, 0, LINHA_2_Y, 1, linha_buf[2]);
        ssd1306_draw_string(&disp, 0, LINHA_3_Y, 1, linha_buf[3]);
        ssd1306_show(&disp);
        
        sleep_ms(500);
    }

}
