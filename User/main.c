#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED_I2C.h"
#include "OLED_GUI.h"
#include "Serial.h"
#include <string.h>
#include "Timer.h"
#include "PWM.h"
#include <stdlib.h>

uint8_t duty = 70;

uint8_t tick1ms;
int main(void)
{
    PWM_Init();
    OLED_Init();
    Timer_Init();
    Serial_Init();

    OLED_ShowStr(42, 2, "start", 2);

    while (1)
    {
        OLED_ShowStr(0, 6, "Duty:", 2);
        OLED_ShowStr(72, 6, "1ms:", 2);
        OLED_ShowNum(103, 6, tick1ms, 3, 2);
        OLED_ShowNum(42, 6, duty, 2, 2);
        if (Serial_RxFlag == 1)
        {
            OLED_CLS();

            OLED_ShowStr(0, 0, Serial_RxPacket, 2);
            Serial_RxFlag = 0;
        }
        if (Serial_RxFlag == 2)
        {
            OLED_CLS();
            OLED_ShowchineseStr(0, 2, 16, Serial_RxPacket);
            Serial_RxFlag = 0;
        }
        if (Serial_RxFlag == 3)
        {
            OLED_ShowStr(40, 2, "      ", 2);
            
            if (strncmp(Serial_RxPacket, "OLED_FILL_", 10) == 0)
            {
                OLED_CLS();
                char ch[5];
                for (uint8_t i = 10, j = 0; i < 13; i++, j++)
                    ch[j] = Serial_RxPacket[i];
                OLED_Fill(atoi(ch));
            }
            else if (strncmp(Serial_RxPacket, "CIRCLE_", 7) == 0) // CIRCLE_064_030_005
            {
                clear_buffer();
                char x[3], y[2], r[3];
                for (uint8_t i = 7, j = 0; i < 10; i++, j++)
                    x[j] = Serial_RxPacket[i];
                for (uint8_t i = 11, j = 0; i < 14; i++, j++)
                    y[j] = Serial_RxPacket[i];
                for (uint8_t i = 15, j = 0; i < 18; i++, j++)
                    r[j] = Serial_RxPacket[i];
                GUI_DrawCircle(atoi(x), atoi(y), atoi(r));
            }
            else if (strncmp(Serial_RxPacket, "FILLCIRCLE_", 11) == 0) // FILLCIRCLE_064_030_005
            {
                clear_buffer();
                char x[3], y[3], r[3];
                for (uint8_t i = 11, j = 0; i < 14; i++, j++)
                    x[j] = Serial_RxPacket[i];
                for (uint8_t i = 15, j = 0; i < 18; i++, j++)
                    y[j] = Serial_RxPacket[i];
                for (uint8_t i = 19, j = 0; i < 22; i++, j++)
                    r[j] = Serial_RxPacket[i];
                GUI_FillCircle(atoi(x), atoi(y), atoi(r));
            }
            else if (strncmp(Serial_RxPacket, "RECTANGLE_", 10) == 0) // RECTANGLE_001_002_111_023
            {
                clear_buffer();
                char x1[3], y1[3], x2[3], y2[3];
                for (uint8_t i = 10, j = 0; i < 13; i++, j++)
                    x1[j] = Serial_RxPacket[i];
                for (uint8_t i = 14, j = 0; i < 17; i++, j++)
                    y1[j] = Serial_RxPacket[i];
                for (uint8_t i = 18, j = 0; i < 21; i++, j++)
                    x2[j] = Serial_RxPacket[i];
                for (uint8_t i = 22, j = 0; i < 25; i++, j++)
                    y2[j] = Serial_RxPacket[i];

                GUI_DrawRectangle(atoi(x1), atoi(y1), atoi(x2), atoi(y2));
            }
            else if (strncmp(Serial_RxPacket, "GO", 2) == 0) // GO_1200
            {
                OLED_ShowStr(40, 2, "GO", 2);
                GO(duty);
            }
            else if (strncmp(Serial_RxPacket, "BACK", 4) == 0) // RECTANGLE_001_002_111_023
            {
                OLED_ShowStr(40, 2, "BACK", 2);
                BACK(duty);
            }

            else if (strncmp(Serial_RxPacket, "LEFT", 4) == 0) // RECTANGLE_001_002_111_023
            {
                OLED_ShowStr(40, 2, "LEFT", 2);
                LEFT(duty);
            }

            else if (strncmp(Serial_RxPacket, "RIGHT", 5) == 0) // RECTANGLE_001_002_111_023
            {
                OLED_ShowStr(40, 2, "RIGHT", 2);
                RIGHT(duty);
            }
            else if (strncmp(Serial_RxPacket, "STOP", 4) == 0) // RECTANGLE_001_002_111_023
            {
                OLED_ShowStr(40, 2, "STOP", 2);
                STOP();
            }
            else if (strncmp(Serial_RxPacket, "DUTY", 4) == 0)
            {
                char ch[2]={'0','0'};
                for (uint8_t i = 4, j = 0; i < 6; i++, j++)
                    ch[j] = Serial_RxPacket[i];
                duty = atoi(ch);
            }
            Serial_RxFlag = 0;
        }
    }
}

void TIM1_UP_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        printf("Microsoft Windows [版本 10.0.22621.1992]\nC:\\Users\\HXBJ>TICK1MS:%03d\n", tick1ms);
        printf(Serial_RxPacket);
        tick1ms++;
        if (tick1ms == 100)
            tick1ms = 0;

        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
