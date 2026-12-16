# Info 2 - Trabajo Práctico Final
# Caja Fuerte Digital
### Descripción
El objetivo del presente proyecto es la realización de una caja fuerte digital, por medio del desarrollo de una máquina de estados. La caja fuerte tendrá el siguiente funcionamiento: Al presionar el botón de confirmación, se pedirá al usuario el ingreso de cuatro dígitos, correspondientes a la combinación que acciona el mecanismo de apertura de la caja fuerte. Una vez ingresado el código, el usuario volverá a presionar el botón de confirmación. En caso de ser correcto el código ingresado, el cual será de 4 dígitos, la caja fuerte se abrirá, y permanecerá en ese estado hasta que el usuario nuevamente presione el botón de confirmación.
En caso de ingresar una clave incorrecta, el sistema permitirá dos intentos más. Si al tercer intento el usuario no lograse introducir correctamente la clave, ese emitirá una alarma, la cual permanecerá encendida y no permitirá interacción alguna con el sistema durante un periodo determinado de tiempo. Transcurrido dicho periodo volverá al estado de espera.
En la siguiente imagen se puede visualizar el diagrama de estados y transiciones de la máquina de estados:

<div align="center">
  <img src="Diagrama_de_Estados.png" alt="Diagrama de Estados y Transisiones" width="300">
</div>

### Implementación
Se buscará implementar esta máquina por medio de un microcontrolador ESP 32 programado en lenguaje C. Simultáneamente se simulará la apertura de la caja fuerte con una contactora, la cual se activa con la circulación de corriente continua. Si fuese necesario, se agregara una etapa conmutadora con BJT.
El sistema también contará con un display LCD que mostrará los datos ingresados, y un teclado rudimentario con pulsadores.

# Versión final
El proyecto se completó utilizando una Raspberry Pi pico, en vez de con una ESP32 como se propuso en un principio. La versión final consta de este microcontrolador, un led para indicar la apertura de la caja fuerte, un buzzer para la alarma, dos botones (uno de incrementos y uno de confirmación), y un display oled.
El usuario puede ingresar la clave tras presionar el botón de confirmación. Luego con el botón de incrementos puede recorrer valores del 0 al 9. Con el botón de confirmación, confirma el digito ingresado y pasa al siguiente. Tras presionar confirmar luego del último dígito, se verifica que el código sea correcto. En caso positivo, se prende el led para indicar que la puerta se abrió. Se puede cerrar la puerta presionando de nuevo el botón de confirmar. En caso negativo se darán hasta de intentos más, luego de los cuales se acciona una alarma por un tiempo definido (5 segundos en la configuración actual).
Se puede ver un video del funcionamiento en el siguiente [link](https://drive.google.com/file/d/1HjnDp2FPGGliiw_DWsd_Z_49qTQmxGcl/view?usp=sharing)

## Breve descripción del programa
El programa se encuentra dividido, principalmente en 3 partes. El main por un lado, las funciones que representan a los estados por otro, y las funciones que permiten configurar e interactuar con el hardware.
El archivo caja.h contiene las configuraciones, por medio de macros, de la caja, así como los prototipos de las funciones de estado. caja.c contiene las definiciones de las funciones, más algunas funciones privadas para organizar los datos a mostrar.
 hardware.h posee la configuración, por medio de macros, del micro, así como los prototipos de las funciones para operar el hardware. Estas funciones se encuentran definidas en hardware.c.
main.c se limita a definir los datos de la caja mediante una estructura, inicializar la máquina y crear el loop de la FSM.
Todo el código se encuentra detalladamente comentado.

