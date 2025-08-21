#ifndef __AD_H
#define __AD_H

void AD_Init(void);
uint16_t AD_GetValue(void);
uint16_t Get_Adc(uint8_t ch);
uint16_t Get_Adc_Average(uint8_t ch, uint8_t times);
void AD_DMA_Init(void);
extern uint16_t AD_Value[4];
#endif
