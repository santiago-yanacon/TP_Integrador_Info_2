#include "mylib.h"

int main(void) {
    init_driver();
    estados_t estado = INICIO;

    estados_t (*fsm[CANTIDAD_ESTADOS])(void) = {f_inicio,
        f_apagado,
        f_standby,
        f_modo_lectura,
        f_modo_pc,
        f_modo_fisico,
        f_modo_manual};

    while (1) {
        estado = (*fsm[estado])();
    }

    return 0;
}
