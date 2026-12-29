#ifndef __HEADERFILE_H
#define __HEADERFILE_H


/******工程配置自带头文件*******/
#include "stm32g4xx.h"
#include "main.h"
#include "gpio.h"
#include "tim.h"

/******C语言头文件**************/
#include "stdio.h"
#include "string.h"
#include "stdint.h"

/******工程文件Code头文件******/
#include "Car.h"
#include "oled.h"
#include "Menu.h"
#include "Luxian.h"
#include "Case.h"
#include "Servo.h"



/***********全局变量************/
extern	float   Err;					//灰度传感器权重误差值
extern	uint8_t Black_Cnt;				//长黑线计次
extern	uint8_t Flag_90_Left;			//左转标志位
extern	uint8_t Flag_90_Right;			//右转标志位
extern	uint8_t Flag_Stop;				//停车标志位
extern	uint8_t Flag_Sensor_1;			//最左边传感器消抖标志位
extern	uint8_t Flag_Sensor_5;			//最右边传感器消抖标志位

extern  uint8_t Event_Close;			//事件结束标志位（计次转弯路线）
extern  uint8_t Event_Pending;			//事件开始标志位（计次转弯路线）

extern  uint8_t Flag_hongwai_Run;		//移走障碍物标志位（仅限第二圈使用）
extern  uint8_t Flag_hongwai_Stop;		//遇到障碍物标志位（仅限第二圈使用）
extern  uint8_t hongwai_Event_Pending;	//红外事件开始标志位
extern  uint8_t hongwai_Event_Close;	//红外事件结束标志位
extern  uint8_t hongwai_Cnt;
extern  volatile uint8_t Now_hongwai;	//仅限第一圈起跑线位置挡板功能

#endif





/*********************************************************************************************
**里面定义的数组不能放在公共头文件包含区域，否则被认定重复定义，必须在调用的地方包含这个文件**

#include "bmp.h"		//图片库
#include "oledfont.h"	//字符库以及ASCII码
#include "Menufont.h"	//多级菜单库

！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
*********************************************************************************************/
