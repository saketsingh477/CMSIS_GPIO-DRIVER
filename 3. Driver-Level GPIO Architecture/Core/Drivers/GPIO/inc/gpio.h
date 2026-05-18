#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "gpio_port.h"

/* Modes */
typedef enum {
    GPIO_MODE_INPUT  = 0x0,
    GPIO_MODE_OUTPUT = 0x1
} gpio_mode_t;

/* Output type */
typedef enum {
    GPIO_OTYPE_PP = 0,
    GPIO_OTYPE_OD = 1
} gpio_otype_t;

/* Speed */
typedef enum {
    GPIO_SPEED_LOW  = 0,
    GPIO_SPEED_MED  = 1,
    GPIO_SPEED_FAST = 2,
    GPIO_SPEED_HIGH = 3
} gpio_speed_t;

/* Pull config */
typedef enum {
    GPIO_NO_PUPD = 0,
    GPIO_PULLUP  = 1,
    GPIO_PULLDOWN = 2
} gpio_pupd_t;

/* Config structure */
typedef struct {
    uint8_t pin;
    gpio_mode_t mode;
    gpio_otype_t otype;
    gpio_speed_t speed;
    gpio_pupd_t pupd;
} gpio_config_t;

/* APIs */
void gpio_init(GPIO_TypeDef *GPIOx, gpio_config_t *config);
void gpio_write(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t value);
void gpio_toggle(GPIO_TypeDef *GPIOx, uint8_t pin);
uint8_t gpio_read(GPIO_TypeDef *GPIOx, uint8_t pin);

#endif
