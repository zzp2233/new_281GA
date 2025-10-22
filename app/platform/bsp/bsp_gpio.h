#ifndef _BSP_GPIO_H
#define _BSP_GPIO_H

bool bsp_gpio_de_en(u8 io_num);
bool bsp_gpio_pu_en(u8 io_num);
bool bsp_gpio_pd_en(u8 io_num);
bool bsp_gpio_get_sta(u8 io_num);

#endif // _BSP_GPIO_H
