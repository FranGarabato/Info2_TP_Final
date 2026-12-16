#include "pico/stdlib.h"        //Para manejar las aalidas y entradas del micro
#include"caja.h"
#include"hardware.h"
#include<stdio.h>

typedef state_t (*state_function_t)(caja_t *caja);      //creo un tipo de dato que es puntero a una funcion que recibe un puntero a la estructura caja_t y devuelve un estado state_t


static state_function_t const fsm [] = {
    [WAIT] = state_wait,
    [INPUT] = state_input,
    [VERIFY] = state_verify,
    [ERROR] = state_error,
    [OPEN] = state_open,
    [ALARM] = state_alarm,
};

int main (void){

    stdio_init_all();       //Para tener comunicacin usb con raspberry y poder ver mensajes en terminal

    if (hardware_init() == 0){      //Verifico que se inicie todo correctamente, sino termino el proceso e informo error
        printf("ERROR DE INICIALIZACION DE HARDWARE\n");

        deinit();
        return 1;
    }
    //Creo la estructura con los datos iniciales de la caja fuerte
    caja_t caja = {
        .correct_code = DEFAULT_CODE,
        .entered_code = "",
        .digit_index = 0,
        .current_digit = 0,
        .attempts = 0,
        .door_open = 0,
        .running = 1,
        .state_start_ms = 0,
        .timed_state_active = 0,
        .displayed_state = WAIT,
        .screen_initialized = 0
    };

    state_t state = WAIT;
    printf("Caja fuerte inicio correctamente.\n");       //Mando mensaje a PC para confirmar inicializacion de la caja fuerte

    while(caja.running){

        if((unsigned int)state >= (sizeof(fsm) / sizeof(fsm[0])) || fsm[state] == 0){       //Proteccion en caso de valor de estado fuera de rango
            printf("Error: Estados desconocido.\n");
            caja.running = 0;
            break;
        }

        state = fsm[state] (&caja);
        sleep_ms(1);        //Limito un toque la velocidad en la cual se ejecuta el ciclo, es innecesario que vaya tan rapido
    }

    //Si termina de funcionar la FSM, termino el programa
    opn_out(0);
    alrm_out(0);
    deinit();
    printf("Progrma Finalizado\n");

    return 0;
}
