#include "features.h"


/*******************************************
电机初始化
**********************************************/
void MOTO::Begin(uint8_t Addr)
{
	addr=Addr;
	run_state=STOP;
	ChackFlag=NOCHACK;
}

/**********************常规步进电机控制************************************/
/*******************************************************
**电机运动方向初始化
**
*******************************************************/
void MOTO::Dir_Out(uint8_t Dir)
{
	if(Dir == CW)//正转
	{
		switch(addr)
		{
			case MOTOCZ:       //电机1方向 叉子电机
				{
					DIR12(0);       
					break;
				}
			case MOTOYP:      //电机2方向 压片电机
				{
					DIR11(0);     
					break;
				}
			case MOTOXP:       //电机3方向 吸片电机
				{
					DIR10(0);       
					break;
				}
			case MOTOTP:      //电机4方向 推片电机
				{
					DIR9(0);      
					break;
				}
			case MOTOCar:       //电机5方向 小车电机
				{
					DIR8(0);    
					break;
				}
				case MOTOJG:      //电机6方向 进缸电机
				{
					DIR7(0);      
					break;
				}
			case MOTOSJ:       //电机7方向 升降电机
				{
					DIR6(1);      
					break;
				}
			case MOTOCG:      //电机8方向
				{
					DIR5(0);      
					break;
				}
			case MOTOZSB:       //电机9方向
				{
					DIR4(0);       
					break;
				}
//			case MOT09:      //电机10方向
//				{
//					DIR3(0);     
//					break;
//				}
			case MOT10:       //电机11方向
				{
					DIR2(0);;       
					break;
				}
			case MOT11:      //电机12方向
				{
					DIR1(0);   
					break;
				}
			default:break;
		}
	}
	else//反转
	{
		switch(addr)
		{
			case MOTOCZ:       //电机1方向 叉子电机
				{
					DIR12(1);       
					break;
				}
			case MOTOYP:      //电机2方向 压片电机
				{
					DIR11(1);     
					break;
				}
			case MOTOXP:       //电机3方向 吸片电机
				{
					DIR10(1);       
					break;
				}
			case MOTOTP:      //电机4方向 推片电机
				{
					DIR9(1);      
					break;
				}
			case MOTOCar:       //电机5方向 小车电机
				{
					DIR8(1);    
					break;
				}
				case MOTOJG:      //电机6方向 进缸电机
				{
					DIR7(1);      
					break;
				}
			case MOTOSJ:       //电机7方向  升降电机
				{
					DIR6(0);      
					break;
				}
			case MOTOCG:      //电机8方向
				{
					DIR5(1);      
					break;
				}
			case MOTOZSB:       //电机9方向
				{
					DIR4(1);       
					break;
				}
//			case MOT09:      //电机10方向
//				{
//					DIR3(1);     
//					break;
//				}
			case MOT10:       //电机11方向
				{
					DIR2(1);;       
					break;
				}
			case MOT11:      //电机12方向
				{
					DIR1(1);   
					break;
				}
			default:break;
		}
	}
}

/*******************************************************
**电机运动脉冲控制
**
*******************************************************/
void MOTO::Pul_Toggle(void)
{
	switch(addr)
		{
			case MOTOCZ:    //电机1脉冲  叉子电机
				{
					PUL12;    
					break;
				}
			case MOTOYP:    //电机2脉冲 压片电机
				{
					PUL11;     
					break;
				} 
			case MOTOXP:    //电机3脉冲 吸片电机 
				{
					PUL10;    
					break;
				}
			case MOTOTP:    //电机4脉冲 推片电机
				{
					PUL9;     
					break;
				} 
			case MOTOCar:    //电机5脉冲 小车电机
				{
					PUL8;    
					break;
				}
			case MOTOJG:    //电机6脉冲 进缸电机
				{
					PUL7;    
					break;
				}
			case MOTOSJ:    //电机7脉冲 升降电机
				{
					PUL6;   
					break;
				}
			case MOTOCG:    //电机8脉冲
				{
					PUL5;     
					break;
				} 
			case MOTOZSB:    //电机9脉冲
				{
					PUL4;    
					break;
				}
//			case MOT09:    //电机10脉冲
//				{
//					PUL3;     
//					break;
//				} 
			case MOT10:    //电机11脉冲
				{
					PUL2;    
					break;
				}
			case MOT11:    //电机12脉冲
				{
					PUL1;     
					break;
				} 
			default:break;
	 }	
}

