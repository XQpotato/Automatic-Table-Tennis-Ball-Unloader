#include "HeaderFile.h"

void Car_Trace_Going(void)		//普通循迹
{
	while(1)
	{
		Err=Sensor_Error();
		Car_Trace(Err,55);
	}
}

void Car_A_Going(void)			//A点出发第一圈
{
	while(1)
	{
	  while(Now_hongwai==0){Car_Stop();}
	  
	  Err=Sensor_Error();
	  Black_Cnt=Black_Num(); 
	  if(Event_Close==0&&Event_Pending==1)
	  {
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Right();	break;
				case 2:Case_Black_Left();	break;
				case 3:Case_Black_Left();	break;
				case 4:Case_Black_Right();	break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Stop();	break;	
			}
			Event_Pending=0;
			Event_Close=0;
	  }
	  Car_Trace(Err,55);
	}
}

void Car_D_Going(void)			//D点出发第一圈
{
	while(1)
	{
	  while(Now_hongwai==0){Car_Stop();}

	  Err=Sensor_Error();
	  Black_Cnt=Black_Num(); 
	  if(Event_Close==0&&Event_Pending==1)
	  {
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Left();	break;
				case 2:Case_Black_Right();	break;
				case 3:Case_Black_Right();	break;
				case 4:Case_Black_Left();	break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Stop();	break;
			}
			Event_Pending=0;
			Event_Close=0;
	  }
	  Car_Trace(Err,55);
	}
}

void  Luxian_125_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Stay();	break;
				case 4:Case_hongwai_Stay();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Go();	break;
				case 7:Case_hongwai_Go();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_Stay();	break;
				case 10:Case_hongwai_Go();	break;
				case 11:Case_hongwai_PutBull();break;
			}	
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Right();	break;
				case 3:Case_Black_Right();	break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Go();		break;
				case 7:Case_Black_Right();	break;
				case 8:Case_Black_Right();	break;
				case 9:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}
}

void  Luxian_135_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Stay();	break;
				case 4:Case_hongwai_Go();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Stay();	break;
				case 7:Case_hongwai_Stay();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_PutBull();	break;
			}	
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Right();	break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}	
}

void  Luxian_245_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Stay();	break;
				case 3:Case_hongwai_Go();	break;
				case 4:Case_hongwai_Stay();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Go();	break;
				case 7:Case_hongwai_Stay();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_PutBull();	break;
			}	
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Right();	break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}		
}

void  Luxian_345_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Stay();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Stay();	break;
				case 4:Case_hongwai_Go();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Stay();	break;
				case 7:Case_hongwai_Go();	break;
				case 8:Case_hongwai_PutBull();	break;
			}	
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Right();	break;
				case 2:Case_Black_Right();	break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Right();	break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}		
}

void  Luxian_126_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Stay();	break;
				case 4:Case_hongwai_Go();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Go();	break;
				case 7:Case_hongwai_Stay();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_Stay();	break;
				case 10:Case_hongwai_Go();	break;
				case 11:Case_hongwai_Go();	break;
				case 12:Case_hongwai_Go();	break;
				case 13:Case_hongwai_PutBull();break;
			}
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Right();	break;
				case 8:Case_Black_Go();		break;
				case 9:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}	
}

void  Luxian_136_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Stay();	break;
				case 4:Case_hongwai_Go();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Stay();	break;
				case 7:Case_hongwai_Go();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_Stay();	break;
				case 10:Case_hongwai_Go();	break;
				case 11:Case_hongwai_Go();	break;
				case 12:Case_hongwai_Go();	break;
				case 13:Case_hongwai_PutBull();break;			
			}
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Right();	break;
				case 8:Case_Black_Go();		break;
				case 9:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}
}

void  Luxian_246_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Go();	break;
				case 2:Case_hongwai_Stay();	break;
				case 3:Case_hongwai_Go();	break;
				case 4:Case_hongwai_Stay();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Go();	break;
				case 7:Case_hongwai_Go();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_Stay();	break;
				case 10:Case_hongwai_Go();	break;
				case 11:Case_hongwai_Go();	break;
				case 12:Case_hongwai_Go();	break;
				case 13:Case_hongwai_PutBull();break;			
			}
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Right();	break;
				case 8:Case_Black_Go();		break;
				case 9:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}	
}

void  Luxian_346_Going(void)
{
	while(1)
	{
		Err=Sensor_Error();
		Black_Cnt=Black_Num();
		hongwai_Cnt=hongwai_Num();
		if(hongwai_Event_Close==0&&hongwai_Event_Pending==1)
		{
			hongwai_Event_Close=1;
			switch(hongwai_Cnt)
			{
				case 1:Case_hongwai_Stay();	break;
				case 2:Case_hongwai_Go();	break;
				case 3:Case_hongwai_Go();	break;
				case 4:Case_hongwai_Stay();	break;
				case 5:Case_hongwai_Go();	break;
				case 6:Case_hongwai_Go();	break;
				case 7:Case_hongwai_Go();	break;
				case 8:Case_hongwai_Go();	break;
				case 9:Case_hongwai_Stay();	break;
				case 10:Case_hongwai_Go();	break;
				case 11:Case_hongwai_Go();	break;
				case 12:Case_hongwai_Go();	break;
				case 13:Case_hongwai_PutBull();	break;			
			}
			hongwai_Event_Close=0;
			hongwai_Event_Pending=0;
		}
		if(Event_Close==0&&Event_Pending==1)
		{
			Event_Close=1;
			switch(Black_Cnt)
			{
				case 1:Case_Black_Go();		break;
				case 2:Case_Black_Go();		break;
				case 3:Case_Black_Go();		break;
				case 4:Case_Black_Go();		break;
				case 5:Case_Black_Go();		break;
				case 6:Case_Black_Right();	break;
				case 7:Case_Black_Right();	break;
				case 8:Case_Black_Go();		break;
				case 9:Case_Black_Go();		break;
			}
			Event_Pending=0;
			Event_Close=0;
		}
	Car_Trace(Err,55);
	}	
}
