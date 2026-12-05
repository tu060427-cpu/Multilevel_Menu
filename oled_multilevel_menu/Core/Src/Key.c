#include "Key.h"
#include "stm32f103xb.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>

/* 初始化按键 */
void Key_Init(Key_cursorTypedef *Key)
{
    Key->state_up = 0;
    Key->state_down = 0;
    Key->current_up = 0;
    Key->last_up = 0;
    Key->current_down = 0;
    Key->last_down = 0;
    Key->voltage_up = 0;
    Key->voltage_down = 0;
    Key->Key_up = 0;
    Key->Key_down = 0;
}

/* 光标上移 */
void Key_up(Key_cursorTypedef *Key)
{
    Key->current_up = HAL_GetTick();
    Key->voltage_up = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13);

    if(Key->state_up == 0 && Key->voltage_up == 1)
    {
        Key->state_up = 1;
        Key->last_up = Key->current_up;
    }
    else if(Key->state_up == 1 && Key->voltage_up == 0)
    {
        Key->state_up = 2;
        Key->last_up = Key->current_up;
    }
    else if(Key->state_up == 2 && Key->voltage_up == 0)
    {
        if(Key->current_up - Key->last_up > 20)
        {
            Key->state_up = 0;
            Key->Key_up = 1;
            Key->last_up = Key->current_up;
        }
    }
    else if(Key->state_up == 2 && Key->voltage_up == 1)
    {
        Key->state_up = 0;
    }
}



/* 光标下移 */
void Key_down(Key_cursorTypedef *Key)
{
    Key->current_down = HAL_GetTick();
    Key->voltage_down = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_8);

    if(Key->state_down == 0 && Key->voltage_down == 1)
    {
        Key->state_down = 1;
        Key->last_down = Key->current_down;
    }
    else if(Key->state_down == 1 && Key->voltage_down == 0)
    {
        Key->state_down = 2;
        Key->last_down = Key->current_down;
    }
    else if(Key->state_down == 2 && Key->voltage_down == 0)
    {
        if(Key->current_down - Key->last_down > 20)
        {
            Key->state_down = 0;
            Key->Key_down = 1;
            Key->last_down = Key->current_down;
        }
    }
    else if(Key->state_down == 2 && Key->voltage_down == 1)
    {
        Key->state_down = 0;
    }
}