/*******************************************************
**电机速度初始化
**初始化电机 速度上下限
*******************************************************/
uint8_t MOTO::Speed(uint16_t Min,uint16_t Max)
{	
	if(Min > Max)
	{
		return MERR;//防止溢出
	}
	mindelay = Min;
	maxdelay = Max;
	return MOOK;
}
/*******************************************************
**电机复位信号读取
**
*******************************************************/
uint8_t MOTO::Rst_Read(void)
{
	switch(addr)
		{
			case MOTOCZ:    //叉子电机1复位信号
			{
				return CHAZI_MOT_RET?1:0;       
			}
			case MOTOYP:    //压片电机2复位信号
			{
				return YP_MOT_RET?1:0;       
			}
			case MOTOXP:    //吸片电机3复位信号
			{
				return XP_MOT_RET?1:0;       
			}
			case MOTOTP:    //推片电机4复位信号
			{
				return TP_MOT_RET?1:0;       
			}
			case MOTOCar:    //小车电机5复位信号
			{
				return CAR_MOT_RET?1:0;       
			}
			case MOTOJG:    //进缸电机6复位信号
			{
				return JINGANG_IN?1:0;       
			}
			case MOTOSJ:    //升降电机7复位信号
			{
				return SJ_MOT_RET?1:0;       
			}
			case MOTOCG:    //电机8复位信号
			{
				return CHUGANG_IN?1:0;        
			}
			case MOTOZSB:    //电机9复位信号
			{
				return ZSB_MOT_RET?0:1;
			}
//			case MOT09:    //电机10复位信号
//			{
//				return 1;       
//			}
			case MOT10:    //电机11复位信号
			{
				return 1;       
			}
			case MOT11:    //电机12复位信号
			{
				return 1;       
			}
			default: return 0;
		}		
}

/*******************************************************
**电机终点限位信号读取
**
*******************************************************/
uint8_t MOTO::End_Read(void)
{
	switch(addr)
		{
			case MOTOYP:         //压片终点检测
			{
				return BOLI_IN?1:0;
				break;
			}
			case MOTOCar:        //小车终点检测
			{ 
				return CAR_MOT_END?1:0;
				break;
			}
			case MOTOTP:        //推片终点检测
			{
				return BDP_END?1:0;
				break;
			}
			default:break;	
		}		
}

/*******************************************************
**电机运动参数设置
**初始化电机
*******************************************************/
void MOTO::Ctrl_Set(int32_t step,uint16_t speed,uint8_t Decel)
{
	mode=START;
	run_state = STOP;//静止状态
	numjs = 0;
	onectrl = 0;
	step_midA = 0;
	step_midB = 0;
	step_rest = 0;//清零
	step_delay = maxdelay;//最慢速度	初始速度
	new_delay = maxdelay;//最慢速度	初始速度
	decel=Decel;
	step_count = 0;//清零
//	now_position = 0;//清零	
	if(step > 0){
		allstep = step;//总步数		
		dir = CW;//正向	
		Dir_Out(CW);
	}else{
		allstep = -step;//总步数
		dir = CCW;//反向		
		Dir_Out(CCW);	
	}
	old_positon = now_position;
	old_code = Get_Code();
	if(old_code > 0xFF00)
	{
		old_code = 0;
	}
	
	accel_count = 0;//清零
	decel_start = 0;//清零	
	
	if(speed>maxdelay)
	minspeed=maxdelay;
	else if(speed < 1)//限制最快速度
	{
		minspeed = 1;
	}
	else
	{
		minspeed = speed;//设定速度
	}
	
	allstepOld = allstep;//赋值	
	mid_step = allstep/2;//记录中间步数
	if(allstep == 1)//只有一步
	{
		run_state = DECEL;//减速
	}
	else
	{
		if(decel <= 2)
		{
			decel_start = allstep / 2;
		}
		else
		{
			decel_start = allstep/decel;//先设定1/2步数时开始减速
		}
		run_state = ACCEL;//加速
	}	
}

