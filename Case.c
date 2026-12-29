#include "HeaderFile.h"


/**************************************/
/*        灰度计次选择功能部分        */
/**************************************/
void Case_Black_Left(void)
{
	Flag_90_Left=1;
	Car_Go(50,50);
	HAL_Delay(210);
	Car_90_Left(55,55);
	HAL_Delay(70);
	while(Flag_90_Left==1)
	{
		Car_90_Left(55,55);
		if(Sensor_1==SET){Flag_Sensor_1=1;}
		if((Sensor_2==GPIO_PIN_SET)&&(Flag_Sensor_1==1))
		{
			Flag_Sensor_1=0;
			Flag_90_Left=0;
			Car_Stop();
		}
	}
}

void Case_Black_Right(void)
{
	Flag_90_Right=1;
	Car_Go(50,50);
	HAL_Delay(210);
	Car_90_Right(55,55);
	HAL_Delay(70);
	while(Flag_90_Right==1)
	{
		Car_90_Right(55,55);
		if(Sensor_5==SET){Flag_Sensor_5=1;}
		if((Sensor_4==GPIO_PIN_SET)&&(Flag_Sensor_5==1))
		{
			Flag_Sensor_5=0;
			Flag_90_Right=0;
			Car_Stop();
		}
	}
}

void Case_Black_Go(void)
{
	Car_Go(50,50);
}

void Case_Black_Stop(void)
{
	Flag_Stop=1;
	while(Flag_Stop==1)
	{
		Car_Stop();
	}
}



/**************************************/
/*     红外灰度计次选择功能部分       */
/**************************************/
void Case_hongwai_Go(void)		//忽视障碍物
{
	while(Flag_hongwai_Run==0)	{Err=Sensor_Error();Car_Trace(Err,50);}
	if(Flag_hongwai_Run==1)		{Flag_hongwai_Run=0;}
}

void Case_hongwai_Stay(void)	//识别障碍物并停留
{
	while(Flag_hongwai_Run==0)	{Car_Stop();}
	if(Flag_hongwai_Run==1)		{Flag_hongwai_Run=0;}	
}

void Case_hongwai_PutBull(void)	//最后放球
{
	Car_Stop();
	Servo_Set();
	while(1)
	{
		Car_Stop();
	}
}
