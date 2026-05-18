#include "gpio.h"

int main(void)
{
    gpio_config_t led1 = {
        .pin = 5,
        .mode = GPIO_MODE_OUTPUT,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_HIGH,
        .pupd = GPIO_NO_PUPD
    };

    gpio_config_t led2 = {
        .pin = 6,
        .mode = GPIO_MODE_OUTPUT,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_HIGH,
        .pupd = GPIO_NO_PUPD
    };

    gpio_init(GPIOA, &led1);
    gpio_init(GPIOA, &led2);

    while (1)
    {
        gpio_toggle(GPIOA, 5);
        gpio_toggle(GPIOA, 6);

        for (volatile int i = 0; i < 2000000; i++);
    }
}
