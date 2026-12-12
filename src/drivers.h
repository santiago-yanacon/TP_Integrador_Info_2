#ifndef DRIVERS_H
#define DRIVERS_H

#include "avr_api.h"

/* comunicacion UART */
#define BT_UART                 avr_uart0
#define BT_BAUDRATE             9600
#define BT_MAX_BYTE             255

/* temporizador del sistema (SysTick 1 segundo en Timer3) */
#define SYSTICK_TIMER           avr_TIM3
#define SYSTICK_BASE_MS         1000

/* PWM de los 3 sectores (Timer1) */
#define PWM_TIMER               avr_TIM1
#define PWM_MAX                 255

#define SECTORES_PORT           avr_GPIO_B
#define SECTOR_1_PIN            avr_GPIO_PIN_5      /* PB5 */
#define SECTOR_2_PIN            avr_GPIO_PIN_6      /* PB6 */
#define SECTOR_3_PIN            avr_GPIO_PIN_7      /* PB7 */
#define MASCARA_BITS_SECTORES   (SECTOR_1_PIN | SECTOR_2_PIN | SECTOR_3_PIN)

#define PWM_SECTOR_1            OCR1A               /* PB5 */
#define PWM_SECTOR_2            OCR1B               /* PB6 */
#define PWM_SECTOR_3            OCR1C               /* PB7 */

/* sensor de movimiento PIR HC-SR501 (PC0) */
#define PIR_PORT                avr_GPIO_C
#define PIR_PIN                 avr_GPIO_PIN_0      /* PC0 */
#define PIR_IN                  avr_GPIOC_IN_0

#endif
