#include "include.h"

AT(.com_text.bsp.gpio)
bool bsp_gpio_de_en(u8 io_num)
{
    gpio_t gpio;
    bsp_gpio_cfg_init(&gpio, io_num);
    if (gpio.sfr)
    {
        gpio.sfr[GPIOxDE] |= BIT(gpio.num);
        return true;
    }
    return false;
}

AT(.com_text.bsp.gpio)
bool bsp_gpio_pu_en(u8 io_num)
{
    gpio_t gpio;
    bsp_gpio_cfg_init(&gpio, io_num);
    if (gpio.sfr)
    {
        gpio.sfr[GPIOxDIR] |= BIT(gpio.num);
        gpio.sfr[GPIOxPU] |= BIT(gpio.num);
        return true;
    }
    return false;
}

AT(.com_text.bsp.gpio)
bool bsp_gpio_pd_en(u8 io_num)
{
    gpio_t gpio;
    bsp_gpio_cfg_init(&gpio, io_num);
    if (gpio.sfr)
    {
        gpio.sfr[GPIOxDIR] |= BIT(gpio.num);
        gpio.sfr[GPIOxPD] |= BIT(gpio.num);
        return true;
    }
    return false;
}

AT(.com_text.bsp.gpio)
bool bsp_gpio_get_sta(u8 io_num)
{
    gpio_t gpio;
    bsp_gpio_cfg_init(&gpio, io_num);
    if (gpio.sfr)
    {
        return ((gpio.sfr[GPIOx] & BIT(gpio.num)) >> gpio.num);
    }

    return false;
}
