#include "oled_menu.h"
#include "OLED.h"
#include <stdint.h>

#define MENU_ITEM_NUM       6       /* 菜单项总数 */
#define MENU_LINE_NUM       4       /* 屏幕一页显示的行数 */
#define MENU_LINE_HEIGHT    16      /* 每行高度 */

/* 菜单项名称 */
static const char *menu_item[MENU_ITEM_NUM] =
{
    "led",
    "buzzer",
    "timing",
    "music",
    "naiwa",
    "......"
};

uint8_t menu_current_cursor = 1;        /* 光标位置 */
static uint8_t menu_first = 1;          /* 菜单项第一行序号 */
static uint8_t menu_need_update = 1; 

/**
  * 函    数：按当前光标绘制菜单
  */
static void oled_menu_show(void)
{
    uint8_t i;
    uint8_t line;                       /* 菜单项行号 */

    OLED_Clear();
    for(i = 0; i < MENU_LINE_NUM; i++)
    {
        line = menu_first + i;
        if(line > MENU_ITEM_NUM)break;

        OLED_ShowString(0, i * MENU_LINE_HEIGHT,
                        (line == menu_current_cursor) ? "->" : "  ", OLED_8X16);
        OLED_ShowString(16, i * MENU_LINE_HEIGHT, (char *)menu_item[line - 1], OLED_8X16);

        if(line == menu_current_cursor)
        {
            OLED_ReverseArea(0, i * MENU_LINE_HEIGHT, 128, MENU_LINE_HEIGHT);
        }
    }
    OLED_Update();
}

void oled_menu_cursor(Key_cursorTypedef *Key)
{
    if(Key->Key_up == 1)
    {
        if(menu_current_cursor > 1)menu_current_cursor--;
        else menu_current_cursor = MENU_ITEM_NUM;
        Key->Key_up = 0;
        menu_need_update = 1;
    }

    if(Key->Key_down == 1)
    {
        if(menu_current_cursor < MENU_ITEM_NUM)menu_current_cursor++;
        else menu_current_cursor = 1;
        Key->Key_down = 0;
        menu_need_update = 1;
    }

    if(menu_need_update)
    {
        menu_need_update = 0;

        if(menu_current_cursor < menu_first)
        {
            menu_first = menu_current_cursor;                           /* 页向上滚 */
        }
        else if(menu_current_cursor > menu_first + MENU_LINE_NUM - 1)
        {
            menu_first = menu_current_cursor - (MENU_LINE_NUM - 1);     /* 页向下滚 */
        }

        oled_menu_show();
    }
}
