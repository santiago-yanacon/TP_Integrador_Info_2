#ifndef MYLIB_H
#define MYLIB_H

#include "avr_api.h"

/* parametros de tiempos (en segundos) */
#define T_INACTIVIDAD_SEG  300
/* equivalen a 5 minutos */

/* miveles de intensidad luminica porcentual */
#define BRILLO_APAGADO          0
#define BRILLO_MAX              100
#define BRILLO_PASO_MANUAL      20 /*determina la tasa de paso del brillo en el modo manual*/
#define BRILLO_STANDBY          20
#define BRILLO_PC               40
#define BRILLO_MANUAL_INICIAL   60
#define BRILLO_LECTURA          80
#define BRILLO_FISICO           100

typedef enum {
    INICIO = 0,
    APAGADO,
    STANDBY,
    MODO_LECTURA,
    MODO_PC,
    MODO_FISICO,
    MODO_MANUAL,
    CANTIDAD_ESTADOS
} estados_t;

/* Modos vía bluetooth */
typedef enum {
    BT_NINGUNO = 0,
    BT_STANDBY,
    BT_LECTURA,
    BT_PC,
    BT_FISICO,
    BT_MANUAL
} modo_bt_t;

void init_driver(void); /* Inicializacion del driveer*/

estados_t f_inicio(void);
estados_t f_apagado(void);
estados_t f_standby(void);
estados_t f_modo_lectura(void);
estados_t f_modo_pc(void);
estados_t f_modo_fisico(void);
estados_t f_modo_manual(void);

/* Funciones de control de iluminacion */
void apagar_luces(void);
void encender_todos(unsigned char brillo);
void aplicar_manual(void);
void subir_brillo(void);
void bajar_brillo(void);
void toggle_sector(unsigned char num_sector);

/* Funciones de lectura de sensores y bluetooth */
unsigned char hay_movimiento(void);
char leer_dato_bt(void);
modo_bt_t leer_comando_bt(void);

/* Funciones de temporizacion */
void reiniciar_tiempo(void);
unsigned int leer_tiempo(void);

#endif
