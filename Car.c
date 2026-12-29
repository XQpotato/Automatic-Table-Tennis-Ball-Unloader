#include "HeaderFile.h"


/**************************************/
/*           T字形路口识别判断        */
/**************************************/
uint8_t Flag_BlackCount=0;	//标志位区域
uint8_t Allblack_Last=1;	//黑线边沿检测,设为1保证上电不会误触发
uint8_t Allblack_Now=1;
uint8_t Event_Close=0;		//加触发事件双保险(close在switch开始前置1在结束时在置0)
uint8_t Event_Pending=0;
uint8_t Black_Count=0;



/**************************************/
/*           5个按键识别检测          */
/**************************************/
typedef struct
{
	volatile uint8_t Last_Key;
	volatile uint8_t Now_Key;
	volatile uint8_t Flag_Key;
}Key_t;							//定义结构体，定义别名为Key_t。
volatile Key_t Keys[5]={{1,1,0},{1,1,0},{1,1,0},{1,1,0},{1,1,0},};	//定义一个数组来应用结构体成员
uint8_t Key_Read[5]={1,1,1,1,1};



/**************************************/
/*           红外识别检测             */
/**************************************/
volatile uint8_t Last_hongwai=1;
volatile uint8_t Now_hongwai=1;

uint8_t hongwai_Event_Pending=0;
uint8_t hongwai_Event_Close=0;
uint8_t hongwai_Count=0;



/**************************************/
/*            PID循迹                 */
/**************************************/
int16_t PWM_Left_Final=0;	//PID左轮占空比调节
int16_t PWM_Right_Final=0;	//PID右轮占空比调节
float ITSensor_Err=0.0f;
float Kp=18.0f;
float Kd=25.0f;
volatile uint8_t Sensor_Num[7]={0,0,0,0,0,0,0};	//传感器读写状态
const int8_t Sensor_Sum[5]={-16,-13,0,15,18};


/**************************************/
/*          按键触发事件状态          */
/**************************************/
uint8_t Key_GetEvent(void)
{
	uint8_t i;
	uint8_t Event=Key_Event_None;	//无按键按下
	for(i=0;i<5;i++)
	{
		if(Keys[i].Flag_Key!=0)
		{
			Keys[i].Flag_Key=0;
			Event=i+1;
			break;
		}
	}
	return Event;
}


/**************************************/
/*            封装函数部分            */
/**************************************/
uint8_t Black_Num(void)		//返回黑线计次数据
{
	if(Flag_BlackCount==1)
	{
		Event_Pending=1;
		Flag_BlackCount=0;
		if(Event_Close==0)
		{
			Black_Count++;
			if(Black_Count>9)		//计次数从原来的6提高到9次用来兼容第二圈的识别检测
			{
				Black_Count=0;
			}
		}
	}
	return Black_Count;
}

uint8_t hongwai_Num(void)	  //返回红外计次数据
{
	if(Flag_hongwai_Stop==1)
	{
		hongwai_Event_Pending=1;
		Flag_hongwai_Stop=0;
		if(hongwai_Event_Close==0)
		{
			hongwai_Count++;
			if(hongwai_Count>15)	//本代码最多也就13次出发红外，后期可增减
			{
				hongwai_Count=0;
			}
		}
	}
	return hongwai_Count;
}

float Sensor_Error(void)//计算PID的数值
{
	uint8_t i;
	uint8_t Cnt=0;
	float Sum=0.0f;
	
	for(i=0;i<5;i++)
	{
		if(Sensor_Num[i]==1)
		{
			Sum+=Sensor_Sum[i];
			Cnt++;
		}
	}
	if(Cnt==0){return 0;}//检测到全白就先不要管不返回误差值
	if(Cnt>=3){return 0;}//检测到长黑线的时候消除车子剧烈抖动
	
	ITSensor_Err=Sum/(10.0f*(float)Cnt);
	return ITSensor_Err;
}

void Car_Init(void)//小车初始化
{
	PWM_Left(0);
	PWM_Right(0);
	IN1_0();IN2_0();IN3_0();IN4_0();
}

void Car_Stop(void)//小车停止
{
	PWM_Left(0);
	PWM_Right(0);
	IN1_0();IN2_0();IN3_0();IN4_0();
}

void Car_Go(uint8_t Speed_Left,uint8_t Speed_Right)//小车前进
{
	PWM_Left(Speed_Left);
	PWM_Right(Speed_Right);
	IN1_0();IN2_1();IN3_0();IN4_1();
}

void Car_90_Left(uint8_t Speed_Left,uint8_t Speed_Right)//小车直角左转弯
{
	PWM_Left(Speed_Left);
	PWM_Right(Speed_Right);
	IN1_0();IN2_1();IN3_1();IN4_0();
}

