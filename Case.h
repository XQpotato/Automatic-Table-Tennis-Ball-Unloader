#ifndef __CASE_H
#define __CASE_H

#include "HeaderFile.h"

/*灰度计次对应功能函数*/
void Case_Black_Left(void);		//识别并左转
void Case_Black_Right(void);	//识别并右转
void Case_Black_Go(void);		//识别并前进
void Case_Black_Stop(void);		//识别并停下

/*红外计次对应功能函数*/
void Case_hongwai_Go(void);		//忽视障碍物
void Case_hongwai_Stay(void);	//识别障碍物并停留
void Case_hongwai_PutBull(void);	//最后放球

#endif