/*******************************************************
**电机速度计算函数
**初始化电机
*******************************************************/
void MOTO::mSpeed_Ctrl(void)
{	
	switch(run_state)
	{
		case ACCEL://加速
		{
			if(dir == CW)
			{//正转
				now_position++;//绝对位置
			} 
			else
			{
				if(now_position > 0)
				 {
						now_position--;
				 }//减计数
			}
			accel_count++;//加速的步数
			step_count++;//计数步数增加
			Pul_Toggle();//反转脉冲电平	

			step_delay = new_delay;//记录上一次的速度
			step_midA = (step_delay * 2) + step_rest;
			step_midB = (accel_count * 4) + 1;
			new_delay = step_delay - step_midA / step_midB;
			step_rest = step_midA % step_midB;	 

			
			if(step_count >= mid_step)//走了一半了
			{//这种情况是没有到达设定的最大速度就开始减速度(没有匀速,直接跳到减速段)
					run_state   = DECEL;//直接减速
			}
			else //没有到达减速的点，判断当前速度
			{
				if(new_delay <= minspeed)//已经到达了最大速度 但是运行到这里，说明还没到减速的点，后面应该匀速
				{
						step_delay = minspeed;//记录上一次的速度
						decel_start = allstep - accel_count;//计算出必须减速的点
						step_rest = 0;//清空中间变量供减速时使用
						run_state = RUN;//转运行态							
				}
				else if(step_count >= decel_start)//大于设置的应该匀速的步数
				{
						step_delay = new_delay;//记录上一次的速度
						decel_start = allstep - accel_count;//计算出必须减速的点
						step_rest = 0;//清空中间变量供减速时使用
						run_state = RUN;//转运行态	
				}
			}				
			break;
		}
		case RUN://匀速
		{
			if(dir == CW)
			{//正转
				now_position++;//绝对位置
			} 
			else
			{
				if(now_position > 0)
				 {
					 now_position--;
				 }//减计数
			}
			step_count++;//计数步数增加
			Pul_Toggle();//反转脉冲电平	
			
			if(step_count >= decel_start)//匀速
				{
				  run_state = DECEL;
				}//转减速
			break;
		}
		case DECEL://减速
		{
			if(dir == CW)
			{//正转
				now_position++;//绝对位置
			} 
			else
			{
				if(now_position > 0)
				 {
						now_position--;
				 }//减计数
			}
			step_count++;//计数步数增加
			Pul_Toggle();//反转脉冲电平	
			if(accel_count > 0)
				{
					accel_count--;
			  }
      else 
       {
         accel_count = 0;
			 }
			step_delay = new_delay;//记录上一次的速度
			step_midA = (step_delay * 2) + step_rest;
			step_midB = (accel_count * 4) + 1;
			new_delay = step_delay +  step_midA / step_midB;
			step_rest = step_midA % step_midB;

			if(step_count > allstep)//停止
			{
				step_rest = 0;//清零
				accel_count = 0;//清零
				decel_start = 0;//清零	
				run_state = STOP;
			}
			else//没有到达总步数
			{
				if(accel_count == 0)//减速步数已经完成，但是总步数没有完成
				{
					accel_count = 1;//重新赋值为1
          //这样如果还有下一次调用的话，new_step_delay保存原来的值不变，即按原来的速度继续运行
				}				
			}	
			break;
		}		
		default: break;
	}
	if(mode==START)
	{	
		if(dir == CCW)//反转    无论什么时候都得检测
			{
				 if(!Rst_Read())          //检测限位信号
				 {
						run_state = STOP;//停止
						Set_Position(0);     //检测到复位信号位置清零
						Set_Code(0);         //编码器清零			
				 }			
			}
		else//正转   可以根据是否检测限位信号
			{
				if(ChackFlag==CHACK)   //需要检测  
				{
					if(!End_Read())//检测限位信号
					{
						run_state = STOP;//停止
					}	
				}
			}	
	}	
	else 
	{
		if(run_state != STOP)
		{
			run_state = STOP;//停止
		}	
	}
	
}

/*******************************************************
**电机暂停处理函数
**
*******************************************************/
void MOTO::Moto_Pause(uint16_t setstep)
{
	if(run_state != STOP)
	{
		allstepOld = allstep;	
		if(run_state != DECEL)//不是减速状态
		{	
			accel_count = ((step_count + setstep)>allstep)?(allstep - step_count):setstep;
			step_rest = 0;
			allstep = ((step_count + setstep)>allstep)?allstep:(step_count + setstep);//
			run_state = DECEL;//减速
		}
		else//减速状态
		{
			accel_count = 0;
			step_rest = 0;
			run_state = STOP;//停止
		}
	}
	else
	{
		allstepOld = step_count;
	}
}

/*******************************************************
**定时器中断调用函数
**
*******************************************************/
void MOTO::Ctrl_Callback(void)
{
	if(run_state != STOP)//不是停止状态
	{
		if(onectrl != 0x55)//完成一个脉冲
		{
			numjs++;
			if(numjs > step_delay)
			{
				mSpeed_Ctrl();//计算下一次速度值
				numjs = 0;//清空
				onectrl = 0x55;
			}
		}
		else
		{
			numjs++;
			if(numjs > step_delay)
			{		
				Pul_Toggle();//反转脉冲电平				
				numjs = 0;//清空
				onectrl = 0x00;
			}				
		}
	}	
}

uint8_t MOTO::Get_States(void)//获取当前电机运动状态
{
	if(run_state != STOP)   //包括加速  减速  运行  
	{
		return 1;
	}
	return 0;
}
void MOTO::Set_States(uint8_t state)
{
	run_state = state;
}

uint16_t MOTO::Get_Position(void)//获取当前步数
{
	return now_position;
}

void MOTO::Set_Position(uint32_t pos)//设定当前位置
{
	now_position = pos;
}

void MOTO::Set_Code(uint16_t Code)//设置编码
{
	switch(addr)
	{
//		case MOTOCG:               //
//		{
//			TIM3->CNT=Code; 
//			break;
//		}
		// case MOT08:             //
		// {
		// 	TIM4->CNT=Code;   
		// 	break;
		// }
		default:break;
	}
}

uint16_t MOTO::Get_Code(void)//读取编码器值
{
	switch(addr)
	{
//		case MOTOCG:               
//		{
//      return (TIM3->CNT>30000)?0:TIM3->CNT;	
//		}
		// case MOT08:             
		// {
		// 	return (TIM4->CNT>30000)?0:TIM4->CNT;
		// }
		default:return 0;
	}
}

