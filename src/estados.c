#include "mylib.h"

/* Funcion auxiliar interna para los modos con brillo fijo */
static estados_t modo_fijo(unsigned char brillo, estados_t estado_actual)
{
    encender_todos(brillo);

    if (hay_movimiento()) reiniciar_tiempo();

    if ((leer_tiempo() > T_INACTIVIDAD_SEG) || (leer_comando_bt() == BT_STANDBY))
        {
        reiniciar_tiempo();
        return STANDBY;
        } else {
        return estado_actual;
        }
}

estados_t f_inicio(void)
{
    apagar_luces();
    reiniciar_tiempo();
    return APAGADO;
}

estados_t f_apagado(void)
{
    apagar_luces();

    if (hay_movimiento())
        {
        reiniciar_tiempo();
        return STANDBY;
        } else {
        return APAGADO;
        }
}

estados_t f_standby(void)
{
    modo_bt_t comando;

    encender_todos(BRILLO_STANDBY);

    if (hay_movimiento()) reiniciar_tiempo();

    if (leer_tiempo() > T_INACTIVIDAD_SEG)
        {
        reiniciar_tiempo();
        return APAGADO;
        }

    comando = leer_comando_bt();

    switch (comando)
    {
        case BT_LECTURA:
            reiniciar_tiempo();
            return MODO_LECTURA;

        case BT_PC:
            reiniciar_tiempo();
            return MODO_PC;

        case BT_FISICO:
            reiniciar_tiempo();
            return MODO_FISICO;

        case BT_MANUAL:
            reiniciar_tiempo();
            return MODO_MANUAL;

        default:
            return STANDBY;
    }
}

estados_t f_modo_lectura(void)
{
    return modo_fijo(BRILLO_LECTURA, MODO_LECTURA);
}

estados_t f_modo_pc(void)
{
    return modo_fijo(BRILLO_PC, MODO_PC);
}

estados_t f_modo_fisico(void)
{
    return modo_fijo(BRILLO_FISICO, MODO_FISICO);
}

estados_t f_modo_manual(void)
{
    char tecla = leer_dato_bt();

    switch (tecla) {
        case '+':
            subir_brillo();
            break;
        case '-':
            bajar_brillo();
            break;
        case '1':
            toggle_sector(1);
            break;
        case '2':
            toggle_sector(2);
            break;
        case '3':
            toggle_sector(3);
            break;
        default:  break;
    }

    aplicar_manual();

    if (hay_movimiento()) {
        reiniciar_tiempo();
    }

    if ((leer_tiempo() > T_INACTIVIDAD_SEG) || (tecla == 'S') || (tecla == 's')) {
        reiniciar_tiempo();
        return STANDBY;
    } else {
        return MODO_MANUAL;
    }
}
