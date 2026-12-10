#include"caja.h"

typedef state_t (*state_function_t)(caja_t *caja);      //creo un tipo de dato que es puntero a una funcion que     recibe un puntero a la estructura caja_t y devuelve un estado state_t


static state_function_t const fsm [] = {
    [WAIT] = state_wait,
    [INPUT] = state_input,
    [VERIFY] = state_verify,
    [ERROR] = state_error,
    [OPEN] = state_open,
    [ALARM] = state_alarm,
};

int main (void){

    caja_t caja = {
        .correct_code = "1234",
        .entered_code = "",
        .digit_index = 0,
        .current_digit = 0,
        .attempts = 0,
        .door_open = 0,
        .running = 1
    };

    state_t state = WAIT;

    //Mensajes para prueba en terminal (No se aplicara en la version final)
    printf("================================\n");
    printf("        CAJA FUERTE DIGITAL\n");
    printf("================================\n");
    printf("Clave configurada para esta prueba: 1234\n");
    printf("Comandos: '+' incrementa, 'c' confirma, 'q' sale.\n");

    while(caja.running){

        if((int)state < 0 || (int)state > ALARM){       //Proteccion en caso de valor de estado fuera de rango
            printf("Error: Estados desconocido.\n");
            caja.running = 0;
            break;
        }

        state = fsm[state] (&caja);
    }

    return 0;
}