uint8_t MOTO::Get_State(void)//获取当前电机运行状态
{
	return run_state;
}

int32_t MOTO::Get_LeftSteps(void)//获取剩余步数
{
		if(dir == CW)
		{
			return allstepOld - step_count;
		}
		return step_count - allstepOld;
}

void MOTO::SetCodeDiv(u16 CodeDiv)//设置编码器细分
{
	codediv=CodeDiv;
}

uint8_t MOTO::ErrCode(void)//判断是否阻转
{
	uint16_t PulRead;
	uint16_t CodeRead;
	if(Get_States())
	{
		PulRead=Get_Position();
		CodeRead=Get_Code();
		if((now_position > (CodeRead +300))||(now_position > (PulRead + 300)))
		{
			run_state=STOP;//停止
			return 1;
		}
	}
	return 0;	
}



/*********************自定义电机板电机控制通讯协议**********************************/
void MOTO::ControlMot(u8 dir,u16 step,u16 speed,u8 decel)
{
	uint8_t DataTemp[8];
	DataTemp[0]=CONTROL_CMD;
	DataTemp[1]=addr;
	DataTemp[2]=dir;
	DataTemp[3]=(step>>8)&0xFF;
	DataTemp[4]=step&0xFF;
	DataTemp[5]=speed;
	DataTemp[6]=decel;
}
/*cmd:0x3F  
*ADD:电机地址
*/
void MOTO::ControlMotRst(u16 step,u16 speed,u8 decel)
{
	uint8_t DataTemp[8];
	DataTemp[0]=RESET_SET;
	DataTemp[1]=addr;
	DataTemp[2]=(step>>8)&0xFF;
	DataTemp[3]=step&0xFF;
	DataTemp[4]=speed;
	DataTemp[5]=decel;
}

void MOTO::SetCmd(u8 cmd)//询问从板电机位置 编码 运动状态 限位检测
{
   uint8_t DataTemp[8];
   DataTemp[0]=cmd;
   DataTemp[1]=addr;
}

void MOTO::SetCmd(u8 cmd,u8 data)
{ 
   uint8_t DataTemp[8];
   DataTemp[0]=cmd;
	 DataTemp[1]=addr;
   DataTemp[2]=data;
}

void MOTO::SetCmd(u8 cmd,u16 data)
{ 
	uint8_t DataTemp[8];
	DataTemp[0]=cmd;
	DataTemp[1]=addr;
	DataTemp[2]=(data>>8)&0xFF;
	DataTemp[3]=data&0xFF;
}

//设置电机方向步数速度加速比 SucFlag=1才设置成功不然重新发送
void MOTO::SetMot(s32 step,u16 speed,u8 decel)
{
	if(step>0)
	{
		Dir=1;		
	}
	else
	{
		Dir=0;
		step=-step;
	}
	switch(SetMotFlag)
	{
		case 0:
		{
            ControlMot(Dir,step,speed,decel);
			SetMotFlag=1;
			SetMotSucFlag=0;
			Rx_SucFlag=0;
			Rst=1;
			break;
		}
		case 1:
		{
			if(!SetMotSucFlag)        //电机设置接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							MyError.SETCODE=1;//报警设置编码错误
							My_BEEP.Blink(10,28,2);
							SuspendFlag=1;//需要电机暂停
//							SetCmd(ALL_SUSPEND);			
						}
					}
				}
			else 
				{
					SetMotFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}
