#ifndef __CAR_H
#define __CAR_H

#include "HeaderFile.h"

float Sensor_Error(void);	//计算PID的数值
void Car_Init(void);		//小车初始化
void Car_Stop(void);		//小车停止
void Car_Go(uint8_t Speed_Left,uint8_t Speed_Right);		//小车前进
void Car_90_Left(uint8_t Speed_Left,uint8_t Speed_Right);	//小车直角左转弯
void Car_90_Right(uint8_t Speed_Left,uint8_t Speed_Right);	//小车直角左转弯
void Car_Trace(float Err,uint8_t Speed);	//通用循迹
uint8_t Black_Num(void);			//返回黑线计次数据
uint8_t hongwai_Num(void);	  		//返回红外计次数据


uint8_t Key_GetEvent(void);		//获取按键状态事件


/**************************************/
/*       按键获取事件状态定义         */
/**************************************/

#define Key_Event_None   0				//啥也不按下
#define Key_Event_Ok     1				//按下Ok键
#define Key_Event_Back 	 2				//按下返回键
#define Key_Event_Up 	 3				//按下上调键
#define Key_Event_Down   4				//按下下调键
#define Key_Event_Enter  5				//按下进入下一级菜单


#endif
