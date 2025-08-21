#ifndef __OLED_GUI_H__
#define __OLED_GUI_H__

#include "stm32f10x.h"

void clear_buffer(void);
void pixel(uint8_t x, uint8_t y);
void OLED_Display(void);
void GUI_Fill(u8 sx, u8 sy, u8 ex, u8 ey);
void GUI_DrawLine(u8 x1, u8 y1, u8 x2, u8 y2);
void GUI_DrawRectangle(u8 x1, u8 y1, u8 x2, u8 y2);
void GUI_FillRectangle(u8 x1, u8 y1, u8 x2, u8 y2);
void GUI_FillRectangle(u8 x1, u8 y1, u8 x2, u8 y2);
static void _draw_circle_8(u8 xc, u8 yc, u8 x, u8 y);
void GUI_DrawCircle(u8 xc, u8 yc, u8 r);
void GUI_FillCircle(u8 xc, u8 yc, u8 r);
void GUI_DrawTriangel(u8 x0, u8 y0, u8 x1, u8 y1, u8 x2, u8 y2);
static void _swap(u8 *a, u8 *b);
static void _draw_h_line(u8 x0, u8 x1, u8 y);
void GUI_FillTriangel(u8 x0, u8 y0, u8 x1, u8 y1, u8 x2, u8 y2);

#endif
