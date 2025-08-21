#include "stm32f10x.h" // Device header
#include "PWM.h"
/********************************180*******************************/
void Servo_Init(void)
{
	PWM_Init();
}

/// @brief 180度舵机角度
/// @param Angle 0-180
void Servo_SetAngle(float Angle)
{
	TIM_SetCompare1(TIM2, Angle / 180 * 2000 + 500);
}

/********************************360*******************************/

/// @brief 360度舵机
/// @param speed  -100-100
void Servo_Set360(int16_t speed)
{

	TIM_SetCompare1(TIM2, 1500 + 10 * speed);
}
