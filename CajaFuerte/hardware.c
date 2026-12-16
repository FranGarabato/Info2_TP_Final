
#include "hardware.h"


//Instancia del display
static ssd1306_t oled;
static int oled_ready = 0;      //Me permite saber si el display se inicializo correctamente

//Estructura para el estado de los botones. Me permite ver su estado y evitar rebotes
typedef struct{
    unsigned int pin;
    int pre_read;
    int estado;
    uint32_t ult_camb_ms;
}btn_t;

//Estados iniciales de los botones. Se utilizan resistencias PULL_UP (Internas)
static btn_t btn_inc = {PIN_BTN_INC, 1, 1, 0};
static btn_t btn_cnf = {PIN_BTN_CNF, 1, 1, 0};

//Funcion para inicializar un boton
static void button_init(btn_t *button)
{
    gpio_init(button -> pin);
    gpio_set_dir(button -> pin, GPIO_IN);
    gpio_pull_up(button -> pin);

    button -> pre_read = 1;
    button -> estado = 1;
    button -> ult_camb_ms = milis();
}


//Funcion para detectar si se preciona un boton, aplicando antirrebote y evitando generar eventos nuevos si se mantiene presionado
static int button_pressed(btn_t *button)
{
    int reading;
    uint32_t now_ms;

    reading = gpio_get(button -> pin);
    now_ms = milis();       //Guardo el tiempo en el que se presiono, para el antirebote

    if (reading != button -> pre_read) {
        button -> pre_read = reading;
        button -> ult_camb_ms = now_ms;
    }

    if ((uint32_t)(now_ms - button -> ult_camb_ms) >= BTN_ANTIR_MS) {       //Verifico el tiempo entre señales del boton para evitar rebotes
        if (reading != button -> estado) {
            button -> estado = reading;

            if (button -> estado == 0) {
                return 1;
            }
        }
    }

    return 0;
}

//Inicializacion general del Micro
int hardware_init(void){
    //Inicio comunicacion i2c
    i2c_init(OLED_I2C_PORT,OLED_I2C_BAUDRATE);
    gpio_set_function(PIN_OLED_SDA, GPIO_FUNC_I2C);
    gpio_set_function(PIN_OLED_SCL, GPIO_FUNC_I2C);
    //Inicio los Botone
    button_init(&btn_inc);
    button_init(&btn_cnf);
    //Configuro los pines
    gpio_init(PIN_OPN);
    gpio_set_dir(PIN_OPN, GPIO_OUT);
    gpio_put(PIN_OPN, 0);

    gpio_init(PIN_ALRM);
    gpio_set_dir(PIN_ALRM, GPIO_OUT);
    gpio_put(PIN_ALRM, 0);

    oled.external_vcc = 0;

    //Inicio el display y veo si hay errores
    if(ssd1306_init(&oled, OLED_WIDTH, OLED_HEIGHT, OLED_I2C_ADDRESS, OLED_I2C_PORT) == 0){
        oled_ready = 0;
        return 0;
    }

    oled_ready = 1;

    ssd1306_clear(&oled);
    ssd1306_draw_string(&oled, 0, 0, 1, "CAJA FUERTE");
    ssd1306_draw_string(&oled, 0, 16, 1, "Iniciando...");
    ssd1306_show(&oled);

    return 1;

}

//Lectura del pulsador para incrementos
int btn_inc_prs(void){
    return button_pressed(&btn_inc);
}

//Lectur del pulsador para confirmar
int btn_cnf_prs(void){
    return button_pressed(&btn_cnf);
}

//Funcion para mostrar mensaje
void disp_msj(const char *line1, const char *line2){

    if(oled_ready == 0){        //Verifico el display
        return;
    }

    ssd1306_clear(&oled);

    if (line1 != 0) {
        ssd1306_draw_string(&oled, 0, 0, 1, line1);
    }

    if (line2 != 0) {
        ssd1306_draw_string(&oled, 0, 16, 1, line2);
    }

    ssd1306_show(&oled);
}

//Funcion para limpiar pantalla
void disp_clr(void){
    if (oled_ready == 0) {
        return;
    }

    ssd1306_clear(&oled);
    ssd1306_show(&oled);
}

//Funcion para controlar salida de puerta
void opn_out(int value){
    gpio_put(PIN_OPN, value != 0);
}

//Funcion para controlar alarma
void alrm_out(int value){
    gpio_put(PIN_ALRM, value != 0);
}

//Funcion para obtener tiempo desde el arranque
uint32_t milis(void){
    return time_us_32() / 1000U;
}

//Liberacion de recursos
void deinit(void){
    if (oled_ready != 0) {
        ssd1306_deinit(&oled);
        oled_ready = 0;
    }

    i2c_deinit(OLED_I2C_PORT);
}