//设置电机方向步数速度加速比 SucFlag=1才设置成功不然重新发送
void MOTO::SetMotRst(s32 step,u16 speed,u8 decel)
{
	switch(SetMotRstFlag)
	{
		case 0:
		{
      ControlMotRst(step,speed,decel);
			SetMotRstFlag=1;
			SetMotRstSucFlag=0;
			Rx_SucFlag=0;
			Rst=1;
			break;
		}
		case 1:
		{
//			if(!SetMotRstSucFlag)        //电机设置接收成功
//				{	
//					Count_COM++;
//					if(Count_COM>1000)//计时1000重新发送
//					{	
//						Count_COM=0;
//						SetMotRstFlag=0;
//						Count_COM1++; 				
//						if(Count_COM1>10)//发送10次不成功报警
//						{
//							Count_COM1=0;
//							MyError.SETCODE=1;//报警设置编码错误
//							My_BEEP.Blink(10,28,2);
//							SuspendFlag=1;//需要电机暂停
//							SetCmd(ALL_SUSPEND);			
//						}
//					}
//				}
//			else 
//				{
					SetMotRstFlag=0;
					Count_COM=0;
					Count_COM1=0;	
//				}
			break;
		}	
		default:break;	
	}
}
/**********************
查询电机复位状态
*****************************/
void MOTO::AskRstStatas(void)
{
 switch(AskRstStatasFlag)
 {
  case 0:
	{
//		SetCmd(RSTSTATE_CMD);
		AskRstStatasFlag=1;
		AskRstStaSucFlag=0;
		Rx_SucFlag=0;
		State=MOOK;
		break;
	} 
  case 1:
	{
    if(!AskRstStaSucFlag)
    {  
     Count_COM++;
     if(Count_COM>9000)//计时100重新发送
     { 
      Count_COM=0;
      AskRstStatasFlag=0;
      Count_COM1++;     
      if(Count_COM1>10)//发送10次不成功报警
      {
       Count_COM1=0;
//       MyError.GETRST=1;//报警设置编码错误此处需加屏幕显示报警信息
//       My_BEEP.Blink(10,28,2);
//       SuspendFlag=1;//需要电机暂停
//       SetCmd(ALL_SUSPEND);  
      }
     }
    }
		else 
			{
			 AskRstStatasFlag=0;
			 Count_COM=0;
			 Count_COM1=0; 
			}
    break;		
	}
  default:break; 
 }
}
//查询编码
void MOTO::AskCode(void)
{
	switch(AskCodeFlag)
	{
		case 0:
		{
//			SetCmd(CODE_CMD);
			AskCodeFlag=1;
			AskCodeSucFlag=0; 
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!AskCodeSucFlag)
				{
					Count_COM++;
					if(Count_COM>9000)//计时100重新发送
					{	
						Count_COM=0;
						AskCodeFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							MyError.SETDIV=1;//报警设置编码错误此处需加屏幕显示报警信息
							My_BEEP.Blink(10,28,2);
							SuspendFlag=1;//需要电机暂停
//							SetCmd(ALL_SUSPEND);		
						}
					}
				}
			else 
				{
					AskCodeFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}
		default:break;	
	}
}
/**********************
查询电机状态
*****************************/
void MOTO::AskStatas(void)
{
 switch(AskStatasFlag)
 {
  case 0:
	{
//		SetCmd(STATE_CMD);
		AskStatasFlag=1;
		AskStaSucFlag=0;
		Rx_SucFlag=0;
		State=MOOK;
		break;
	} 
  case 1:
	{
    if(!AskStaSucFlag)
    {  
     Count_COM++;
     if(Count_COM>9000)//计时100重新发送
     { 
      Count_COM=0;
      AskStatasFlag=0;
      Count_COM1++;     
      if(Count_COM1>10)//发送10次不成功报警
      {
       Count_COM1=0;
       MyError.GETRST=1;//报警设置编码错误此处需加屏幕显示报警信息
       My_BEEP.Blink(10,28,2);
       SuspendFlag=1;//需要电机暂停
//       SetCmd(ALL_SUSPEND);  
      }
     }
    }
		else 
			{
			 AskStatasFlag=0;
			 Count_COM=0;
			 Count_COM1=0; 
			}
    break;		
	}
  default:break; 
 }
}
/**********************
查询限位
*****************************/
void MOTO::AskRst(void)//查询复位状态
{
 switch(AskRstFlag)
 {
  case 0:
	{
//		SetCmd(RST_CMD);
		AskRstFlag=1;
		AskRstSucFlag=0;
		Rx_SucFlag=0;
		break;
	}
  case 1:
	{
		if(!AskRstSucFlag)
    {
     Count_COM++;
     if(Count_COM>9000)//计时100重新发送
     { 
      Count_COM=0;
      AskRstFlag=0;
      Count_COM1++;     
      if(Count_COM1>10)//发送10次不成功报警
      {
       Count_COM1=0;
       MyError.GETRST=1;//报警设置编码错误此处需加屏幕显示报警信息
       My_BEEP.Blink(10,28,2);
       SuspendFlag=1;//需要电机暂停
//       SetCmd(ALL_SUSPEND);  
      }
     }
    }
   else 
    {
     AskRstFlag=0;
     Count_COM=0;
     Count_COM1=0; 
    }
   break;
	}
  default:break; 
 }
}
//设置code SucFlag=1才设置成功不然重新发送
void MOTO::SetCode(u8 num)
{
	switch(SetCodeFlag)
	{
		case 0:
		{
//			SetCmd(CODE_SET,num);
			SetCodeFlag=1;
			Rx_SucFlag=0;
			SetCodeSucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetCodeSucFlag)
				{
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetCodeFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							MyError.SETCODE=1;//报警设置编码错误
							My_BEEP.Blink(10,28,2);
							SuspendFlag=1;//需要电机暂停
//							SetCmd(ALL_SUSPEND);		
						}
					}
				}
			else 
				{
					SetCodeFlag=0;
					Count_COM=0;
					Count_COM1=0;				
				}
			break;
		}	
		default:break;	
	}
}
//查询位置
void MOTO::AskPosition(void)
{
	switch(AskPFlag)
	{
		case 0:
		{
			SetCmd(POSITION_CMD);
			AskPFlag=1;
			AskPSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!AskPSucFlag)
				{
					Count_COM++;
					if(Count_COM>9000)//计时100重新发送
					{	
						Count_COM=0;
						AskPFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							MyError.SETDIV=1;//报警设置编码错误此处需加屏幕显示报警信息
							My_BEEP.Blink(10,28,2);
							SuspendFlag=1;//需要电机暂停
//							AskMotAll(ALL_SUSPEND);
						}
					}
				}
			else 
				{
					AskPFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}
		default:break;
	}
}
//设置输出口
void MOTO::SetOut(u8 out)
{
	switch(SetOutFlag)
	{
		case 0:
		{
			SetCmd(SETOUT_CMD,out);
			SetOutFlag=1;
			SetOutSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetOutSucFlag)
				{
					Count_COM++;
					if(Count_COM>9000)//计时100重新发送
					{	
						Count_COM=0;
						SetOutFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							MyError.SETDIV=1;//报警设置编码错误此处需加屏幕显示报警信息
							My_BEEP.Blink(10,28,2);
						}
					}
				}
			else 
				{
					SetOutFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}
		default:break;
	}
}
void MOTO::SetEndCheck(u8 check)//设置是否检测终点限位信号
{
  ChackFlag=check;
}

