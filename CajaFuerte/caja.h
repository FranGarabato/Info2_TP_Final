#ifndef CAJA_H
#define CAJA_H

#include<stdint.h>
#include<stdio.h>
#include<string.h>



#define CODE_LENGTH 4       //Cantidad de digitos para la clave
#define DEFAULT_CODE "1234"     //Clave predeterminada
#define MAX_ATTEMPTS 3      //Cantidad maxima permitida de intentos erroneos
#define ALARM_MS 5000     //Tiempo que dura la alarma (Segundos)
#define ERROR_DISPLAY_MS 1200      //Tiempo que se muestra el mensaje de error en pantalla


typedef enum {WAIT = 0, INPUT, VERIFY, ERROR, OPEN, ALARM} state_t;     //Defino los estados de la fsm y le asigno identificador numerico

typedef struct{                             //Defino una estructura con los datos de la caja
    char correct_code [CODE_LENGTH +1];     //El "+1" es para contemplar el terminador de cadenas de caracteres
    char entered_code [CODE_LENGTH +1];
    unsigned int digit_index;
    unsigned int current_digit;
    unsigned int attempts;
    unsigned int door_open;
    unsigned int running;

    //Para la temporizacion (no bloqueante) de los estados de error y alarma
    uint32_t state_start_ms;
    int timed_state_active;

    //Datos para actualizar el display solo cuando es necesario (Hay cambios que mostrar)
    state_t displayed_state;
    int screen_initialized;

} caja_t;

//Prototipos de las funciones que representan los distintos estados de la fsm
state_t state_wait (caja_t *caja);
state_t state_input (caja_t *caja);
state_t state_verify (caja_t *caja);
state_t state_error (caja_t *caja);
state_t state_open (caja_t *caja);
state_t state_alarm (caja_t *caja);


#endif
