#ifndef HARDWARE_H
#define HARDWARE_H


#include<stdint.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "lib/ssd1306/ssd1306.h"

//Definicion de los pines de la Raspberry
#define PIN_OLED_SDA 4
#define PIN_OLED_SCL 5
#define PIN_BTN_INC 14
#define PIN_BTN_CNF 15
#define PIN_OPN 16
#define PIN_ALRM 17

//Configuracion del Display
#define OLED_I2C_PORT i2c0
#define OLED_I2C_BAUDRATE 100000
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_I2C_ADDRESS 0x3C

#define BTN_ANTIR_MS 30     //Retardo para antirrebote de los pulsadores


//Funciones para Hardware

int hardware_init(void);
int btn_inc_prs(void);
int btn_cnf_prs(void);
void disp_msj(const char *line1, const char *line2);
void disp_clr(void);
void opn_out(int value);
void alrm_out(int value);

uint32_t milis(void);
void deinit(void);



#endif
