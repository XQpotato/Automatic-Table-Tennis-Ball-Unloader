#include "HeaderFile.h"

void Servo_Set(void)
{
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1600);
	HAL_Delay(350);
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1500);
	HAL_Delay(1000);
	  __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1600);
	HAL_Delay(750);
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1500);
	HAL_Delay(1000);
	  __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1600);
	HAL_Delay(850);
	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1500);
	HAL_Delay(1000);
}
