#ifndef CAJA_H
#define CAJA_H

#include<stdio.h>
#include<string.h>


#define CODE_LENGTH 4       //Cantidad de digitos para la clave
#define DEFAULT_CODE "1234"     //Clave predeterminada
#define MAX_ATTEMPTS 3      //Cantidad maxima permitida de intentos erroneos
#define ALARM_SECONDS 5     //Tiempo que dura la alarma (Segundos)


typedef enum {WAIT = 0, INPUT, VERIFY, ERROR, OPEN, ALARM} state_t;     //Defino los estados de la fsm y le asigno identificador numerico

typedef struct{                             //Defino una estructura con los datos de la caja
    char correct_code [CODE_LENGTH +1];     //El "+1" es para contemplar el terminador de cadenas de caracteres
    char entered_code [CODE_LENGTH +1];
    unsigned int digit_index;
    unsigned int current_digit;
    unsigned int attempts;
    unsigned int door_open;
    unsigned int running;

} caja_t;

//Prototipos de las funciones que representan los distintos estados de la fsm
state_t state_wait (caja_t *caja);
state_t state_input (caja_t *caja);
state_t state_verify (caja_t *caja);
state_t state_error (caja_t *caja);
state_t state_open (caja_t *caja);
state_t state_alarm (caja_t *caja);


#endif