void MOTO::SetRstCheck(u8 check)//设置是否检测复位限位信号
{
  ChackRstFlag=check;
}
/**********************基于CANOPEN相关电机总线控制********************************/
/*********************************
发送部分
**************************************/
/* 
**命令字：0x40
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::ASkState40(u16 Reg,u8 index,u16 Sta)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x40;               //监控状态命令字
	DataTemp[1]=Reg&0xFF;           //索引
	DataTemp[2]=(Reg>>8)&0xFF;
	DataTemp[3]=index;               //子索引
	DataTemp[4]=Sta&0xFF;
	DataTemp[5]=(Sta>>8)&0xFF;
	DataTemp[6]=0x00;
	DataTemp[7]=0x00;
	MyRcan1.Send(addr+1525,DataTemp);
	for(uint16_t i=0;i<3000;i++);
}

/*  
**命令字：0x23   4字节有效
**索引607A     总脉冲数  目标位置
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::MotoPulV(int32_t Data)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x23;               //命令字0x2B   两个字节有效
	DataTemp[1]=0x7A;               //索引   607A
	DataTemp[2]=0x60;
	DataTemp[3]=0x00;               //子索引  0x00
	DataTemp[4]=Data&0xFF;          //数据区域
	DataTemp[5]=(Data>>8)&0xFF;
	DataTemp[6]=(Data>>16)&0xFF;
	DataTemp[7]=(Data>>24)&0xFF;
	MyRcan1.Send(addr+1525,DataTemp);
}

/*  
**命令字：0x23   4字节有效
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::SetRegiste23(u16 Reg,u8 index,u32 Data)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x23;               //命令字0x2B   两个字节有效
	DataTemp[1]=Reg&0xFF;           //索引
	DataTemp[2]=(Reg>>8)&0xFF;
	DataTemp[3]=index;               //子索引         01
	DataTemp[4]=Data&0xFF;          //数据区域
	DataTemp[5]=(Data>>8)&0xFF;
	DataTemp[6]=(Data>>16)&0xFF;
	DataTemp[7]=(Data>>24)&0xFF;
	MyRcan1.Send(addr+1525,DataTemp);
}
/*  
**命令字：0x2B   2字节有效
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::SetRegiste2B(u16 Reg,u8 index,u16 Data)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x2B;               //命令字0x2B   两个字节有效
	DataTemp[1]=Reg&0xFF;           //索引
	DataTemp[2]=(Reg>>8)&0xFF;
	DataTemp[3]=index;               //子索引
	DataTemp[4]=Data&0xFF;          //数据区域
	DataTemp[5]=(Data>>8)&0xFF;
	DataTemp[6]=0x00;
	DataTemp[7]=0x00;
	MyRcan1.Send(addr+1525,DataTemp);
}
/*  
**命令字：0x27   3字节有效
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::SetRegiste27(u16 Reg,u8 index,u32 Data)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x27;               //命令字0x2B   两个字节有效
	DataTemp[1]=Reg&0xFF;           //索引
	DataTemp[2]=(Reg>>8)&0xFF;
	DataTemp[3]=index;               //子索引
	DataTemp[4]=Data&0xFF;           //数据区域
	DataTemp[5]=(Data>>8)&0xFF;
	DataTemp[6]=(Data>>16)&0xFF;
	DataTemp[7]=0x00;
	MyRcan1.Send(addr+1525,DataTemp);
}
/*
**命令字：0x2F   1字节有效
**X轴addr-13----对应ID0x601
**Y轴addr-14----对应ID0x602
**Z轴addr-15----对应ID0x603
*/
void MOTO::SetRegiste2F(u16 Reg,u8 index,u8 Data)
{
	uint8_t DataTemp[8];
	DataTemp[0]=0x2F;               //命令字0x2F  一个字节有效
	DataTemp[1]=Reg&0xFF;           //索引
	DataTemp[2]=(Reg>>8)&0xFF;
	DataTemp[3]=index;               //子索引
	DataTemp[4]=Data;               //数据区域
	DataTemp[5]=0x00;
	DataTemp[6]=0x00;
	DataTemp[7]=0x00;
	MyRcan1.Send(addr+1525,DataTemp);
}

