#include"caja.h"
#include<unistd.h>      //Uso esta lbreria para simular un retardo en terminal en Mac



//Las siguientes funciones son para la primera simulacion en terminal

static int read_command(caja_t *caja, char *command)        //Funcion para leer de la terminal
{
    if (scanf(" %c", command) != 1 || *command == 'q')
    {
        caja->running = 0;

        return 0;
    }

    return 1;
}



static void reset_entry(caja_t *caja)       //Funcion para reiniciar los digitos en un nuevo intento
{
    caja->digit_index = 0;
    caja->current_digit = 0;
    caja->entered_code[0] = '\0';
}




//LAs siguientes funciones corresponden a los estados de la FSM

state_t state_wait (caja_t *caja){      //Estado que espera el comienzo del ingreso de una clave

    char command;       //Para guardar el comando del usuario en la terminal

    printf("\n=== WAIT: CAJA CERRADA ===\n");
    printf("Presione 'c' para comenzar o 'q' para salir: ");


    if (read_command(caja,&command) == 0){
        return WAIT;
    }

    if (command == 'c'){

        reset_entry(caja);
        printf("Ingreso de clave iniciado.\n");

        return INPUT;
    }

    printf("Comando no reconocido.\n");
    return WAIT;


}


state_t state_input (caja_t *caja){     //Estado en el cual se ingresa el codigo de la caja

    char command;

    if (caja -> digit_index >= CODE_LENGTH){        //Por seguridad me aseguro de que el programa no acceda fuera de los limites de entered_code

        caja -> entered_code[CODE_LENGTH] = '\0';

        return VERIFY;      //Si ya hay cuatro digitos se verifica la clave
    }

    printf("\n=== INPUT: INGRESO DE CLAVE ===\n");
    printf("Digito %u de %u. Valor actual: %u\n", caja->digit_index + 1, CODE_LENGTH, caja->current_digit);

    printf("Presione '+' para incrementar, 'c' para confirmar o 'q' para salir: ");

    if (read_command(caja, &command) == 0){
        return INPUT;
    }

    if (command == '+'){
        caja -> current_digit = (caja -> current_digit + 1U) % 10U;     //Utilizo el operador modulo para volver al 0 despues del 9
        return INPUT;
    }

    if (command =='c'){
        caja -> entered_code[caja->digit_index] = (char)('0' + caja->current_digit);      //Casteo a char para poder almacenar en entered_code

        caja -> digit_index ++;
        caja -> current_digit = 0;

        if (caja -> digit_index == CODE_LENGTH){

            caja -> entered_code[CODE_LENGTH] = '\0';
            printf("Se completo el ingreso de la clave.\n");

            return VERIFY;
        }

        return INPUT;       //Si faltan digitos permanecemos en el estado
    }

    printf("Comando no reconocido.\n");     //En caso de ingresar un comando no reconocido
    return INPUT;

}


state_t state_verify (caja_t *caja){        //Estado que compara la clave ingresada con la correcta

    printf("\n=== VERIFY: COMPROBANDO CLAVE ===\n");

    if (strcmp(caja -> entered_code, caja -> correct_code) == 0){

        printf("Clave correcta.\n");

        caja -> attempts = 0;

        return OPEN;
    }

    else{
        caja -> attempts ++;
        printf("Clave incorrecta.\n");
        return ERROR;
    }


}


state_t state_error (caja_t *caja){     //Estado para informar de error y controlar intentos restantes

    printf("\n=== ERROR: ACCESO DENEGADO ===\n");
    printf("Intento fallido %u de %u.\n", caja->attempts, MAX_ATTEMPTS);

    if (caja -> attempts >= MAX_ATTEMPTS){      //Si se alcanzo el maximo de intentos activa la alarma
        printf("Se alcanzo el maximo de intentos.\n");
        return ALARM;
    }

    reset_entry(caja);      //Reseteo la clave ingresada
    printf("Puede volver a intentar.\n");

    return INPUT;

    
}


state_t state_open (caja_t *caja){      //Estado para la apertura de la caja

    char command;
    if (caja -> door_open == 0){        //Si la caja estaba cerrada se abre
        caja -> door_open = 1;

        printf("\n=== OPEN: ACCESO AUTORIZADO ===\n");
        printf("SALIDA APERTURA = 1\n");
    }

    printf("Presione 'c' para cerrar la caja o 'q' para salir: ");

    if (read_command(caja,&command) == 0){      //Si se preciona "q" se termina el programa
        return OPEN;
    }

    if (command == 'c'){        //Si se ingresa "c" se cierra la caja
        caja -> door_open = 0;
        
        printf("SALIDA APERTURA = 0\n");
        printf("Caja cerrada.\n");

        return WAIT;
    }

    printf("Comando no reconocido.\n");     //Si no reconozco el comando se mantiene el estado

    return OPEN;
}


state_t state_alarm (caja_t *caja){     //Estado de alarma

    printf("\n=== ALARM: ALARMA ACTIVADA ===\n");
    printf("SALIDA ALARMA = 1\n");
    printf("Sistema bloqueado durante %d segundos.\n", ALARM_SECONDS);

    sleep(ALARM_SECONDS);       //Se simula un bloqueo del sistema durante la duracion de la alarma

    printf("SALIDA ALARMA = 0\n");
    printf("Bloqueo finalizado.\n");

    caja -> attempts = 0;       //Se resetea el contador de intentos y la clave ingresada
    reset_entry(caja);

    return WAIT;


}
