#include "stm32f10x.h" // Device header

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);

	//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	//	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM3, ENABLE);
	//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6| GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	TIM_InternalClockConfig(TIM3);

	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;	  // ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1; // PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0; // CCR
	TIM_OC1Init(TIM3, &TIM_OCInitStructure);
	TIM_OC2Init(TIM3, &TIM_OCInitStructure);
	TIM_OC3Init(TIM3, &TIM_OCInitStructure);
	TIM_OC4Init(TIM3, &TIM_OCInitStructure);
	
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
	TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
	TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);

	TIM_Cmd(TIM3, ENABLE);
}

void PWM_Set_Duty(uint8_t CHx, uint16_t duty)
{
	if (CHx == 1)
		TIM_SetCompare1(TIM3, duty);
	if (CHx == 2)
		TIM_SetCompare2(TIM3, duty);
	if (CHx == 3)
		TIM_SetCompare3(TIM3, duty);
	if (CHx == 4)
		TIM_SetCompare4(TIM3, duty);
}
void BACK(uint16_t duty)
{

	PWM_Set_Duty(1, duty);
	PWM_Set_Duty(2, 0);
	PWM_Set_Duty(3, duty);
	PWM_Set_Duty(4, 0);
}
void GO(uint16_t duty)
{
	PWM_Set_Duty(1, 0);
	PWM_Set_Duty(2, duty);
	PWM_Set_Duty(3, 0);
	PWM_Set_Duty(4, duty);
}
void LEFT(uint16_t duty)
{
	PWM_Set_Duty(1, 0);
	PWM_Set_Duty(2, duty);
	PWM_Set_Duty(3, duty);
	PWM_Set_Duty(4, 0);
}
void RIGHT(uint16_t duty)
{
	PWM_Set_Duty(1, duty);
	PWM_Set_Duty(2, 0);
	PWM_Set_Duty(3, 0);
	PWM_Set_Duty(4, duty);
}
void STOP(void)
{
	PWM_Set_Duty(1, 0);
	PWM_Set_Duty(2, 0);
	PWM_Set_Duty(3, 0);
	PWM_Set_Duty(4, 0);
}
