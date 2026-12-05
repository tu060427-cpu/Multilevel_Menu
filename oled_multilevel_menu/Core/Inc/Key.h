#ifndef __KEY_H
#define __KEY_H

#include "main.h"
#include <stdint.h>

typedef struct
{
    uint8_t state_up;//0:未按下 1:按下 2:松开
    uint8_t state_down;
    uint32_t current_up;
    uint32_t last_up;
    uint32_t current_down;
    uint32_t last_down;
    uint8_t voltage_up;
    uint8_t voltage_down;
    uint8_t Key_up;
    uint8_t Key_down;
}Key_cursorTypedef;


void Key_Init(Key_cursorTypedef *Key);
void Key_up(Key_cursorTypedef *Key);
void Key_down(Key_cursorTypedef *Key);





#endif
