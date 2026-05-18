#include "gpio.h"

/* Enable GPIO Clock */
static void gpio_clock_enable(GPIO_TypeDef *GPIOx)
{
    if (GPIOx == GPIOA)      RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    else if (GPIOx == GPIOB) RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    else if (GPIOx == GPIOC) RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    else if (GPIOx == GPIOD) RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    else if (GPIOx == GPIOE) RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
    else if (GPIOx == GPIOH) RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
}

/* Initialize GPIO */
void gpio_init(GPIO_TypeDef *GPIOx, gpio_config_t *config)
{
    if (config == 0 || config->pin > 15) return;

    gpio_clock_enable(GPIOx);

    /* Mode */
    GPIOx->MODER &= ~(0x3U << (2 * config->pin));
    GPIOx->MODER |=  (config->mode << (2 * config->pin));

    /* Output type */
    GPIOx->OTYPER &= ~(1U << config->pin);
    GPIOx->OTYPER |=  (config->otype << config->pin);

    /* Speed */
    GPIOx->OSPEEDR &= ~(0x3U << (2 * config->pin));
    GPIOx->OSPEEDR |=  (config->speed << (2 * config->pin));

    /* Pull-up / Pull-down */
    GPIOx->PUPDR &= ~(0x3U << (2 * config->pin));
    GPIOx->PUPDR |=  (config->pupd << (2 * config->pin));
}

/* Write pin */
void gpio_write(GPIO_TypeDef *GPIOx, uint8_t pin, uint8_t value)
{
    if (pin > 15) return;

    if (value)
        GPIOx->BSRR = (1U << pin);
    else
        GPIOx->BSRR = (1U << (pin + 16));
}

/* Safe toggle */
void gpio_toggle(GPIO_TypeDef *GPIOx, uint8_t pin)
{
    if (pin > 15) return;

    if (GPIOx->ODR & (1U << pin))
        GPIOx->BSRR = (1U << (pin + 16));
    else
        GPIOx->BSRR = (1U << pin);
}

/* Read pin */
uint8_t gpio_read(GPIO_TypeDef *GPIOx, uint8_t pin)
{
    if (pin > 15) return 0;

    return (uint8_t)((GPIOx->IDR >> pin) & 0x1);
}