//设置电机运动速度 SucFlag=1才设置成功不然重新发送
//Reg:索引
//inde:子索引
//speed:速度
void MOTO::SetMotSpeed(u16 Reg, u8 inde, u32 speed)
{
    switch (SetMotSpeedFlag)
    {
    case 0:
    {
        SetRegiste23(RunAcc, inde, 100000);	// 加速度
        SetRegiste23(RunDec, inde, 100000);	// 减速度
        SetRegiste23(RunQStop, inde, 50000);	// 急停减速度
        SetRegiste23(Reg, inde, speed); // 速度
        
        SetMotSpeedFlag=1;
        SetMotSpeedSucFlag=0;
        Rx_SucFlag=0;
        break;
    }
    case 1:
    {
        if (!SetMotSpeedSucFlag)
        {
            Count_COM++;
            if (Count_COM > 9000)       /* 超时重发 */
            {
                Count_COM = 0;
                SetMotSpeedFlag = 0;
                Count_COM1++;
                if (Count_COM1 > 10)    /* 10 次不成功报警 */
                {
                    Count_COM1 = 0;
                    My_BEEP.Blink(10, 28, 2);
                }
            }
        }
        else
        {
            SetMotSpeedFlag = 0;
            Count_COM = 0;
            Count_COM1 = 0;
        }
        break;
    }
    default:
        break;
    }
}
//设置电机运动模式 SucFlag=1才设置成功不然重新发送
//Reg:索引     0x6060  0x6098
//inde:子索引  0x00
//mod:运动模式 0未定义  1位置模式  3速度模式  6回原点模式
void MOTO::SetMotMod(u16 Reg,u8 inde,u8 mod)
{
	switch(SetMotModeFlag)
	{
		case 0:
		{
            SetRegiste2F(Reg,inde,mod);
			SetMotModeFlag=1;
			SetMotModeSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMotModeSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotModeFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							My_BEEP.Blink(10,28,2);			
						}
					}
				}
			else 
				{
					SetMotModeFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}
//设置电机运动距离 SucFlag=1才设置成功不然重新发送
//Reg:索引     0x607A  目标位置  总脉冲数
//inde:子索引  0x00
//pul:脉冲数量 
void MOTO::SetMotRPul(u16 Reg,u8 inde,u32 pul)
{
	switch(SetMotRPulFlag)
	{
		case 0:
		{
            SetRegiste23(Reg,inde,pul);
			SetMotRPulFlag=1;
			SetMotRPulSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMotRPulSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotRPulFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							My_BEEP.Blink(10,28,2);			
						}
					}
				}
			else 
				{
					SetMotRPulFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}
//设置电机运动方向 SucFlag=1才设置成功不然重新发送
//Reg:索引     0x2005  研控电机是电机转动方向   立三电机是一些输出功能这块有出入
//inde:子索引  0x00
//Dir:运动方向 0默认  1反方向
void MOTO::SetMotDir(u16 Reg,u8 inde,u16 Dir)
{
	switch(SetMotDirFlag)
	{
		case 0:
		{
            SetRegiste2B(Reg,inde,Dir);
			SetMotDirFlag=1;
			SetMotDirSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMotDirSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotDirFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							My_BEEP.Blink(10,28,2);			
						}
					}
				}
			else 
				{
					SetMotDirFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}
//设置电机运动使能失能 SucFlag=1才设置成功不然重新发送
//Reg:索引     0x6040 研控电机和立三电机都是控制字  2030
//inde:子索引  0x00
//En:使能失能  
void MOTO::SetMotEN(u16 Reg,u8 inde,u16 En)
{
	switch(SetMotEnFlag)
	{
		case 0:
		{
            SetRegiste2B(Reg,inde,En);
			SetMotEnFlag=1;
			SetMotEnSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMotEnSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotEnFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							My_BEEP.Blink(10,28,2);			
						}
					}
				}
			else 
				{
					SetMotEnFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}
