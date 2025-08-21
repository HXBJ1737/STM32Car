#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void PWM_Set_Duty(uint8_t CHx, uint16_t duty);
void L_forward(uint16_t duty);
void L_backward(uint16_t duty);
void R_forward(uint16_t duty);
void R_backward(uint16_t duty);
void GO(uint16_t duty);
void BACK(uint16_t duty);
void LEFT(uint16_t duty);
void RIGHT(uint16_t duty);
void STOP(void);
#endif