void Car_90_Right(uint8_t Speed_Left,uint8_t Speed_Right)//小车直角左转弯
{
	PWM_Left(Speed_Left);
	PWM_Right(Speed_Right);
	IN1_1();IN2_0();IN3_0();IN4_1();
}

void Car_Trace(float Err,uint8_t Speed)//通用循迹
{
	static float Last_Err=0.0f;
	float d=0.0f;
	float Turn=0.0f;
	
	d=Err-Last_Err;
	Last_Err=Err;//刷新上一轮误差值
	
	/*******PID调参数*********/
	Turn=Kp*Err+Kd*d;
	
	if(Err>-0.9f&&Err<0.9f)//再次减小误差，将直道微小偏差带入
	{
		if(Turn>10.0f){Turn=10.0f;}
		else if(Turn<-10.0f)
		{Turn=-10.0f;}
	}
	
	if(Turn>40.0f){Turn=40.0f;}
	if(Turn<-35.0f){Turn=-35.0f;}
	
	PWM_Left_Final=((int16_t)Speed)+((int16_t)Turn);//计算最终数值
	PWM_Right_Final=((int16_t)Speed)-((int16_t)Turn);
	
	if(PWM_Left_Final<0){PWM_Left_Final=0;}	//PWM限幅(由于占空比ARR自动重装值是99对应0~99有100个数字，但是也同但是限制了CCR导致占空比只能最高99%)
	if(PWM_Left_Final>99){PWM_Left_Final=99;}
	if(PWM_Right_Final<0){PWM_Right_Final=0;}
	if(PWM_Right_Final>99){PWM_Right_Final=99;}
	
	Car_Go(((uint8_t)PWM_Left_Final),((uint8_t)PWM_Right_Final));
}



/**************************************/
/*            中断回调函数            */
/**************************************/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	/********TIM6********/
	if(htim->Instance==TIM6)		//定时器6用来进中断读取传感器状态(1ms进一次中断)
	{
		static uint8_t Key_Count_xiaodou=0;
		static uint8_t hongwai_xiaodou_Count=0;
		
		Sensor_Num[0]=Sensor_1;		//获取传感器状态
		Sensor_Num[1]=Sensor_2;
		Sensor_Num[2]=Sensor_3;
		Sensor_Num[3]=Sensor_4;
		Sensor_Num[4]=Sensor_5;
		Sensor_Num[5]=Sensor_6;
		Sensor_Num[6]=Sensor_7;
		
		Key_Read[0]=Key_Ok;			//获取按键状态
		Key_Read[1]=Key_Back;
		Key_Read[2]=Key_Up;
		Key_Read[3]=Key_Down;
		Key_Read[4]=Key_Enter;
		
		Key_Count_xiaodou++;		//软件模拟相应按键读取下降沿从而置相应的标志位
		if(Key_Count_xiaodou>15)
		{
			Key_Count_xiaodou=0;
			for(uint8_t i=0;i<5;i++)
			{
				Keys[i].Last_Key=Keys[i].Now_Key;
				Keys[i].Now_Key=Key_Read[i];
				if((Keys[i].Last_Key==1)&&(Keys[i].Now_Key==0))
				{
					Keys[i].Flag_Key=1;
				}
			}			
		}
		
		if(hongwai==GPIO_PIN_RESET)	 //红外避障模块的软件模拟边沿触发，加上滤波消抖
		{
			if(hongwai_xiaodou_Count<15) {hongwai_xiaodou_Count++;}
		}
		else
		{
			if(hongwai_xiaodou_Count>0)  {hongwai_xiaodou_Count--;}
		}
		Last_hongwai=Now_hongwai;
		if(hongwai_xiaodou_Count==15)    		{Now_hongwai=0;}			//有障碍物
		else if(hongwai_xiaodou_Count==0)		{Now_hongwai=1;}			//无障碍物
		if(Last_hongwai==0&&Now_hongwai==1)		{Flag_hongwai_Run=1;}		//继续运行标志
		if(Last_hongwai==1&&Now_hongwai==0)		{Flag_hongwai_Stop=1;}		//停车不动标志
	}
	
	/********TIM7********/
	if(htim->Instance==TIM7)		//定时器7只用来进中断读取地面长黑线计次设置直角转弯方向（10ms进一次中断）
	{
		Allblack_Last=Allblack_Now;	//刷新边沿状态
		
		if((Sensor_6==GPIO_PIN_SET&&Sensor_1==GPIO_PIN_SET&&Sensor_2==GPIO_PIN_SET)||	//左右直角转弯写成一个长黑线判断后续计次
			(Sensor_4==GPIO_PIN_SET&&Sensor_5==GPIO_PIN_SET&&Sensor_7==GPIO_PIN_SET))
		{
			Allblack_Now=1;
		}
		else{Allblack_Now=0;}
		
		if(Allblack_Last==0&&Allblack_Now==1){Flag_BlackCount=1;}
	}
}
