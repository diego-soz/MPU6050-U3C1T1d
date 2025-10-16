// Define os pinos I2C
#define I2C_PORT_OLED i2c1
#define I2C_SDA_PIN_OLED 14
#define I2C_SCL_PIN_OLED 15
#define OLED_ADDR 0x3C

// Define as posições de exibição para cada linha
#define LINHA_TITULO_Y  0
#define LINHA_1_Y       16
#define LINHA_2_Y       32
#define LINHA_3_Y       48

char linha_buf[4][32] = {
    " ",
    " ",
    " ",
    " "
};

#define SERVO_PIN 2
#define MIN_Acc 0
#define MAX_Acc 20