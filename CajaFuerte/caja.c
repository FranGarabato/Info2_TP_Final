#include<stdio.h>
#include<string.h>
#include"caja.h"
#include"hardware.h"



//Las siguientes funciones son auxiliares y privadas

static void reset_entry(caja_t *caja){      //Para reiniciar el ingrso de la clave
    caja -> digit_index = 0;
    caja -> current_digit = 0;
    caja -> entered_code[0] = '\0';
}

//Funcion para mostrar estado en el display, evitando actualizar el display si no hay datos distintos por mostrar
static void display_state(caja_t *caja, state_t state, const char *line1, const char *line2) {
    if (caja -> screen_initialized == 0 || caja -> displayed_state != state){
        disp_msj(line1, line2);

        caja -> displayed_state = state;
        caja -> screen_initialized = 1;
    }
}

//Funcion para construir la pantalla de ingreso de clave en el display
static void display_input(caja_t *caja) {
    char line2[(CODE_LENGTH * 2)];
    unsigned int i;

    for (i = 0; i < CODE_LENGTH; i++){
        if (i < caja -> digit_index){
            line2[i * 2] = caja -> entered_code[i];
        }

        else if (i == caja -> digit_index){
            line2[i * 2] = (char)('0' + caja -> current_digit);
        }
        else{
            line2[i * 2] = '_';
        }

        if (i < (CODE_LENGTH - 1)){
            line2[(i * 2) + 1] = ' ';
        }
    }

    line2[(CODE_LENGTH * 2) - 1] = '\0';

    disp_msj("INGRESE CLAVE", line2);

    caja -> displayed_state = INPUT;
    caja -> screen_initialized = 1;
}



//LAs siguientes funciones corresponden a los estados de la FSM

state_t state_wait (caja_t *caja){      //Estado que espera el comienzo del ingreso de una clave

    display_state (caja, WAIT, "CAJA CERRADA", "CONFIRMAR: INICIO");
    if (btn_cnf_prs()){     //Si se apreta confirmar, permite ingresar clave
        reset_entry(caja);

        return INPUT;
    }

    return WAIT;


}


state_t state_input (caja_t *caja){     //Estado en el cual se ingresa el codigo de la caja

    if (caja -> screen_initialized == 0 || caja -> displayed_state != INPUT) {      //Si es la primera vez que se entra en el estado, imprimo la pantalla de carga de clave
        display_input(caja);
    }

    if (caja -> digit_index >= CODE_LENGTH){        //Por seguridad me aseguro de que el programa no acceda fuera de los limites de entered_code

        caja -> entered_code[CODE_LENGTH] = '\0';

        return VERIFY;      //Si ya hay cuatro digitos se verifica la clave
    }


    if (btn_inc_prs()){     //Si se presiona el boton de incremento, se incrementa el digito seleccionado
        caja -> current_digit = (caja -> current_digit + 1) % 10;     //Utilizo el operador modulo para volver al 0 despues del 9
        display_input(caja);
        return INPUT;
    }

    if (btn_cnf_prs()){     //Si se presiona el boton de confirmacion, selecciono el siguiente digito
        caja -> entered_code[caja -> digit_index] = (char)('0' + caja->current_digit);      //Casteo a char para poder almacenar en entered_code

        caja -> digit_index ++;
        caja -> current_digit = 0;

        if (caja -> digit_index == CODE_LENGTH){        //Si se llego al final, paso al siguiente estado

            caja -> entered_code[CODE_LENGTH] = '\0';
            printf("Se completo el ingreso de la clave.\n");

            return VERIFY;
        }

        display_input(caja);

        return INPUT;       //Si faltan digitos permanecemos en el estado
    }

    return INPUT;

}


state_t state_verify (caja_t *caja){        //Estado que compara la clave ingresada con la correcta

    if (strcmp(caja -> entered_code, caja -> correct_code) == 0){

        caja -> attempts = 0;

        return OPEN;
    }

    else{       //Si no coincide la clave, incremento el contador de intentos y mando al estado ERROR
        caja -> attempts ++;

        return ERROR;
    }


}


state_t state_error (caja_t *caja){     //Estado para informar de error y controlar intentos restantes

    char line2[22];

    if (caja -> timed_state_active == 0){       //Si es la primera vez que se ingresa al estado, muestro la pantalla de error
        snprintf(line2, sizeof(line2), "INTENTO %u DE %u", caja -> attempts, MAX_ATTEMPTS);     //Armo el string segun el numero de intento
        disp_msj("CLAVE INCORRECTA", line2);

        caja -> displayed_state = ERROR;
        caja -> screen_initialized = 1;
        caja -> state_start_ms = milis();       //Guardo el momento en el que se entro al estado
        caja -> timed_state_active = 1;

        return ERROR;
    }

    if ((uint32_t)(milis() - caja -> state_start_ms) < ERROR_DISPLAY_MS){       //Mantengo la pantalla por un tiempo
        return ERROR;
    }

    caja -> timed_state_active = 0;

    if (caja -> attempts >= MAX_ATTEMPTS){      //Si se alcanzo el maximo de intentos activa la alarma
        return ALARM;
    }

    reset_entry(caja);      //Reseteo la clave ingresada

    return INPUT;

    
}


state_t state_open (caja_t *caja){      //Estado para la apertura de la caja

    if (caja -> door_open == 0){        //Si la caja estaba cerrada se abre
        caja -> door_open = 1;

        opn_out(1);
        disp_msj("ACCESO AUTORIZADO", "CAJA ABIERTA");

        caja -> displayed_state = OPEN;
        caja -> screen_initialized = 1;
    }

    else {
        display_state(caja, OPEN, "ACCESO AUTORIZADO", "CAJA ABIERTA");
    }


    if (btn_cnf_prs()){        //Si se presiona el boton de confirmar se cierra la caja
        caja -> door_open = 0;
        
        opn_out(0);
        return WAIT;
    }

    return OPEN;
}


state_t state_alarm (caja_t *caja){     //Estado de alarma

    if (caja -> timed_state_active == 0){

        caja -> door_open = 0;      //Me aseguro de que la caja e mantenga cerrada
        opn_out(0);
        alrm_out(1);

        disp_msj("ALARMA ACTIVADA", "ESPERE BLOQUEO");

        caja -> displayed_state = ALARM;
        caja -> screen_initialized = 1;
        caja -> state_start_ms = milis();       //Comienza el conteo de tiempo durante el cual estara bloqueada la caja
        caja -> timed_state_active = 1;

        return ALARM;
    }

    if ((uint32_t)(milis() - caja -> state_start_ms) < ALARM_MS){
        return ALARM;
    }

    alrm_out(0);        //Se apaga la alarma pasado el tiempo
    caja -> timed_state_active = 0;
    caja -> attempts = 0;       //Se resetea el contador de intentos y la clave ingresada
    reset_entry(caja);

    return WAIT;


}
