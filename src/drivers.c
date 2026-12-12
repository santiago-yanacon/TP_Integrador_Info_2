#include "mylib.h"
#include "drivers.h"
/* variable de temporizacion en segundos */
static volatile unsigned int seg_transcurridos = 0;

/* variables de estado del modo manual */
static unsigned char manual_brillo = BRILLO_MANUAL_INICIAL;
static bit_t manual_sectores;

static void contar_seg(void)
{
    seg_transcurridos++;
}

/* funcion para escribir el PWM sobre los 3 canales */
static void pwm_por_sectores(unsigned char brillo, unsigned char s1, unsigned char s2, unsigned char s3)
{
    unsigned char pwm;

    if (brillo > BRILLO_MAX) brillo = BRILLO_MAX;

    pwm = (unsigned char)(((unsigned int)brillo * PWM_MAX) / 100);

    PWM_SECTOR_1 = s1 ? pwm : 0;
    PWM_SECTOR_2 = s2 ? pwm : 0;
    PWM_SECTOR_3 = s3 ? pwm : 0;
    /* el cero determina el estado (ON/OFF) del sector */
}

void init_driver(void)
{
    /* inicializacion de salidas PWM (puerto B)*/
    GpioInitStructure_AVR salidas;
    salidas.port = SECTORES_PORT;
    salidas.pines = MASCARA_BITS_SECTORES;
    salidas.modo = avr_GPIO_mode_Output;
    init_gpio(salidas);

    /* inicializacion de entrada, sensor de movimiento en PC0 */
    GpioInitStructure_AVR entradas;
    entradas.port = PIR_PORT;
    entradas.pines = PIR_PIN;
    entradas.modo = avr_GPIO_mode_Input;
    init_gpio(entradas);

    /* inicializacion de UART0 para Bluetooth HC-05 */
    UartInitStructure uart_cfg;
    uart_cfg.uart_port = BT_UART;
    uart_cfg.baudrate = BT_BAUDRATE;
    init_uart_avr(uart_cfg);

    /* inicializacion de Timer1 en Fast PWM */
    PWMInitStructure_AVR pwm_cfg;
    pwm_cfg.timernumber = PWM_TIMER;
    pwm_cfg.ClockSource = avr_TIM_Clock_SystemClockPrescalingx64;
    pwm_cfg.output_Type = avr_TIM1_Out_Clear_OC1A | avr_TIM1_Out_Clear_OC1B | avr_TIM1_Out_Clear_OC1C;
    pwm_cfg.dutyA = 0;
    pwm_cfg.dutyB = 0;
    pwm_cfg.dutyC = 0;
    pwm_cfg.avr_pwm_handler = 0;
    init_Fast_PWm_timer(pwm_cfg);

    /* inicializacion de SysTick cada 1 segundo */
    SystickInitStructure_AVR systick_cfg;
    systick_cfg.timernumber = SYSTICK_TIMER;
    systick_cfg.time_ms = SYSTICK_BASE_MS; /*1000 ms*/
    systick_cfg.avr_systick_handler = contar_seg;
    init_Systick_timer(systick_cfg);

    /* estado inicial de variables para el modo manual */
    manual_brillo = BRILLO_MANUAL_INICIAL;
    manual_sectores.B0 = 1;
    manual_sectores.B1 = 1;
    manual_sectores.B2 = 1;
    apagar_luces();

    sei();
}

void apagar_luces(void)
{
    pwm_por_sectores(BRILLO_APAGADO, 0, 0, 0);
}

void encender_todos(unsigned char brillo)
{
    pwm_por_sectores(brillo, 1, 1, 1);
}

void aplicar_manual(void)
{
    pwm_por_sectores(manual_brillo, manual_sectores.B0, manual_sectores.B1, manual_sectores.B2);
}

void subir_brillo(void)
{
    if (manual_brillo <= (BRILLO_MAX - BRILLO_PASO_MANUAL))
        {
        manual_brillo += BRILLO_PASO_MANUAL;
        } else {
        manual_brillo = BRILLO_MAX;
        }
}

void bajar_brillo(void)
{
    if (manual_brillo >= (BRILLO_APAGADO + BRILLO_PASO_MANUAL))
        {
        manual_brillo -= BRILLO_PASO_MANUAL;
        } else {
        manual_brillo = BRILLO_APAGADO;
        }
}

void toggle_sector(unsigned char num_sector)
{
   switch (num_sector)
   {
        case 1:
            manual_sectores.B0 ^= 1;
            break;
        case 2:
            manual_sectores.B1 ^= 1;
            break;
        case 3:
            manual_sectores.B2 ^= 1;
            break;
    }
}

unsigned char hay_movimiento(void) /* lectura del sensor de movimiento */
{
    if (PIR_IN) return 1;
        return 0;
}

char leer_dato_bt(void) /* lectura del dato bluetooth */
{
    unsigned int rx = uart_getc();

    if (rx <= BT_MAX_BYTE) /* valida que el dato recibido este dentro de 0 a 255 */
        {
        return rx;
        } else {
        return 0;
        }

}

modo_bt_t leer_comando_bt(void)
{
    char dato = leer_dato_bt();

    switch (dato)
    {
        case 'S':
        case 's':
            return BT_STANDBY;
        case 'L':
        case 'l':
            return BT_LECTURA;
        case 'P':
        case 'p':
            return BT_PC;
        case 'F':
        case 'f':
            return BT_FISICO;
        case 'M':
        case 'm':
            return BT_MANUAL;
        default:
            return BT_NINGUNO;
    }
}

void reiniciar_tiempo(void)
{
    seg_transcurridos = 0;
}

unsigned int leer_tiempo(void)
{
    return seg_transcurridos;
}
