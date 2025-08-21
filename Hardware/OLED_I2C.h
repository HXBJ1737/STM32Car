#ifndef __OLED_I2C_H
#define __OLED_I2C_H

#include "stm32f10x.h"

#define OLED_ADDRESS 0x78 // 通过调整0R电阻,屏可以0x78和0x7A两个地址 -- 默认0x78

typedef enum
{
    FRAME_2 = 0x07,
    FRAME_3 = 0x04,
    FRAME_4 = 0x05,
    FRAME_5 = 0x06,
    FRAME_6 = 0x00,
    FRAME_32 = 0x01,
    FRAME_64 = 0x02,
    FRAME_128 = 0x03,
} Roll_Frame;

void I2C_Configuration(void);
void I2C_WriteByte(uint8_t addr, uint8_t data);
void WriteCmd(unsigned char I2C_Command);
void WriteDat(unsigned char I2C_Data);
void OLED_Init(void);
void OLED_SetPos(unsigned char x, unsigned char y);
void OLED_Fill(unsigned char fill_Data);
void OLED_CLS(void);
void OLED_ON(void);
void OLED_OFF(void);

void OLED_Inside_Ver_Hor_Sroll(uint8_t start_page, uint8_t end_page, uint8_t scroll_offset, Roll_Frame frame, uint8_t dir,uint8_t hor);
void open_Sroll(void);
/********************************************************************************/
uint32_t OLED_Pow(uint32_t X, uint32_t Y);
void OLED_ShowChar(unsigned char x, unsigned char y,  char ch, unsigned char TextSize);
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint16_t TextSize);
void OLED_ShowSignedNum(uint8_t x, uint8_t y, int32_t Number, uint8_t Length, uint16_t TextSize);
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint16_t TextSize);
void OLED_ShowBinNum(uint8_t x, uint8_t y, uint32_t Number, uint8_t Length, uint8_t TextSize);
void OLED_ShowStr(unsigned char x, unsigned char y, char ch[], unsigned char TextSize);
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N);
void OLED_DrawBMP(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, unsigned char BMP[]);

void OLED_Showchinese16(uint8_t x, uint8_t y, char *s);
void OLED_ShowchineseStr(uint8_t x, uint8_t y, uint8_t size, char *str);
void OLED_Showchinese(uint8_t x, uint8_t y, char *s);



#endif