//设置电机端子功能 SucFlag=1才设置成功不然重新发送
//Reg:索引     0x2030  立三电机没有2030这个索引  研控电机是控制字
//inde:子索引  0x01
//DZ:端子命令  
void MOTO::SetMotDZ(u16 Reg,u8 inde,u16 DZ)
{
	switch(SetMotDzFlag)
	{
		case 0:
		{
            SetRegiste2B(Reg,inde,DZ);
			SetMotDzFlag=1;
			SetMotDzSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMotDzSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>9000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMotDzFlag=0;
						Count_COM1++; 				
						if(Count_COM1>10)//发送10次不成功报警
						{
							Count_COM1=0;
							My_BEEP.Blink(10,28,2);			
						}
					}
				}
			else 
				{
					SetMotDzFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}

//查询电机运动状态 SucFlag=1才设置成功不然重新发送
//Reg:索引   6061 立三电机和研控电机都是模式查询  6064 都是位置查询  0x2002  立三电机是平滑时间   研控电机驱动器状态码  
//inde:子索引  0x00
//Sta:电机状态码
void MOTO::ASKMotState(u16 Reg,u8 inde,u16 Sta)
{
	switch(AskMotStaFlag)
	{
		case 0:
		{
            ASkState40(Reg,inde,Sta);
			AskMotStaFlag=1;
			AskMotStaSucFlag=0;
			Rx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!AskMotStaSucFlag)        //电机设置模式接收成功
				{	
					Count_COM++;
					if(Count_COM>60000)//计时40000重新发送
					{	
						Count_COM=0;
						AskMotStaFlag=0;
					}
				}
			else 
				{	
				  Count_COM=0;
				  AskMotStaFlag=0;
				}
			break;
		}	
		default:break;	
	}
}
/*****************脉塔智能无刷伺服控制电机相关函数*****************/
/***************************************************************
*脉塔电机控制函数
*CMD--电机控制命令
****************************************************************/
void MOTO::SetMTDATA(uint8_t cmd)
{
	uint8_t DataTemp[8];
	DataTemp[0]=cmd;          //命令字
	DataTemp[1]=0x00;           
	DataTemp[2]=0x00;
	DataTemp[3]=0x00;           
	DataTemp[4]=0x00;            
	DataTemp[5]=0x00;
	DataTemp[6]=0x00;
	DataTemp[7]=0x00;
	if(addr==MOTMTDJ)
	MyFcan2.Send(312+addr,DataTemp);
	for(uint16_t i=0;i<3000;i++);
}
/***************************************************************
*脉塔电机控制函数   运动动作命令
*CMD--电机控制命令
*Dir--电机控制方向
*Spe--电机控制速度
*Site--电机控制位置  A4 绝对值命令  int32类型
****************************************************************/
void MOTO::SetMTSP(u16 addr, u8 cmd,u8 Dir,u16 Spe,int32_t Site)
{
	uint8_t DataTemp[8];
	DataTemp[0]=cmd;                 //命令字
	DataTemp[1]=Dir;                 //NULL          
	DataTemp[2]=Spe&0x00FF;          //速度 限制低字节
	DataTemp[3]=(Spe & 0xFF00)>>8;   //速度限制高字节          
	DataTemp[4]=Site&0x00FF;         //位置控制低字节   
	DataTemp[5]=(Site & 0xFF00)>>8;  //位置控制高字节
	DataTemp[6]=(Site & 0xFF0000)>>16;
	DataTemp[7]=(Site & 0xFF000000)>>24;
	MyFcan2.Send(addr,DataTemp);
	for(uint16_t i=0;i<6000;i++);
}
/**********************
脉塔电机控制
MOTMTDJ		 0x09
*****************************/
void MOTO::MTSetMot(u8 cmd,u8 dir,u16 speed,int32_t Angle)
{
	switch(SetMTMotFlag)
	{
		case 0:
		{
			SetMTSP(312 + addr, cmd,dir,speed,Angle);
			SetMTMotFlag=1;
			SetMTMotSucFlag=0;
			MTRx_SucFlag=0;
			break;
		}
		case 1:
		{
			if(!SetMTMotSucFlag)        //电机设置接收成功
				{	
					Count_COM++;
					if(Count_COM>60000)//计时1000重新发送
					{	
						Count_COM=0;
						SetMTMotFlag=0;
						Count_COM1++; 				
					}
				}
			else 
				{
					SetMTMotFlag=0;
					Count_COM=0;
					Count_COM1=0;	
				}
			break;
		}	
		default:break;	
	}
}

//查询脉塔电机角度
void MOTO::AskMTAngle(void)
{
 switch(AskMTAngleFlag)
 {
  case 0:
	{
		SetMTDATA(0x92);	
		AskMTAngleFlag=1;
		AskMTAngleSuFlag=0;
		MTRx_SucFlag=0;
		break;
	} 
	case 1:
	{
		if(!AskMTAngleSuFlag)
		{  
			Count_COM++;
			if(Count_COM>60000)//计时100重新发送
			{ 
				Count_COM=0;
				AskMTAngleFlag=0;
			}
		}
		else
		{
			AskMTAngleFlag=0;
			Count_COM=0;	
		}
		break;		
	}
  default:break; 
 }
}

//查询脉塔电机状态
void MOTO::AskMTState(void)
{
 switch(AskMTStateFlag)
 {
  case 0:
	{
		SetMTDATA(0x9C); 
		AskMTStateFlag=1;
		AskMTStateSuFlag=0;
		MTRx_SucFlag=0;
		break;
	} 
	case 1:
	{
		if(!AskMTStateSuFlag)
		{  
			Count_COM++;
			if(Count_COM>60000)//计时100重新发送
			{ 
				Count_COM=0;
				AskMTStateFlag=0;
			}
		}
		else
		{
			AskMTStateFlag=0;
			Count_COM=0;	
		}
		break;		
	}
  default:break; 
 }
}

