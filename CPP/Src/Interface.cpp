#include "Interface.h"
Cmd_Str MyCmd;      //主板命令处理
Cmd_Str My485Cmd;   //485通信命令处理
//通用接口函数
/*************************************************************
*串口部分
*
*************************************************************/
void Uart::Begin(uint8_t ch,uint32_t baud)//初始化
{
	Que_head = 0;
	Que_tail = 0;
	Cmd_lth = 0;
	Cmd_pos = 0;
	Cmd_Fram = 0;
	Busy = 0;
	Ch = ch;
	Busy = 0;
	switch(ch)
	{
		case 1:                            //串口1初始化  USB转TTL通讯CH340
		{			
			Usart1_Init(baud);
			break;
		}
		case 2:                            //串口2初始化  大彩屏串口232通讯
		{
			Usart2_Init(baud);
			break;
		}
		case 3:                            //串口3初始化  485-1通讯
		{
			Usart3_Init(baud);
			break;
		}
		case 4:                           //串口4初始化  232从板通讯
		{
			Uart4_Init(baud);
			break;
		}
		case 6:                           //串口6初始化  485-2通讯
		{
			Usart6_Init(baud);
			break;
		}
		case 7:                           //串口7初始化  NS1网络模块通讯
		{
			Uart7_Init(baud);
			break;
		}
		case 8:                           //串口8初始化  M2香蕉派串口通讯
		{
			Uart8_Init(baud);
			break;
		}
		default:break;
	}	
}

void Uart::Write(uint8_t *data,uint16_t lth)//发送定长数组
{
	switch(Ch)
	{
		case 1:          //串口1发送字节  USB转TTL通讯CH340
		{
			HAL_UART_Transmit(&g_uart1_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart1_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */	
			break;
		}
		case 2:         //串口2发送字节  大彩屏串口232通讯
		{
			HAL_UART_Transmit(&g_uart2_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart2_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */	
			break;
		}
		case 3:         //串口3发送字节  485通讯
		{
			HAL_UART_Transmit(&g_uart3_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart3_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */
			if(__HAL_UART_GET_FLAG(&g_uart3_handle, UART_FLAG_TC) != RESET)   //发送完成
			{
				RS_485_RX3_ENABLE();
			}
			break;
		}
		case 4:       //串口4发送字节   232通讯
		{
			HAL_UART_Transmit(&g_uart4_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart4_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */	
			break;
		}
		case 6:         //串口6发送字节  485通讯
		{
			HAL_UART_Transmit(&g_uart6_handle, (uint8_t *)data, lth, 1000);       /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart6_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */
			if(__HAL_UART_GET_FLAG(&g_uart6_handle, UART_FLAG_TC) != RESET)          //发送完成
			{
				RS_485_RX6_ENABLE();
			}
			break;
		}
		case 7:       //串口7发送字节   网口通讯
		{
			HAL_UART_Transmit(&g_uart7_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart7_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */	
			break;
		}
		case 8:       //串口8发送字节   香蕉派M2（全志H3）通讯
		{
			HAL_UART_Transmit(&g_uart8_handle, (uint8_t *)data, lth, 1000);   /* 发送接收到的数据 */
			while(__HAL_UART_GET_FLAG(&g_uart8_handle, UART_FLAG_TC) != SET);           /* 等待发送结束 */	
			break;
		}
		default:break;
	}
}
/****************************************
/CRC16
/data要处理的数组
/cmd 起始位置
/num 计算长度
****************************************/
int  Uart::CRC16(uint8_t *data,uint8_t cmd,int num)
{
  uint16_t value;
  uint16_t newLoad=0xffff,In_value;
  int count=0;
  for(int i=cmd;i<num+cmd;i++)
	{
		value=data[i];
		newLoad=value^newLoad;
		In_value=0xA001;
		while(count<8)
		{
		  if(newLoad%2==1)   //判断最低位是否为1
		   {
			 newLoad -=0x0001;
			 newLoad =newLoad/2;  //右移1位
			 count++;    //计数器加1
			 newLoad =newLoad^In_value;    //异或操作
		   }
		  else
		   {
			 newLoad=newLoad/2;
			 count++;    //计数器加1
		   }
		}
		count=0;
	}
  return newLoad;
}
void Uart::Queue_push(uint8_t _data)//入栈
{
	uint8_t pos = (Que_head+1)%QUEUE_MAX_SIZE;
	if(pos!=Que_tail)//非满状态
	{
		Que_data[Que_head] = _data;
		Que_head = pos;
	}
}

void Uart::Queue_pop(uint8_t* _data)//从队列中取一个数据
{
	if(Que_tail!=Que_head)//非空状态
	{
		*_data = Que_data[Que_tail];
		Que_tail = (Que_tail+1)%QUEUE_MAX_SIZE;
	}
}

uint8_t Uart::Queue_size(void)//获取队列中有效数据个数
{
//	return ((Que_head+QUEUE_MAX_SIZE-Que_tail)%QUEUE_MAX_SIZE);
	return ((Que_head==Que_tail)?0:1);
}

uint8_t Uart::Queue_chack(void)//获取一帧数据
{
	uint8_t _data = 0;
	uint8_t Temp;
	while(Queue_size())//有数据
	{
		Queue_pop(&_data);//取一个数据
		if(Cmd_pos==0&&_data!=0x55)//指令第一个字节必须是帧头1，否则跳过
		    continue;
		else if(Cmd_pos==0&&_data==0x55)
		{ 
			RXData[Cmd_pos++] = _data;
			continue;
		}
		if(Cmd_pos==1&&_data!=0xAA)//指令第二个字节必须是帧头2，否则跳过
		{
			Cmd_pos=0;
			continue;
		}	
		if(Cmd_pos<12)//防止缓冲区溢出
		{ 
			RXData[Cmd_pos++] = _data;
			
		}
		Cmd_state = (Cmd_state<<8)|_data;//拼接最后2个字节，组成一个32位整数
		//最后2个字节与帧尾匹配，得到完整帧
		if(Cmd_state==CMD232_TAIL)
		{
			Temp = Cmd_pos;//记录数据长度
			Cmd_state = 0;  //重新检测帧尾巴
			Cmd_pos = 0; //复位指令指针
			return Temp;//完整数据帧
		}
	}
	return 0;//没有形成完整的一帧
}
u8 Uart::Process(void)
{
	u8 i,size;
	size=Queue_chack();
	if(size)
	{
		Data_Ctrl.Cmd=RXData[2];
		if(RXData[2]<0x8F)
		{
			Data_Ctrl.Add=RXData[3];
			for(i=0;i<size-6;i++)
			{
				Data_Ctrl.Data[i]=RXData[4+i];				
			}			
		}
		else 
		{
			for(i=0;i<size-5;i++)
			{
				Data_Ctrl.Data[i]=RXData[3+i];
			}
		}
		for(i=0;i<size;i++)
			RXData[i]=0;
		return 1;
	}
	return 0;
}
/********************************************
*485通信获取有效数据
**温度控制器modbus通信协议反馈地址0x00 
  00 04 0C 00 7F 00 7E  00 87 00 C9 00 CA 00 80 ED 46
*
*********************************************/
uint8_t Uart::Queue_chack485(void)//获取一帧数据
{
   uint8_t _data = 0;
   while(Queue_size())//有数据
	 {
     Queue_pop(&_data);//取一个数据
		 if(Cmd_pos==0&&_data!=0x00&&_data!=0x01&&_data!=0x02&&_data!=0x03)//指令第一个字节必须是485地址0x00、0x01、0x02、0x03，否则跳过
			{
				Cmd_Fram = 0;
				Cmd_pos  = 0;             //复位指令指针
				Cmd_lth  = 0;
				continue;
			}
			RXData[Cmd_pos] = _data;//保存数据
			if(Cmd_pos==2)          //数据帧长度		
			{
				Cmd_lth = _data;
				if(Cmd_lth > (RXDATA_MAX_SIZE - 3))
				{
					Cmd_Fram = 0;
					Cmd_pos = 0; //复位指令指针
					Cmd_lth = 0;
					continue;				
				}
				else if(Cmd_lth == 0)//数据出错
				{
					Cmd_Fram = 0;
					Cmd_pos = 0; //复位指令指针
					Cmd_lth = 0;
					continue;
				}
			}
			if(Cmd_pos >= (Cmd_lth + 4))//防止缓冲区溢出
			{
				Cmd_Fram = 0;
				Cmd_pos = 0; //复位指令指针	
				return Cmd_lth;//返回距离的值
			}
			Cmd_pos++;//保存数据	
   }
	return 0;//没有形成完整的一帧
}
u8 Uart::Receive485Cmd(void)
{
    int Crc16_flag;    
	u8 i,size;
	size= Queue_chack485();
    Crc16_flag=RXData[RXData[2]+3]|(RXData[RXData[2]+4]<<8);
	if(size&&(CRC16(RXData,0,RXData[2]+3)==Crc16_flag))
	{
    My485Cmd.Add=RXData[0];           //485通信地址
    My485Cmd.Cmd=RXData[1];           //操作寄存器命令
    My485Cmd.Lth=RXData[2];           //数据长度
		for(i=0;i<size;i++)               //获取的有效数据 去掉CRC校验位
		{
			My485Cmd.Data[i]=RXData[i+3];
		}	
		for(i=0;i<size+4;i++)
		{
			RXData[i]=0;			
		}
		return 1;
	}
	return 0;	
}
/***************************
cmd:ALL_SUSPEND 所有暂停
    ALL_START 所有启动
*********************************/
void Uart::AskMotAll(u8 cmd)
{
	u8 Data[5];
	Data[0]=0x55;
	Data[1]=0xAA;
	Data[2]=cmd;
	Data[3]=0xFE;
	Data[4]=0xFF;
	Write(Data,5);	
}
/***************************
Clock:
相关协议 5A A5 帧头 02 数据长度  A0命令 01 数据
5A A5 02 A0 01  --------------红色
5A A5 02 A0 02  --------------绿色
5A A5 02 A0 03  --------------蓝色
5A A5 02 A0 04  --------------绿色闪烁（周期1S）
*********************************/
void Uart::Light(u8 Clock)
{
	u8 Data[5];
	Data[0]=0x5A;
	Data[1]=0xA5;
	Data[2]=0X02;
	Data[3]=0xA0;
	Data[4]=Clock;
	RS_485_TX6_ENABLE();            //写使能
	Write(Data,5);
}
/***************************************************************
*设置烤缸、试剂1、试剂2温度
*Addr 寄存器地址 
*Data 温度值  
****************************************************************/
void Uart::SetTemp(uint16_t Addr,int16_t Data)
{
	TXData[0]=0x00;                 // 设备地址
	TXData[1]=0x06;                 // 写命令
	TXData[2]=(Addr & 0xFF00)>>8;   //通道寄存器地址
	TXData[3]=Addr & 0x00FF;
	TXData[4]=(Data & 0xFF00)>>8;   //通道温度
	TXData[5]=Data & 0x00FF;
	//CRC校验
	CRC_temp=CRC16(TXData,0,6);
	TXData[6]=CRC_temp&0x00FF;
	TXData[7]=(CRC_temp&0xFF00)>>8;
	RS_485_TX6_ENABLE();            //写使能
	Write(TXData,8);
}
/***************************************************************
*查询设置的寄存器数据  烤缸1 烤缸2 烤缸3 试剂温度 
*Addr 寄存器地址 
*Longth 读取数据长度  
****************************************************************/
void Uart::FindSetData(uint16_t Addr,uint16_t Longth)
{
	TXData[0]=0x00;                // 设备地址
	TXData[1]=0x03;                // 读寄存器命令
	TXData[2]=(Addr & 0xFF00)>>8;   //寄存器地址
	TXData[3]=Addr & 0x00FF;
	TXData[4]=(Longth & 0xFF00)>>8; //读取长度
	TXData[5]=Longth & 0x00FF;
	//CRC校验
	CRC_temp=CRC16(TXData,0,6);
	TXData[6]=CRC_temp&0x00FF;
	TXData[7]=(CRC_temp&0xFF00)>>8;
	RS_485_TX6_ENABLE();            //写使能
	Write(TXData,8);
}
/***************************************************************
*查询烤缸温度   试剂1温度  试剂2温度
*Addr 寄存器地址 
*Longth 读取数据长度  
****************************************************************/
void Uart::FindTemp(uint16_t Addr,uint16_t Longth)
{
	TXData[0]=0x00;                // 设备地址
	TXData[1]=0x04;                // 读命令
	TXData[2]=(Addr & 0xFF00)>>8;   //寄存器地址
	TXData[3]=Addr & 0x00FF;
	TXData[4]=(Longth & 0xFF00)>>8; //读取长度
	TXData[5]=Longth & 0x00FF;
	//CRC校验
	CRC_temp=CRC16(TXData,0,6);
	TXData[6]=CRC_temp&0x00FF;
	TXData[7]=(CRC_temp&0xFF00)>>8;
 	RS_485_TX6_ENABLE();            //写使能
	Write(TXData,8);
}
/*************************************************************
*Softi2c部分  有EEPROM  和时钟芯片两部分
*RTC_SCL----PI6    RTC_SDA----PI7
*EEPROM_SCL-PI4    EEPROM_SDA-PI5
*************************************************************/
extern "C"
{
	void I2C_GPIO_Init(void)
	{
	   GPIO_InitTypeDef gpio_init_struct;

	   __HAL_RCC_GPIOI_CLK_ENABLE();              //GPIOI

	   gpio_init_struct.Pin = GPIO_PIN_4|GPIO_PIN_6;           //SCL
	   gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	   gpio_init_struct.Pull = GPIO_PULLUP;         /* 上拉 */
	   gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	   HAL_GPIO_Init(GPIOI, &gpio_init_struct);

  	   gpio_init_struct.Pin = GPIO_PIN_5|GPIO_PIN_7;           //SDA
	   gpio_init_struct.Mode = GPIO_MODE_OUTPUT_OD; /* 开漏输出 */
	   gpio_init_struct.Pull = GPIO_PULLUP;         /* 上拉 */
	   gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	   HAL_GPIO_Init(GPIOI, &gpio_init_struct);
		
	   HAL_GPIO_WritePin(GPIOI,GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7,GPIO_PIN_SET);   
	}		
}

void Softi2c::Begin(void)//初始化
{
	I2C_GPIO_Init();
}

void Softi2c::I2C_Delay(void)//I2C总线位延迟，最快400KHz
{
	uint8_t i;
	for (i = 0; i < 180; i++);
}

void Softi2c::Write_Delay(void)
{
	uint16_t i;

	for (i = 0; i < 65000; i++);
}

void Softi2c::I2C_Start(void)//CPU发起I2C总线启动信号
{
	SDA_OUT();     //sda线输出
	I2C_SCL_LOW();
	I2C_Delay();
	I2C_SDA_HIGH();
	I2C_Delay();
	I2C_SCL_HIGH();
	I2C_Delay();
	I2C_SDA_LOW();
	I2C_Delay();
	I2C_SCL_LOW();
	I2C_Delay();
}

void Softi2c::I2C_Stop(void)//CPU发起I2C总线停止信号
{
	SDA_OUT();//sda线输出
	I2C_SCL_LOW();
	I2C_Delay();
	I2C_SDA_LOW();
	I2C_Delay();
	I2C_SCL_HIGH();
	I2C_Delay();
	I2C_SDA_HIGH();
	I2C_Delay();
}

void Softi2c::I2C_SendByte(uint8_t Byte)//CPU向I2C总线设备发送8bit数据
{
	uint8_t i;
	SDA_OUT(); 	
	/* 先发送字节的高位bit7 */
	for (i = 0; i < 8; i++)
	{		
		if (Byte & 0x80)
		{
			I2C_SDA_HIGH();
		}
		else
		{
			I2C_SDA_LOW();
		}
		I2C_Delay();
		I2C_SCL_HIGH();
		I2C_Delay();	
		I2C_SCL_LOW();
		Byte <<= 1;	/* 左移一个bit */
		I2C_Delay();
	}
    I2C_SCL_LOW();
    I2C_Delay();
    I2C_WaitAck();
}

uint8_t Softi2c::I2C_ReadByte(unsigned char ack)//CPU从I2C总线设备读取8bit数据
{
    uint8_t cnt;
    uint8_t data = 0xFF;
    I2C_SCL_LOW();
    I2C_Delay();
    SDA_IN();//SDA设置为输入
    for(cnt=0; cnt<8; cnt++)
    {
        I2C_SCL_HIGH();                //SCL高(读取数据)
        I2C_Delay();

        data <<= 1;
        if(I2C_SDA_READ())
        {
            data |= 0x01;        //SDA高(数据有效)
        }
        I2C_SCL_LOW();
        I2C_Delay();
    }
    //发送应答信号，为低代表应答，高代表非应答
    if(ack == 0)
    {
        I2C_NAck();
    }
    else
    {
        I2C_Ack();
    }
    return data;                 //返回数据
}

uint8_t Softi2c::I2C_WaitAck(void)//CPU产生一个时钟，并读取器件的ACK应答信号
{
	uint8_t ucErrTime=0; 
	I2C_SDA_HIGH();
	I2C_Delay();
	SDA_IN();      //SDA设置为输入  	
	I2C_SCL_HIGH();
	I2C_Delay();	
	while(I2C_SDA_READ())
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			I2C_Stop();
			return 1;
		}
	}
	I2C_SCL_LOW();//时钟输出0 	   
	return 0; 
}

void Softi2c::I2C_Ack(void)//CPU产生一个ACK信号
{
	I2C_SCL_LOW();
	SDA_OUT();
	I2C_Delay();
	I2C_SDA_LOW();
	I2C_Delay();
	I2C_SCL_HIGH();
	I2C_Delay();
	I2C_SCL_LOW();
	I2C_Delay();
	I2C_SDA_HIGH();	/* CPU释放SDA总线 */
}

void Softi2c::I2C_NAck(void)//CPU产生1个NACK信号
{
	I2C_SCL_LOW();
	SDA_OUT();
	I2C_Delay();
	I2C_SDA_HIGH();
	I2C_Delay();
	I2C_SCL_HIGH();
	I2C_Delay();
	I2C_SCL_LOW();
	I2C_Delay();
}
/**************从RAM指定地址读出数据************/
//slv_addr  器件地址
//sub_addr  内部寄存器地址
void Softi2c::RX8010_Write_Bytes(unsigned int sub_addr,unsigned char *s,unsigned char no)
{
  uint8_t i;

  I2C_Start();
  I2C_SendByte(RX8010_WRITE);
  I2C_SendByte(sub_addr);
  for(i=0;i<no;i++)
  {
    I2C_SendByte(*(s + i));
    //*s=I2C_Read_Byte(1);
    s++;
  }
  I2C_Stop();
}

/**************向RAM指定地址写入数据************/
//slv_addr  器件地址
//sub_addr  内部寄存器地址
void Softi2c::RX8010_Read_Bytes(unsigned int sub_addr,unsigned char *s,unsigned char no)
{
  uint8_t i;
  I2C_Start(); //*发送启动信号*/
  I2C_SendByte(RX8010_WRITE);//*发送SLA+W*///0x64	
  I2C_SendByte(sub_addr);
  I2C_Start();
  I2C_SendByte(RX8010_READ);	
  for(i=0;i<no-1;i++)
  {
  *(s + i) = I2C_ReadByte(1);
  }
  *(s + no-1) = I2C_ReadByte(0);
  I2C_Stop();
}

/**************向时钟写入时间************/
void Softi2c::RX8010_Write_Time(struct CLK_Time* SetRtc)
{
  uint8_t buf[7];
  buf[0] = (SetRtc->second);
  RX8010_Write_Bytes(0x10,buf,1);
  buf[0] = (SetRtc->minute);
  RX8010_Write_Bytes(0x11,buf,1);
  buf[0] = (SetRtc->hour);
  RX8010_Write_Bytes(0x12,buf,1);
  buf[0] = (SetRtc->week);
  RX8010_Write_Bytes(0x13,buf,1);
  buf[0] = (SetRtc->day);
  RX8010_Write_Bytes(0x14,buf,1);
  buf[0] = (SetRtc->month);
  RX8010_Write_Bytes(0x15,buf,1);
  buf[0] = (SetRtc->year);
  RX8010_Write_Bytes(0x16,buf,1);
  buf[0] = 0x00;
  RX8010_Write_Bytes(0x1F,buf,1);
}

/**************从时钟读出时间************/
void Softi2c::RX8010_Read_Time (struct CLK_Time* GetRtc)
{
  uint8_t buf[7];
  RX8010_Read_Bytes(0x10,buf,7);//读出温度值（器件地址，子地址，数据储存器，字节数）
  GetRtc->second = (buf[0]&0x7f); //秒,低七位有效
  GetRtc->minute = (buf[1]&0x7f); //分,低七位有效
  GetRtc->hour   = (buf[2]&0x3f); //时,低六位有效
  GetRtc->week   = (buf[3]&0x7f);//RX8010_Week_Translate(ReadWeek,buf[3]&0x7f); //周,低七位有效
  GetRtc->day    = (buf[4]&0x3f); //日,低六位有效
  GetRtc->month  = (buf[5]&0x1f); //月,低五位有效
  GetRtc->year   = (buf[6]&0xff); //年,低八位有效
}

void Softi2c::RTC_Set_Time(struct CLK_Time* rtc_wtime)
{
  struct CLK_Time rtctime;
  
  rtctime.year = DEC_TO_BCD(rtc_wtime->year);
  rtctime.month = DEC_TO_BCD(rtc_wtime->month);
  rtctime.day = DEC_TO_BCD(rtc_wtime->day);
  rtctime.hour = DEC_TO_BCD(rtc_wtime->hour);
  rtctime.minute = DEC_TO_BCD(rtc_wtime->minute);
  rtctime.second = DEC_TO_BCD(rtc_wtime->second);
	
  switch(rtc_wtime->week)	 				
	{
		case 0x00:	rtctime.week = 0x01;break;
		case 0x01:	rtctime.week = 0x02;break;
		case 0x02:	rtctime.week = 0x04;break;
		case 0x03:	rtctime.week = 0x08;break;
		case 0x04:	rtctime.week = 0x10;break;
		case 0x05:	rtctime.week = 0x20;break;
		case 0x06:	rtctime.week = 0x40;break;
		default:break;
	}
  RX8010_Write_Time(&rtctime);
}

void Softi2c::RTC_Get_Time(struct TIME* rtctime)
{
	struct CLK_Time rtc_rtime;

	RX8010_Read_Time(&rtc_rtime);
	rtctime->year = BCD_TO_DEC(rtc_rtime.year);
	rtctime->month = BCD_TO_DEC(rtc_rtime.month);
	rtctime->day = BCD_TO_DEC(rtc_rtime.day);
	rtctime->hour = BCD_TO_DEC(rtc_rtime.hour);
	rtctime->minute = BCD_TO_DEC(rtc_rtime.minute);
	rtctime->second = BCD_TO_DEC(rtc_rtime.second);

	TimeData[0]=rtctime->year;
	TimeData[1]=rtctime->month;
	TimeData[2]=rtctime->day;
	TimeData[3]=rtctime->hour;
	TimeData[4]=rtctime->minute;
	TimeData[5]=rtctime->second;
	switch(rtc_rtime.week)	 				
	{
		case 0x01:	rtctime->dayofweek = 0;break;           //星期日
		case 0x02:	rtctime->dayofweek = 1;break;           //星期一
		case 0x04:	rtctime->dayofweek = 2;break;           //星期二
		case 0x08:	rtctime->dayofweek = 3;break;           //星期三
		case 0x10:	rtctime->dayofweek = 4;break;           //星期四
		case 0x20:	rtctime->dayofweek = 5;break;           //星期五
		case 0x40:	rtctime->dayofweek = 6;break;           //星期六
		default:	break;
	}
}
/**************************************************************
*EEPROM 储存
*Softi2c部分
*SCL----PI4   SDA----PI5
*************************************************************/
void EESofti2c::I2C_Delay(void)//I2C总线位延迟，最快400KHz
{
	uint8_t i;
	for (i = 0; i < 80; i++);
}

void EESofti2c::Write_Delay(void)
{
	uint16_t i;

	for (i = 0; i < 65000; i++);
}

void EESofti2c::I2C_Start(void)//CPU发起I2C总线启动信号
{
	/* 当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号 */
	EEI2C_SDA_HIGH();
	EEI2C_SCL_HIGH();
	I2C_Delay();
	EEI2C_SDA_LOW();
	I2C_Delay();
	EEI2C_SCL_LOW();
    I2C_Delay();
}

void EESofti2c::I2C_Stop(void)//CPU发起I2C总线停止信号
{
	/* 当SCL高电平时，SDA出现一个上跳沿表示I2C总线停止信号 */
	EEI2C_SDA_LOW();
	EEI2C_SCL_HIGH();
	I2C_Delay();
	EEI2C_SDA_HIGH();
}

void EESofti2c::I2C_SendByte(uint8_t Byte)//CPU向I2C总线设备发送8bit数据
{
	uint8_t i;
	/* 先发送字节的高位bit7 */
	for (i = 0; i < 8; i++)
	{		
		if (Byte & 0x80)
		{
			EEI2C_SDA_HIGH();
		}
		else
		{
			EEI2C_SDA_LOW();
		}
		I2C_Delay();
		EEI2C_SCL_HIGH();
		I2C_Delay();	
		EEI2C_SCL_LOW();
		if (i == 7)
		{
			EEI2C_SDA_HIGH(); // 释放总线
		}
		Byte <<= 1;	/* 左移一个bit */
		I2C_Delay();
	}
}

uint8_t EESofti2c::I2C_ReadByte(void)//CPU从I2C总线设备读取8bit数据
{
	uint8_t i;
	uint8_t value;

	/* 读到第1个bit为数据的bit7 */
	value = 0;
	for (i = 0; i < 8; i++)
	{
		value <<= 1;
		EEI2C_SCL_HIGH();
		I2C_Delay();
		if (EEI2C_SDA_READ())
		{
			value++;
		}
		EEI2C_SCL_LOW();
		I2C_Delay();
	}
	return value;
}

uint8_t EESofti2c::I2C_WaitAck(void)//CPU产生一个时钟，并读取器件的ACK应答信号
{
	uint8_t re;

	EEI2C_SDA_HIGH();	/* CPU释放SDA总线 */
	I2C_Delay();
	EEI2C_SCL_HIGH();	/* CPU驱动SCL = 1, 此时器件会返回ACK应答 */
	I2C_Delay();
	if (EEI2C_SDA_READ())	/* CPU读取SDA口线状态 */
	{
		re = 1;
	}
	else
	{
		re = 0;
	}
	EEI2C_SCL_LOW();
	I2C_Delay();
	return re;
}

void EESofti2c::I2C_Ack(void)//CPU产生一个ACK信号
{
	EEI2C_SDA_LOW();	/* CPU驱动SDA = 0 */
	I2C_Delay();
	EEI2C_SCL_HIGH();	/* CPU产生1个时钟 */
	I2C_Delay();
	EEI2C_SCL_LOW();
	I2C_Delay();
	EEI2C_SDA_HIGH();	/* CPU释放SDA总线 */
}

void EESofti2c::I2C_NAck(void)//CPU产生1个NACK信号
{
	EEI2C_SDA_HIGH();	/* CPU驱动SDA = 1 */
	I2C_Delay();
	EEI2C_SCL_HIGH();	/* CPU产生1个时钟 */
	I2C_Delay();
	EEI2C_SCL_LOW();
	I2C_Delay();	
}

uint8_t EESofti2c::I2C_CheckDevice(uint8_t _Address)
{
	uint8_t ucAck;
    //函数功能: 检测I2C总线设备，CPU向发送设备地址，然后读取设备应答来判断该设备是否存在
	I2C_Stop();		/* 发停止信号*/	
	I2C_Start();		/* 发送启动信号 */
	/* 发送设备地址+读写控制bit（0 = w， 1 = r) bit7 先传 */
	I2C_SendByte(_Address | I2C_WR);
	ucAck = I2C_WaitAck();	/* 检测设备的ACK应答 */
	I2C_Stop();			/* 发送停止信号 */
	return ucAck;
}

uint8_t EESofti2c::Check(void)//判断串行EERPOM是否正常
{
	if(I2C_CheckDevice(EEPROM_DEV_ADDR) == 0)
	{
		return 1;
	}
	else
	{
		I2C_Stop();	/* 失败后，切记发送I2C总线停止信号 */	
		return 0;
	}
}

uint8_t EESofti2c::Read(uint8_t *ReadBuf, uint16_t Address, uint16_t Size)
{//从串行EEPROM指定地址处开始读取若干数据
	uint16_t i;
	uint8_t A;
	/* 采用串行EEPROM随即读取指令序列，连续读取若干字节 */
	A = ((Address&0x7ff)/256)<<1;
	/* 第1步：发起I2C总线启动信号 */
	I2C_Start();	
	
	/* 第2步：发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读 */
	I2C_SendByte(EEPROM_DEV_ADDR | I2C_WR | A);	/* 此处是写指令 */	
  
	/* 第3步：等待ACK */
	if (I2C_WaitAck() != 0)
	{/* EEPROM器件无应答 */
		/* 发送I2C总线停止信号 */
		I2C_Stop();
		Write_Delay(); 
		return 0;
	}	
	
	if(EETYPE > AT24C16)
	{
		I2C_SendByte(Address>>8);	//写高8位
		
		if (I2C_WaitAck() != 0)
		{/* EEPROM器件无应答 */
			/* 发送I2C总线停止信号 */
			I2C_Stop();
			Write_Delay(); 
			return 0;
		}
	}		
	/* 第4步：发送字节地址，低8位 */
	I2C_SendByte((uint8_t)Address);	
  
	/* 第5步：等待ACK */
	if (I2C_WaitAck() != 0)
	{/* EEPROM器件无应答 */
		/* 发送I2C总线停止信号 */
		I2C_Stop();
		Write_Delay(); 
		return 0;
	}	
	/* 第6步：重新启动I2C总线。前面的代码的目的向EEPROM传送地址，下面开始读取数据 */
	I2C_Start();	
  
	/* 第7步：发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读 */
	I2C_SendByte(EEPROM_DEV_ADDR | I2C_RD | A);	/* 此处是读指令 */
	
	/* 第8步：发送ACK */
	if (I2C_WaitAck() != 0)
	{/* EEPROM器件无应答 */
		/* 发送I2C总线停止信号 */
		I2C_Stop();
		Write_Delay(); 
		return 0;
	}	
	
	/* 第9步：循环读取数据 */
	for (i = 0; i < Size; i++)
	{
		ReadBuf[i] = I2C_ReadByte();	/* 读1个字节 */
		
		/* 每读完1个字节后，需要发送Ack， 最后一个字节不需要Ack，发Nack */
		if (i != Size - 1)
		{
			I2C_Ack();	/* 中间字节读完后，CPU产生ACK信号(驱动SDA = 0) */
		}
		else
		{
			I2C_NAck();	/* 最后1个字节读完后，CPU产生NACK信号(驱动SDA = 1) */
		}
	}
	/* 发送I2C总线停止信号 */
	I2C_Stop();
	return 1;	/* 执行成功 */
}

uint8_t EESofti2c::Write(uint8_t *WriteBuf, uint16_t Address, uint16_t Size)
{//向串行EEPROM指定地址写入若干数据，采用页写操作提高写入效率
	uint16_t i,m;
	uint16_t usAddr;
	uint8_t A;
	A = ((Address&0x7ff)/256)<<1;
	/* 
	 * 写串行EEPROM不像读操作可以连续读取很多字节，每次写操作只能在同一个page。
	 * 对于24xx02，page size = 8
	 * 简单的处理方法为：按字节写操作模式，没写1个字节，都发送地址
	 * 为了提高连续写的效率: 本函数采用page wirte操作。
	 */

	usAddr = Address;	
	for (i = 0; i < Size; i++)
	{
		/* 当发送第1个字节或是页面首地址时，需要重新发起启动信号和地址 */
		if ((i == 0) || (usAddr & (EEPROM_PAGE_SIZE - 1)) == 0)
		{
			/*　第０步：发停止信号，启动内部写操作　*/
			I2C_Stop();
			
			/* 通过检查器件应答的方式，判断内部写操作是否完成, 一般小于 10ms 			
				CLK频率为200KHz时，查询次数为30次左右
			*/
			for (m = 0; m < 1000; m++)
			{				
				/* 第1步：发起I2C总线启动信号 */
				I2C_Start();
				
				/* 第2步：发起控制字节，高7bit是地址，bit0是读写控制位，0表示写，1表示读 */
				I2C_SendByte(EEPROM_DEV_ADDR | I2C_WR | A);	/* 此处是写指令 */
				
				/* 第3步：发送一个时钟，判断器件是否正确应答 */
				if (I2C_WaitAck() == 0)
				{
					break;
				}
			}
			if (m  == 1000)
			{/* EEPROM器件无应答 */
				/* 发送I2C总线停止信号 */
				I2C_Stop();
				Write_Delay(); 
				return 0;
			}	
			
			if(EETYPE > AT24C16)
			{
				I2C_SendByte(usAddr>>8);//高8位
				
				if (I2C_WaitAck() != 0)
				{/* EEPROM器件无应答 */
					/* 发送I2C总线停止信号 */
					I2C_Stop();
					Write_Delay(); 
					return 0;
				}	
			}
			
			/* 第4步：发送字节地址，低8位 */
			I2C_SendByte((uint8_t)usAddr);
			
			/* 第5步：等待ACK */
			if (I2C_WaitAck() != 0)
			{/* EEPROM器件无应答 */
				/* 发送I2C总线停止信号 */
				I2C_Stop();
				Write_Delay(); 
				return 0;
			}	
		}
	
		/* 第6步：开始写入数据 */
		I2C_SendByte(WriteBuf[i]);
	
		/* 第7步：发送ACK */
		if (I2C_WaitAck() != 0)
		{/* EEPROM器件无应答 */
			/* 发送I2C总线停止信号 */
			I2C_Stop();
			Write_Delay(); 
			return 0;
		}	

		usAddr++;	/* 地址增1 */		
	}
	
	/* 命令执行成功，发送I2C总线停止信号 */
	I2C_Stop();
	return 1;
}

uint8_t EESofti2c::WriteData(uint16_t Address, int16_t Data)
{
	uint8_t Temp[2];
	
	Temp[0] = (Data&0xFF00)>>8;
	Temp[1] = Data&0x00FF;
	
	Write(Temp,Address,2);//写入
	Write_Delay();
	return 0;
}
int16_t EESofti2c::ReadData(uint16_t Address)
{
	uint8_t Temp[2];
	int16_t Data;
	
	Read(Temp,Address,2);//读出
	Write_Delay();
	Data= ((int16_t)(Temp[0])<<8) + Temp[1];
	return Data;
}
uint8_t EESofti2c::WriteOne(uint16_t Address, uint8_t Data)
{
	uint8_t Temp[2];
	
	Temp[0] = Data;
	
	Write(Temp,Address,1);//写入
	Write_Delay();
	return 0;
}
uint8_t EESofti2c::ReadOne(uint16_t Address)
{
	uint8_t Temp[2];
	
	Read(Temp,Address,1);//读出
	Write_Delay();
	return Temp[0];
}
/**************************************
128 256
//读一个字节数据
//返回读到的数据
***************************************/
u8 EESofti2c::ReadOneByte(u16 addr)	
{
	u8 temp=0;

	I2C_Start();
	
	if(EETYPE>AT24C16)		//双字节寻址
	{
		I2C_SendByte(0xA0);
		I2C_WaitAck();
		I2C_SendByte(addr>>8);//发送数据地址高位
	}
	else
	{
		I2C_SendByte(0xA0+((addr/256)<<1));//单字节寻址：器件地址+数据地址
	}

	I2C_WaitAck();
	I2C_SendByte(addr%256);//发送双字节数据地址低位		
													//单字节数据地址低位
	I2C_WaitAck();

	I2C_Start();
	I2C_SendByte(0xA1);
	I2C_WaitAck();

	temp=I2C_ReadByte(); 
	I2C_Stop();
	delay_us(1500);//1000
	return temp;	
}

u16 EESofti2c::ReadTwoByte(u16 addr)
{
	u16 temp=0;
	temp=ReadOneByte(addr)<<8;	
	temp|=ReadOneByte(addr+1);	
	return temp;
}

void EESofti2c::ReadLenByte(u16 addr,u8 *pBUF,u16 LEN)
{	u16 i;
	for(i=0;i<LEN;i++)
	{
		pBUF[i]=ReadOneByte(addr++);
	}
}
void EESofti2c::WriteOneByte(u16 addr,u8 dt)
{
//起始条件
	I2C_Start();
//器件地址写
	if(EETYPE>AT24C16)		//双字节寻址
	{
		I2C_SendByte(0xA0);	//发送器件地址
		I2C_WaitAck();				//等待应答
		I2C_SendByte(addr>>8);	//发送16位数据地址高字节位
	}
	else
	{
	   I2C_SendByte(0xA0+((addr/256)<<1));//器件地址+数据地址
	}

	I2C_WaitAck();
	I2C_SendByte(addr%256);//发送双字节数据地址低字节位		
													//单字节是数据地址低位
	I2C_WaitAck();

	I2C_SendByte(dt);
	I2C_WaitAck();
	I2C_Stop();

	delay_ms(8);
}

void EESofti2c::WriteTwoByte(u16 addr,u16 dt)
{
	WriteOneByte(addr,(dt>>8));
	WriteOneByte(addr+1,(dt&0xFF));
}

void EESofti2c::WriteLenByte(u16 addr,u8 *pBUF,u16 LEN)	
{
	u16 i;
	for(i=0;i<LEN;i++)
	{
		WriteOneByte(addr+i,pBUF[i]);
	}
}
/*************************************************************
*蜂鸣器LED部分
*
*************************************************************/
//__WIDTH为LED点亮时间,__PERIOD为闪烁周期
void Indicator::Blink(uint8_t __WIDTH,uint8_t __PERIOD)
{
	 indic_p->chWidth = __WIDTH; 
	 indic_p->chPeriod = __PERIOD; 
	 indic_p->chBlinkCnt = 0; 		
}
//__TIMES为闪烁次数
void Indicator::Blink(uint8_t __WIDTH,uint8_t __PERIOD,uint8_t __TIMES)
{
	 indic_p->chWidth = __WIDTH; 
	 indic_p->chPeriod = __PERIOD; 
	 indic_p->chBlinkCnt = __TIMES; 		
}

//LED0---PG12
//BEEP---PG13
extern "C" {
void IND_GPIO_Init(void)
{
	 GPIO_InitTypeDef gpio_init_struct;
	 __HAL_RCC_GPIOG_CLK_ENABLE();
	 gpio_init_struct.Pin = GPIO_PIN_12|GPIO_PIN_13; /* LED BEEP引脚 */
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOG, &gpio_init_struct); /* 初始化 LED BEEP引脚 */
	 
	 LED(1); 
	 BEEP(0);
}		
}
void Indicator::Begin(uint8_t ch)//初始化入口
{
		pin_ctrl = ch;
		indic_p = &indic_t;		
		indic_p->chWidth = 0xFF;
		indic_p->chPeriod = 0;
		indic_p->chBlinkCnt = 0;       
		indic_p->chCounter = 0;
	
		IND_GPIO_Init();
		
		if(!pin_ctrl)//LED
		{ 
			LED(1);       //关 
		}
		else
		{
            BEEP(0);			
		}
}
uint8_t Indicator::Indic_task()//操作系统循环调用的函数
{
        if (NULL == indic_p) {
                return false;
        }       
        if (indic_p->chPeriod >= indic_p->chWidth) {
                if (indic_p->chCounter <= indic_p->chWidth) {
					if(!pin_ctrl)//LED
					{
						LED(0);//开  
					}
					else
					{ 
            BEEP(1);						
					}
                } else {
					if(!pin_ctrl)//LED
					{
            LED(1);//关 						
					}
					else
					{
						BEEP(0);  
					}
                }               
                if (++ indic_p->chCounter >= indic_p->chPeriod) {
                        indic_p->chCounter = 0;
                        if (indic_p->chBlinkCnt > 0) {
							if (0 == (-- indic_p->chBlinkCnt)) {
											indic_p->chWidth = 0xFF;
											indic_p->chPeriod = 0;
											indic_p->chBlinkCnt = 0;
											return true;
							}
                        }
                }
        } else {
                indic_p->chBlinkCnt = 0;
                indic_p->chCounter = 0;
				if(!pin_ctrl)//LED
				{
					LED(1);//关  
				}
				else
				{
					BEEP(0);    
				}
        }
        return false;
}


/******************************************************************
**定时器部分
**arr：自动重装值 psc：时钟预分频数
*******************************************************************/
extern "C" {
TIM_HandleTypeDef g_tim5_handle;                             /* 定时器参数句柄 */
TIM_HandleTypeDef g_tim7_handle;                             /* 定时器参数句柄 */
void TIM5_Int_Init(u16 arr,u16 psc)
{
	__HAL_RCC_TIM5_CLK_ENABLE();                                 //使能TIM5时钟
	
	g_tim5_handle.Instance = TIM5;                               /* 定时器5 */
	g_tim5_handle.Init.Prescaler = psc;                          /* 分频系数 */
	g_tim5_handle.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
	g_tim5_handle.Init.Period = arr;                             /* 自动装载值 */
	HAL_TIM_Base_Init(&g_tim5_handle);
    HAL_TIM_Base_Start_IT(&g_tim5_handle);                       /* 使能定时器x和定时器更新中断 */
	HAL_NVIC_SetPriority(TIM5_IRQn, 1, 4);                       /* 抢占1，子优先级4 */
	HAL_NVIC_EnableIRQ(TIM5_IRQn);                               /* 开启ITM5中断 */
}

void TIM7_Int_Init(u16 arr,u16 psc)
{
	__HAL_RCC_TIM7_CLK_ENABLE();                                 //使能TIM7时钟
	
	g_tim7_handle.Instance = TIM7;                               /* 定时器7 */
	g_tim7_handle.Init.Prescaler = psc;                          /* 分频系数 */
	g_tim7_handle.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
	g_tim7_handle.Init.Period = arr;                             /* 自动装载值 */
	HAL_TIM_Base_Init(&g_tim7_handle);
    HAL_TIM_Base_Start_IT(&g_tim7_handle);                       /* 使能定时器x和定时器更新中断 */
	HAL_NVIC_SetPriority(TIM7_IRQn, 1, 3);                       /* 抢占1，子优先级3 */
	HAL_NVIC_EnableIRQ(TIM7_IRQn);                               /* 开启ITM7中断 */
}
}



void Timr::BeginMs(uint16_t ms)//Ms是普通任务
{	
	TIM5_Int_Init(ms*10-1,19999);   // 1KHz
}
//定时器时钟200M
void Timr::BeginUs(uint16_t us)//Us是用来处理电机的
{	
	TIM7_Int_Init((us-1),199);     //200分频 1MHz
}

/******************************************************************
**ADC部分
**ADC---PA6----通道3----ADC12_INP3
**我们使用16位精度,ADC采样时钟=32M,转换时间为:采样周期+8.5个ADC周期
**设置最大采样周期: 810.5, 则转换时间 = 819 个 ADC 周期 = 25.6us
*******************************************************************/
extern  "C"
{
	ADC_HandleTypeDef g_adc_handle;                /* ADC句柄 */
	void  Adc_Init(void)//初始化ADC	
	{    
		GPIO_InitTypeDef      gpio_init_struct;     
		ADC_InitTypeDef       ADC_InitStructure;

		__HAL_RCC_ADC12_CLK_ENABLE ();                 /* 使能 ADC1 & ADC2 时钟 */
		__HAL_RCC_GPIOA_CLK_ENABLE();                  /* 开启 GPIOA 时钟 */
		__HAL_RCC_ADC_CONFIG(RCC_ADCCLKSOURCE_CLKP);   /* ADC 外设时钟选择 */
		//ADC---PA6----通道3----ADC12_INP3
		gpio_init_struct.Pin = GPIO_PIN_6;              /* ADC 通道 IO 引脚 */
		gpio_init_struct.Mode = GPIO_MODE_ANALOG;       /* 模拟 */
		gpio_init_struct.Pull = GPIO_NOPULL;            /* 不带上下拉 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct); 

		g_adc_handle.Instance = ADC1;
		g_adc_handle.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2; 
		/* 2 分频，ADCCLK=PER_CK/2=64/2=32MHZ */
		g_adc_handle.Init.Resolution = ADC_RESOLUTION_16B; /* 16 位模式 */
		g_adc_handle.Init.ScanConvMode = DISABLE; /* 非扫描模式 */
		g_adc_handle.Init.EOCSelection = ADC_EOC_SINGLE_CONV;/* 关闭 EOC 中断 */
		g_adc_handle.Init.LowPowerAutoWait = DISABLE; /* 自动低功耗关闭 */
		g_adc_handle.Init.ContinuousConvMode = DISABLE; /* 关闭连续转换 */
		g_adc_handle.Init.NbrOfConversion = 1; 
		/* 1 个转换在规则序列中 也就是只转换规则序列 1 */
		g_adc_handle.Init.DiscontinuousConvMode = DISABLE; /* 禁止不连续采样模式 */
		g_adc_handle.Init.NbrOfDiscConversion = 0; /* 不连续采样通道数为 0 */
		g_adc_handle.Init.ExternalTrigConv = ADC_SOFTWARE_START; /* 软件触发 */
		g_adc_handle.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
		/* 使用软件触发 */
		g_adc_handle.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN; 
		/* 有新的数据的死后直接覆盖掉旧数据 */
		g_adc_handle.Init.OversamplingMode = DISABLE; /* 过采样关闭 */
		g_adc_handle.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DR; 
		/* 规则通道的数据仅仅保存在 DR 寄存器里面 */
		HAL_ADC_Init(&g_adc_handle); /* 初始化 */
		HAL_ADCEx_Calibration_Start(&g_adc_handle, ADC_CALIB_OFFSET,ADC_SINGLE_ENDED); /* ADC 校准 */	 	
	}
}

void Adc::Begin()
{
	Adc_Init();	
}

//获得ADC值
//返回值:转换结果
uint16_t Adc::Get()  
{
  ADC_ChannelConfTypeDef adc_ch_conf;
  adc_ch_conf.Channel = ADC_CHANNEL_3; /* 通道 */
  adc_ch_conf.Rank = ADC_REGULAR_RANK_1; /* 1 个序列 */
  adc_ch_conf.SamplingTime = ADC_SAMPLETIME_810CYCLES_5;/* 采样时间*/
  adc_ch_conf.SingleDiff = ADC_SINGLE_ENDED; /* 单边采集 */
  adc_ch_conf.OffsetNumber = ADC_OFFSET_NONE; /* 不使用偏移量的通道 */
  adc_ch_conf.Offset = 0; /* 偏移量为 0 */
  HAL_ADC_ConfigChannel(&g_adc_handle ,& adc_ch_conf); /* 通道配置 */
  HAL_ADC_Start(&g_adc_handle); /* 开启 ADC */
  HAL_ADC_PollForConversion(&g_adc_handle, 10); /* 轮询转换 */
  return HAL_ADC_GetValue(&g_adc_handle); /* 返回最近一次 ADC1 常规组的转换结果 */
}
//获取通道ch的转换值，取times次,然后平均 
//ch:通道编号
//times:获取次数
//返回值:通道ch的times次转换结果平均值
uint16_t Adc::Get(uint8_t tms)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<tms;t++)
	{
		temp_val+=(Get()&0xFFFF);
	}
	return temp_val/tms;
}
//*pt:获取AD数组
//返回值:ADC弃掉一个最高值，去掉一个最低值，返回平均值
uint16_t Adc::Filter(uint16_t *pt)
{
	uint32_t Temp = 0;
	uint8_t a,b;
	for(a=0;a<4;a++)
	{
		for(b=a+1;b<5;b++)
		{
			if(pt[a] > pt[b])
			{
				Temp = pt[a];
				pt[a] = pt[b];
				pt[b] = Temp;
			}
		}
	}
	Temp = pt[1] + pt[2] + pt[3];
	return Temp/3;
}
/******************************************************************
**DAC部分
**DAC1----PA4 DAC2----PA5 
**DAC的输入时钟来自APB1, 时钟频率=100Mhz=10ns
**DAC在输出buffer关闭的时候, 输出建立时间: tSETTLING = 2us (H743数据手册有写)
**因此DAC输出的最高速度约为:500Khz, 以10个点为一个周期, 最大能输出50Khz左右的波形
*******************************************************************/
extern "C"
{
	DAC_HandleTypeDef g_dac_handle;           /* DAC句柄 */
	void Dac_Init(void)//DAC通道2输出初始化
	{  
		DAC_ChannelConfTypeDef dac_ch_conf;     /* DAC 通道配置结构体 */
		GPIO_InitTypeDef gpio_init_struct;

		__HAL_RCC_DAC12_CLK_ENABLE(); /* 使能 DAC12 时钟，本芯片只有 DAC1 */
		__HAL_RCC_GPIOA_CLK_ENABLE(); /* 使能 DAC 的 IO 口时钟*/

		gpio_init_struct.Pin = GPIO_PIN_4|GPIO_PIN_5; 
		gpio_init_struct.Mode = GPIO_MODE_ANALOG; /* 模拟 */
		HAL_GPIO_Init(GPIOA, &gpio_init_struct);

		g_dac_handle.Instance = DAC1; /* DAC1 寄存器基地址 */
		HAL_DAC_Init(&g_dac_handle); /* 初始化 DAC */

		dac_ch_conf.DAC_Trigger = DAC_TRIGGER_NONE; /* 不使用触发功能 */
		dac_ch_conf.DAC_OutputBuffer=DAC_OUTPUTBUFFER_DISABLE;/* DAC1 输出缓冲关闭 */

		HAL_DAC_ConfigChannel(&g_dac_handle, &dac_ch_conf, DAC_CHANNEL_1);
		HAL_DAC_Start(&g_dac_handle, DAC_CHANNEL_1); /* 开启 DAC 通道 1 */

		HAL_DAC_ConfigChannel(&g_dac_handle, &dac_ch_conf, DAC_CHANNEL_2);
		HAL_DAC_Start(&g_dac_handle, DAC_CHANNEL_2); /* 开启 DAC 通道 2 */
	}
}


//设置通道1输出电压
void Dac::Set1(uint16_t vol)
{
	uint16_t temp=vol;
	if(temp > 4095)//12位，最大4095
	{
		temp = 4095;
	}
	/* 12 位右对齐数据格式设置 DAC 值 */
  HAL_DAC_SetValue(&g_dac_handle, DAC_CHANNEL_1, DAC_ALIGN_12B_R, temp);
}
//设置通道2输出电压
void Dac::Set2(uint16_t vol)
{
	uint16_t temp=vol;
	if(temp > 4095)//12位，最大4095
	{
		temp = 4095;
	}
	/* 12 位右对齐数据格式设置 DAC 值 */
  HAL_DAC_SetValue(&g_dac_handle, DAC_CHANNEL_2, DAC_ALIGN_12B_R, temp);
}

void Dac::Begin(void)
{
	Dac_Init();
}


/******************************************************************
**IN部分
**30路输入
*IN1---PD4   IN2---PD3   IN3---PD2   IN4---PI2   IN5---PI1    IN6---PI0
*IN7---PG5   IN8---PG4   IN9---PG3   IN10--PG2   IN11--PD15   IN12--PD14
*IN13--PD7   IN14--PD6   IN15--PD5   IN16--PC11  IN17--PC10   IN18--PI3
*IN19--PG8   IN20--PG7   IN21--PG6   IN22--PG11  IN23--PG10   IN24--PG9
*IN25--PD1   IN26--PD0   IN27--PC12  IN28--PH15  IN29--PA8    IN30--PC9
**1路语音芯片BUSY
*BUSY--PH3
*******************************************************************/
extern "C" {
void IN_GPIO_Init(void)	
{
	GPIO_InitTypeDef gpio_init_struct;      /* GPIO 配置参数存储变量 */
	__HAL_RCC_GPIOA_CLK_ENABLE();           //GPIOA
	__HAL_RCC_GPIOC_CLK_ENABLE();           //GPIOC
	__HAL_RCC_GPIOD_CLK_ENABLE();           //GPIOD
	__HAL_RCC_GPIOG_CLK_ENABLE();           //GPIOG
	__HAL_RCC_GPIOH_CLK_ENABLE();           //GPIOH
	__HAL_RCC_GPIOI_CLK_ENABLE();           //GPIOI

	//A   PA8---------------------------------------------------1
	gpio_init_struct.Pin = GPIO_PIN_8;    
	gpio_init_struct.Mode = GPIO_MODE_INPUT; /* 输入 */
	gpio_init_struct.Pull = GPIO_NOPULL;     /* 浮空 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	HAL_GPIO_Init(GPIOA, &gpio_init_struct);

	//C  PC9 PC10 PC11 PC12------------------------------------4      
	gpio_init_struct.Pin =GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12; 
	HAL_GPIO_Init(GPIOC, &gpio_init_struct);		


	//D  PD0 PD1 PD2 PD3 PD4 PD5 PD6 PD7 PD14 PD15 ------------10      
	gpio_init_struct.Pin = 0xC0FF; 
	HAL_GPIO_Init(GPIOD, &gpio_init_struct);		

	//G  PG2 PG3 PG4 PG5 PG6 PG7 PG8 PG9 PG10 PG11 ------------10
	// gpio_init_struct.Pin = 0x0FFC;
	// HAL_GPIO_Init(GPIOG, &gpio_init_struct);    

	gpio_init_struct.Pin = GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|
							GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|
							GPIO_PIN_11;
	HAL_GPIO_Init(GPIOG, &gpio_init_struct);

	//H  PH15 PH3(BUSY) ---------------------------------------2
	gpio_init_struct.Pin = GPIO_PIN_15|GPIO_PIN_3;
	HAL_GPIO_Init(GPIOH, &gpio_init_struct);    

	//I  PI0 PI1 PI2 PI3---------------------------------------4  
	gpio_init_struct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3;
	HAL_GPIO_Init(GPIOI, &gpio_init_struct);    
}


	//断电外部中断初始化化  PH5
	void EXTIX_Init(void)
	{
		GPIO_InitTypeDef gpio_init_struct;                          /* GPIO配置参数存储变量 */

		__HAL_RCC_GPIOH_CLK_ENABLE();                 //打开时钟

		gpio_init_struct.Pin = GPIO_PIN_5;
		gpio_init_struct.Mode = GPIO_MODE_IT_RISING;                  /* 上升沿触发 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM;              /* 高速 */
		gpio_init_struct.Pull = GPIO_PULLUP;
		HAL_GPIO_Init(GPIOH, &gpio_init_struct);                    

		HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 2);               /* 抢占0，子优先级2 */
		HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);                       /* 使能中断线5 */



		// 玻片计数外部中断
		gpio_init_struct.Pin   = GPIO_PIN_10;
		gpio_init_struct.Mode  = GPIO_MODE_IT_RISING_FALLING;			/* 下降沿触发 */
		gpio_init_struct.Pull  = GPIO_NOPULL;					/* 外部上拉，直接浮空 */
		gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(GPIOG, &gpio_init_struct);

		/* 设置中断优先级并使能 EXTI10 中断 */
		HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
		HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
	}
}

/******************************************************************
**OUT部分
**28个基本输出
*OUT1---PE2   OUT2---PE3   OUT3---PE4   OUT4---PE5   OUT5---PE6
*OUT6---PI8   OUT7---PC13  OUT8---PC14  OUT9---PC15  OUT10--PI9
*OUT11--PI10  OUT12--PI11  OUT13--PF0   OUT14--PF1   OUT15--PF2
*OUT16--PF3   OUT17--PF4   OUT18--PF5   OUT19--PF6   OUT20--PF7
*OUT21--PF8   OUT22--PF9   OUT23--PF10  OUT24--PC0   OUT25--PC1
*OUT26--PC2   OUT27--PC3   OUT28--PH2 
**4路220V输出
*220V1---PB15   220V2---PD11   220V3---PD12   220V4---PD13
**1路语音芯片
*SPEK----PH4
**1路比例阀控制输出
*BILI1----PA7  BILI2----PC4
**2路485控制输出
*485DE3---PD10  485DE6---PC8
**两个24齿轮泵正反控制4个IO 
*M24C10---PB9   M24C11---PB8     M24C20---PB3   M24C21---PG15
**12路电机控制输出
*DIR1---PB14    PUL1---PH12    DIR2---PH11    PUL2---PH10    DIR3---PH9     PUL3---PH8
*DIR4---PH7     PUL4---PH6     DIR5---PB11    PUL5---PB10    DIR6---PE15    PUL6---PE10
*DIR7---PE9     PUL7---PG1     DIR8---PG0     PUL8---PF15    DIR9---PF14    PUL9---PF13
*DIR10--PF12    PUL10--PF11    DIR11--PB2     PUL11--PB1     DIR12--PB0     PUL12--PC5
*******************************************************************/
extern "C" {
void OUT_GPIO_Init(void)
{
	 GPIO_InitTypeDef gpio_init_struct;
	 __HAL_RCC_GPIOA_CLK_ENABLE();              //GPIOA
	 __HAL_RCC_GPIOB_CLK_ENABLE();              //GPIOB
	 __HAL_RCC_GPIOC_CLK_ENABLE();              //GPIOC
	 __HAL_RCC_GPIOD_CLK_ENABLE();              //GPIOD
	 __HAL_RCC_GPIOE_CLK_ENABLE();              //GPIOE
	 __HAL_RCC_GPIOF_CLK_ENABLE();              //GPIOF
	 __HAL_RCC_GPIOG_CLK_ENABLE();              //GPIOG
	 __HAL_RCC_GPIOH_CLK_ENABLE();              //GPIOH
	 __HAL_RCC_GPIOI_CLK_ENABLE();              //GPIOI
	 
	 /**********************28路基本输出控制*************************************/     
	 //7-C   PC0 PC1 PC2 PC3 PC13 PC14 PC15   OUT24--PC0  OUT25--PC1  OUT26--PC2  OUT27--PC3 OUT7---PC13  OUT8---PC14  OUT9---PC15
	 gpio_init_struct.Pin = 0xE00F;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_NOPULL; /* 上拉 */
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOC, &gpio_init_struct); 
	 //5-E   PE2 PE3 PE4 PE5 PE6  OUT1---PE2  OUT2---PE3  OUT3---PE4  OUT4---PE5 OUT5---PE6
	 gpio_init_struct.Pin = GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
	 HAL_GPIO_Init(GPIOE, &gpio_init_struct); 
	 //11-F   PF0 PF1 PF2 PF3 PF4 PF5 PF6 PF7 PF8 PF9 PF10   OUT13--PF0 OUT14--PF1 OUT15--PF2 OUT16--PF3 OUT17--PF4 OUT18--PF5 OUT19--PF6
	 //OUT20--PF7 OUT21--PF8 OUT22--PF9 OUT23--PF10
	 gpio_init_struct.Pin = 0x07FF;
	 HAL_GPIO_Init(GPIOF, &gpio_init_struct); 
	 //1-H   PH2  OUT28--PH2 
	 gpio_init_struct.Pin = GPIO_PIN_2;
	 HAL_GPIO_Init(GPIOH, &gpio_init_struct); 
	 //4-I   PI8 PI9 PI10 PI11 OUT6---PI8 OUT10--PI9 OUT11--PI10  OUT12--PI11
	 gpio_init_struct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11;
	 HAL_GPIO_Init(GPIOI, &gpio_init_struct);
	 
	 HAL_GPIO_WritePin(GPIOC,0xE00F, GPIO_PIN_SET);   //基本输出都先关闭
	 HAL_GPIO_WritePin(GPIOE,GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6, GPIO_PIN_SET);   //基本输出都先关闭
	 HAL_GPIO_WritePin(GPIOF,0x07FF, GPIO_PIN_SET);   //基本输出都先关闭
	 HAL_GPIO_WritePin(GPIOH,GPIO_PIN_2, GPIO_PIN_SET);   //基本输出都先关闭
	 HAL_GPIO_WritePin(GPIOI,GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11, GPIO_PIN_SET);   //基本输出都先关闭
	 
	 /**********************4路220V输出控制*************************************/
	 //B   PB15    *220V1---PB15   
	 gpio_init_struct.Pin = GPIO_PIN_15;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_NOPULL;
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOB, &gpio_init_struct);
	 //D   PD11  PD12  PD13  220V2---PD11   220V3---PD12   220V4---PD13
	 gpio_init_struct.Pin = GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13;
	 HAL_GPIO_Init(GPIOD, &gpio_init_struct);

	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15, GPIO_PIN_RESET);   //220V输出都先关闭
	 HAL_GPIO_WritePin(GPIOD,GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13, GPIO_PIN_RESET); //220V输出都先关闭

	/**********************1路语音控制*************************************/
	 //H   PH4 
	 gpio_init_struct.Pin = GPIO_PIN_4;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_OD; 
	 gpio_init_struct.Pull = GPIO_NOPULL; 
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOH, &gpio_init_struct);
	 HAL_GPIO_WritePin(GPIOH,GPIO_PIN_4, GPIO_PIN_SET);
	 
	 /**********************2路比例阀控制输出*************************************/     
	 //A   PA7  BILI1----PA7 
	 gpio_init_struct.Pin = GPIO_PIN_7;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_NOPULL; /* 上拉 */
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOA, &gpio_init_struct); 
	 //C   PC4 BILI2----PC4	
	 gpio_init_struct.Pin = GPIO_PIN_4;
	 HAL_GPIO_Init(GPIOC, &gpio_init_struct); 
	 HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7, GPIO_PIN_RESET);   //比例阀供电关闭
	 HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4, GPIO_PIN_RESET);   //比例阀供电关闭
	 
	 /**********************2路485控制输出*************************************/     
	 //D   PD10  485DE3---PD10  
	 gpio_init_struct.Pin = GPIO_PIN_10;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_NOPULL; /* 上拉 */
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	 HAL_GPIO_Init(GPIOD, &gpio_init_struct); 
	 //C   PC8   485DE6---PC8	
	 gpio_init_struct.Pin = GPIO_PIN_8;
	 HAL_GPIO_Init(GPIOC, &gpio_init_struct); 
	 HAL_GPIO_WritePin(GPIOD,GPIO_PIN_10, GPIO_PIN_RESET);   //485
	 HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8, GPIO_PIN_RESET);   //485
	 
	 /**********************两路齿轮泵24V补液正反转控制*************************************/
	 //*M24C10---PB9   M24C11---PB8     M24C20---PG15   M24C21---PG14
	 gpio_init_struct.Pin = GPIO_PIN_9|GPIO_PIN_8;
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; 
	 gpio_init_struct.Pull = GPIO_PULLUP; 
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_LOW; /* 中速 */
	 HAL_GPIO_Init(GPIOB, &gpio_init_struct);
	 gpio_init_struct.Pin = GPIO_PIN_14|GPIO_PIN_15;
	 HAL_GPIO_Init(GPIOG, &gpio_init_struct);
	 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9|GPIO_PIN_8, GPIO_PIN_SET);
	 HAL_GPIO_WritePin(GPIOG,GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_SET);
	 
	 /**********************12路电机控制12*2IO*************************************/   
	 //1-PUL12--PC5 
	 gpio_init_struct.Pin = GPIO_PIN_5;        // PC5 
	 gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; /* 推挽输出 */
	 gpio_init_struct.Pull = GPIO_NOPULL; /* 上拉 */
	 gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	 HAL_GPIO_Init(GPIOC, &gpio_init_struct); 	 
	 //6-DIR1---PB14 DIR5---PB11  PUL5---PB10  DIR12--PB0 PUL11--PB1  DIR11--PB2
	 gpio_init_struct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_14;                   // PB0 PB1 PB2 PB10 PB11 PB14
	 HAL_GPIO_Init(GPIOB, &gpio_init_struct); 
	 //3-DIR6---PE15 PUL6---PE10 DIR7---PE9  
	 gpio_init_struct.Pin = GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_15;                   // PE9 PE10 PE15
	 HAL_GPIO_Init(GPIOE, &gpio_init_struct); 
	 //5-PUL8---PF15 DIR9---PF14 PUL9---PF13 DIR10--PF12 PUL10--PF11   
	 gpio_init_struct.Pin = GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;     // PF11 PF12 PF13 PF14 PF15
	 HAL_GPIO_Init(GPIOF, &gpio_init_struct); 
	 //2-PUL7---PG1 DIR8---PG0
	 gpio_init_struct.Pin = GPIO_PIN_0|GPIO_PIN_1;     // PG0 PG1
	 HAL_GPIO_Init(GPIOG, &gpio_init_struct); 
	 //7-PUL1---PH12 DIR2---PH11 PUL2---PH10 DIR3---PH9 PUL3---PH8 DIR4---PH7 PUL4---PH6 
	 gpio_init_struct.Pin = GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12;     // PH6 PH7 PH8 PH9 PH10 PH11 PH12
	 HAL_GPIO_Init(GPIOH, &gpio_init_struct); 
	 
	 HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5, GPIO_PIN_SET);  //PC
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_14, GPIO_PIN_SET);  //PB
	 HAL_GPIO_WritePin(GPIOE,GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_15, GPIO_PIN_SET);  //PE
	 HAL_GPIO_WritePin(GPIOF,GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_SET);  //PF
	 HAL_GPIO_WritePin(GPIOG,GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_SET);  //PG
	 HAL_GPIO_WritePin(GPIOH,GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12, GPIO_PIN_SET);  //PH
}	
}

/******************************************************************
**KEY部分
**TIMES+1次采样
*******************************************************************/
void Key::KeyRead(void)
{       
	if(TimeS==0)  Last = Curr;

	while (TimeS < TIMES) {
		 Curr = READ_KEYPORT;
		 if (Curr^Last)        { TimeS = 0; return; }
		 else                  { TimeS++;   return; }
	}
	TimeS = 0;

	TrgDown = Curr & (Curr ^ Prev);                //Down跳变
	TrgUp   = Prev & (Curr ^ Prev);                //Up跳变
	Prev = Curr;                                   //前次值
}

uint8_t Key::GetKey(void)
{
	if(TrgUp)//按下
	{
		return 2;
	}
	else if(TrgDown)//弹起
	{
		return 1;	
	}
	return 0;
}


/******************************************************************
**CAN部分
**CAN1_TX---PH13    CAN1_RX---PH14
**CAN2_TX---PB13    CAN2_RX---PB12
*******************************************************************/
extern "C" {
FDCAN_HandleTypeDef       g_fdcan1x_handle,g_fdcan2x_handle;             /* FDCAN1句柄     FDCAN2句柄*/
FDCAN_TxHeaderTypeDef     g_fdcan1x_txheade,g_fdcan2x_txheade;            /* FDCAN1发送消息 FDCAN2发送消息 */
FDCAN_RxHeaderTypeDef     g_fdcan1x_rxheade,g_fdcan2x_rxheade;            /* FDCAN1接收消息 FDCAN2发送消息*/	
void User_CAN1Init(void)
{ 
	GPIO_InitTypeDef gpio_init_struct;
	RCC_PeriphCLKInitTypeDef fdcan_periphclk;
	FDCAN_FilterTypeDef fdcan_filterconfig;                           //滤波

	__HAL_RCC_FDCAN_CLK_ENABLE();                                       /* 使能FDCAN1 FDCAN2时钟 */
	__HAL_RCC_GPIOH_CLK_ENABLE();                                       /* PA口时钟使能 */

	 /* FDCAN1时钟源配置为PLL1Q */
	fdcan_periphclk.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
	fdcan_periphclk.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL;
	HAL_RCCEx_PeriphCLKConfig(&fdcan_periphclk);

	gpio_init_struct.Pin = GPIO_PIN_14;                   /* PH14 */
	gpio_init_struct.Mode = GPIO_MODE_AF_PP;              /* 推挽复用 */
	gpio_init_struct.Pull = GPIO_PULLUP;                  /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FAST;             /* 快速 */
	gpio_init_struct.Alternate = GPIO_AF9_FDCAN1;         /* 复用为FDCAN1 */
	HAL_GPIO_Init(GPIOH, &gpio_init_struct); /* 初始化 */

	gpio_init_struct.Pin = GPIO_PIN_13;             /* PH13 */
	HAL_GPIO_Init(GPIOH, &gpio_init_struct); /* CAN_RX脚 必须设置成输入模式 */

	g_fdcan1x_handle.Instance = FDCAN1; 
	g_fdcan1x_handle.Init.FrameFormat = FDCAN_FRAME_CLASSIC;          /* 传统模式 */
	g_fdcan1x_handle.Init.Mode = FDCAN_MODE_NORMAL;                   /* 模式设置 设置为正常模式 */
	g_fdcan1x_handle.Init.AutoRetransmission = DISABLE;               /* 关闭自动重传！传统模式下一定要关闭！！！  */
	g_fdcan1x_handle.Init.TransmitPause = DISABLE;                    /* 关闭传输暂停 */
	g_fdcan1x_handle.Init.ProtocolException = DISABLE;                /* 关闭协议异常处理 */
	/*
	PLL1Q=200Mhz,20000000/((NominalTimeSeg1+NominalTimeSeg2+1)*NominalPrescaler)=500000~~~~~~500Kbit/s
	*/
	g_fdcan1x_handle.Init.NominalPrescaler = 10;                       /* 分频系数 */
	g_fdcan1x_handle.Init.NominalSyncJumpWidth = 8;                  /* 重新同步跳跃宽度 */
	g_fdcan1x_handle.Init.NominalTimeSeg1 = 31;                       /* tsg1范围：2~256 */
	g_fdcan1x_handle.Init.NominalTimeSeg2 = 8;                        /* tsg2范围：2~128 */

	g_fdcan1x_handle.Init.MessageRAMOffset = 0;                       /* 信息RAM偏移 */
	g_fdcan1x_handle.Init.StdFiltersNbr = 0;                          /* 标准信息ID滤波器编号 */
	g_fdcan1x_handle.Init.ExtFiltersNbr = 0;                          /* 扩展信息ID滤波器编号 */
	g_fdcan1x_handle.Init.RxFifo0ElmtsNbr = 1;                        /* 接收FIFO0元素编号 */
	g_fdcan1x_handle.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;       /* 接收FIFO0元素大小：8字节 */
	g_fdcan1x_handle.Init.RxBuffersNbr = 0;                           /* 接收FIFO0元素编号 */
	g_fdcan1x_handle.Init.TxEventsNbr = 0;                            /* 发送事件编号 */
	g_fdcan1x_handle.Init.TxBuffersNbr = 0;                           /* 发送缓冲编号 */
	g_fdcan1x_handle.Init.TxFifoQueueElmtsNbr = 1;                    /* 发送FIFO序列元素编号 */
	g_fdcan1x_handle.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;  /* 发送FIFO序列模式 */
	g_fdcan1x_handle.Init.TxElmtSize = FDCAN_DATA_BYTES_8;            /* 发送大小:8字节 */

	HAL_FDCAN_Init(&g_fdcan1x_handle); 

	fdcan_filterconfig.IdType = FDCAN_STANDARD_ID;                   /* 标准ID */
	fdcan_filterconfig.FilterIndex = 0;                              /* 滤波器索引 */
	fdcan_filterconfig.FilterType = FDCAN_FILTER_MASK;               /* 滤波器类型 */
	fdcan_filterconfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;       /* 过滤器0关联到FIFO0 */
	fdcan_filterconfig.FilterID1 = 0x0000;                           /* 32位ID */
	fdcan_filterconfig.FilterID2 = 0x0000;                           /* 如果FDCAN配置为传统模式的话，这里是32位掩码 */

	/* 过滤器配置 */
	HAL_FDCAN_ConfigFilter(&g_fdcan1x_handle, &fdcan_filterconfig);


	HAL_FDCAN_Start(&g_fdcan1x_handle);                               /* 开启FDCAN */
	HAL_FDCAN_ActivateNotification(&g_fdcan1x_handle, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);

	HAL_NVIC_SetPriority(FDCAN1_IT0_IRQn, 1, 2);
	HAL_NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
}
void User_CAN2Init(void)
{ 
	GPIO_InitTypeDef gpio_init_struct;
	RCC_PeriphCLKInitTypeDef fdcan_periphclk;
	FDCAN_FilterTypeDef fdcan_filterconfig;                           //滤波

	__HAL_RCC_FDCAN_CLK_ENABLE();                                       /* 使能FDCAN1 FDCAN2时钟 */
	__HAL_RCC_GPIOB_CLK_ENABLE();                                       /* PA口时钟使能 */

	/* FDCAN2时钟源配置为PLL1Q */
	fdcan_periphclk.PeriphClockSelection = RCC_PERIPHCLK_FDCAN;
	fdcan_periphclk.FdcanClockSelection = RCC_FDCANCLKSOURCE_PLL;
	HAL_RCCEx_PeriphCLKConfig(&fdcan_periphclk);

	gpio_init_struct.Pin = GPIO_PIN_12;                   /* PB12 */
	gpio_init_struct.Mode = GPIO_MODE_AF_PP;              /* 推挽复用 */
	gpio_init_struct.Pull = GPIO_PULLUP;                  /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FAST;             /* 快速 */
	gpio_init_struct.Alternate = GPIO_AF9_FDCAN2;         /* 复用为FDCAN2 */
	HAL_GPIO_Init(GPIOB, &gpio_init_struct); /* 初始化 */

	gpio_init_struct.Pin = GPIO_PIN_13;             /* PB13 */
//	 gpio_init_struct.Mode = GPIO_MODE_AF_PP;              
//    gpio_init_struct.Pull = GPIO_PULLUP;                  
//    gpio_init_struct.Speed = GPIO_SPEED_FAST;             
//    gpio_init_struct.Alternate = GPIO_AF9_FDCAN2;
	HAL_GPIO_Init(GPIOB, &gpio_init_struct); /* CAN_RX脚 必须设置成输入模式 */

	g_fdcan2x_handle.Instance = FDCAN2; 
	g_fdcan2x_handle.Init.FrameFormat = FDCAN_FRAME_CLASSIC;          /* 传统模式 */
	g_fdcan2x_handle.Init.Mode = FDCAN_MODE_NORMAL;                   /* 模式设置 设置为正常模式 */
	g_fdcan2x_handle.Init.AutoRetransmission = DISABLE;               /* 关闭自动重传！传统模式下一定要关闭！！！  */
	g_fdcan2x_handle.Init.TransmitPause = DISABLE;                    /* 关闭传输暂停 */
	g_fdcan2x_handle.Init.ProtocolException = DISABLE;                /* 关闭协议异常处理 */
	/*
	PLL1Q=200Mhz,20000000/((NominalTimeSeg1+NominalTimeSeg2+1)*NominalPrescaler)=500000~~~~~~500Kbit/s
	*/
	g_fdcan2x_handle.Init.NominalPrescaler = 10;                     /* 分频系数 */
	g_fdcan2x_handle.Init.NominalSyncJumpWidth = 8;                  /* 重新同步跳跃宽度 */
	g_fdcan2x_handle.Init.NominalTimeSeg1 = 11;                       /* tsg1范围：2~256 */
	g_fdcan2x_handle.Init.NominalTimeSeg2 = 8;                        /* tsg2范围：2~128 */

	g_fdcan2x_handle.Init.MessageRAMOffset = g_fdcan1x_handle.msgRam.EndAddress - SRAMCAN_BASE; /* 信息RAM偏移 （试用两路CAN非常重要）*/

//	g_fdcan2x_handle.Init.MessageRAMOffset = 0;                       /* 信息RAM偏移 */
	g_fdcan2x_handle.Init.StdFiltersNbr = 32;                          /* 标准信息ID滤波器编号 */
	g_fdcan2x_handle.Init.ExtFiltersNbr = 0;                          /* 扩展信息ID滤波器编号 */
	g_fdcan2x_handle.Init.RxFifo0ElmtsNbr = 1;                        /* 接收FIFO0元素编号 */
	g_fdcan2x_handle.Init.RxFifo0ElmtSize = FDCAN_DATA_BYTES_8;       /* 接收FIFO0元素大小：8字节 */
	 g_fdcan2x_handle.Init.RxFifo1ElmtsNbr = 4;                        /* 关键：配置FIFO1缓冲区数量（4个） */
    g_fdcan2x_handle.Init.RxFifo1ElmtSize = FDCAN_DATA_BYTES_8;       /* FIFO1元素大小8字节 */
	g_fdcan2x_handle.Init.RxBuffersNbr = 0;                           /* 接收FIFO0元素编号 */
	g_fdcan2x_handle.Init.TxEventsNbr = 0;                            /* 发送事件编号 */
	g_fdcan2x_handle.Init.TxBuffersNbr = 0;                           /* 发送缓冲编号 */
	g_fdcan2x_handle.Init.TxFifoQueueElmtsNbr = 1;                    /* 发送FIFO序列元素编号 */
	g_fdcan2x_handle.Init.TxFifoQueueMode = FDCAN_TX_FIFO_OPERATION;  /* 发送FIFO序列模式 */
	g_fdcan2x_handle.Init.TxElmtSize = FDCAN_DATA_BYTES_8;            /* 发送大小:8字节 */

	HAL_FDCAN_Init(&g_fdcan2x_handle); 

	fdcan_filterconfig.IdType = FDCAN_STANDARD_ID;                   /* 标准ID */
	fdcan_filterconfig.FilterIndex = 0;                              /* 滤波器索引 */
	fdcan_filterconfig.FilterType = FDCAN_FILTER_MASK;               /* 滤波器类型 */
	fdcan_filterconfig.FilterConfig = FDCAN_FILTER_TO_RXFIFO1;       /* 过滤器0关联到FIFO0 */
	fdcan_filterconfig.FilterID1 = 0x0000;                           /* 32位ID */
	fdcan_filterconfig.FilterID2 = 0x0000;                           /* 如果FDCAN配置为传统模式的话，这里是32位掩码 */

	/* 过滤器配置 */
	HAL_FDCAN_ConfigFilter(&g_fdcan2x_handle, &fdcan_filterconfig);


	HAL_FDCAN_Start(&g_fdcan2x_handle);                               /* 开启FDCAN */
	HAL_FDCAN_ActivateNotification(&g_fdcan2x_handle, FDCAN_IT_RX_FIFO1_NEW_MESSAGE, 0);

	HAL_NVIC_SetPriority(FDCAN2_IT0_IRQn, 3, 1);
	HAL_NVIC_EnableIRQ(FDCAN2_IT0_IRQn);
}
}
/*************CAN的数据操作******************/
void Can::Queue_push(uint8_t _data)//入栈
{
	uint8_t pos = (Que_head+1)%QUEUE_MAX_CANSIZE;
	if(pos!=Que_tail)//非满状态
	{
		Que_data[Que_head] = _data;
		Que_head = pos;
	}
}
void Can::Queue_pop(uint8_t* _data)//从队列中取一个数据
{
	if(Que_tail!=Que_head)//非空状态
	{
		*_data = Que_data[Que_tail];
		Que_tail = (Que_tail+1)%QUEUE_MAX_CANSIZE;
	}
}
uint8_t Can::Queue_size(void)//获取队列中有效数据个数
{
	return ((Que_head==Que_tail)?0:1);
}
uint8_t Can::Queue_chack(void)//获取一帧数据
{
	uint8_t _data = 0;
	uint8_t Temp;
	while(Queue_size())//有数据
	{
		Queue_pop(&_data);               //取一个数据
		if(Cmd_pos==0&&_data!=0x55)      //指令第一个字节必须是帧头1，否则跳过
		    continue;
		else if(Cmd_pos==0&&_data==0x55)
		{ 
			RXData[Cmd_pos++] = _data;
			continue;
		}
		if(Cmd_pos==1&&_data!=0xAA)//指令第二个字节必须是帧头2，否则跳过
		{
			Cmd_pos=0;
			continue;
		}
		if(Cmd_pos<12)//防止缓冲区溢出
		{ 
			RXData[Cmd_pos++] = _data;
		}
		Cmd_state = (Cmd_state<<8)|_data;//拼接最后2个字节，组成一个32位整数
		//最后2个字节与帧尾匹配，得到完整帧
		if(Cmd_state==CMDCAN_TAIL)
		{
			Temp = Cmd_pos;//记录数据长度
			Cmd_state = 0;  //重新检测帧尾巴
			Cmd_pos = 0; //复位指令指针
			return Temp;//完整数据帧
		}
	}
	return 0;//没有形成完整的一帧
}

u8 Can::Process(void)
{
	u8 i,size;
	size=Queue_chack();
	if(size)
	{
		Data_Ctrl.Add=RXData[2]<<8|RXData[3];    //电机地址
		Data_Ctrl.Cmd=RXData[4];                 //命令字
		for(i=0;i<size-5;i++)
		{
		   Data_Ctrl.Data[i]=RXData[5+i];
		}
		for(i=0;i<size;i++)
			RXData[i]=0;
		return 1;
	}
	return 0;
}
 
// 55 AA 05 81 60 40 60 00 00 00 00 00 FE FF
u8 Can::Process1(void)
{
	u8 i,size;
	size=Queue_chack();
	if(size)
	{
		Can1Data.Add=RXData[2]<<8|RXData[3];    //电机地址
		Can1Data.Cmd=RXData[4];                 //命令字
		Can1Data.Mide=RXData[6]<<8|RXData[5];   //主索引
		Can1Data.Zide=RXData[7];                //子索引
		for(i=0;i<4;i++)
		{
			Can1Data.Data[i]=RXData[8+i];         //对应数据
		}
		for(i=0;i<size;i++)
			RXData[i]=0;
		return 1;
	}
	return 0;
}

void Can::Begin(u8 ch)
{
	Ch=ch;
	switch(ch)
	{
		case 1:                            //CAN1初始化
		{			
			User_CAN1Init();
			break;
		}
		case 2:                            //CAN2初始化
		{
			User_CAN2Init();
			break;
		}
		default:break;
	}
}

void Can::Send(uint32_t MID,uint8_t *msg)
{
	  uint16_t i=0,j=0;
		switch(Ch)
		{
			case 1:                            //CAN1初始化
			{			
				g_fdcan1x_txheade.Identifier = MID;                               /* 32位ID */
				g_fdcan1x_txheade.IdType = FDCAN_STANDARD_ID;                     /* 标准ID */
				g_fdcan1x_txheade.TxFrameType = FDCAN_DATA_FRAME;                 /* 使用标准帧 */
				g_fdcan1x_txheade.DataLength = FDCAN_DLC_BYTES_8;                 /* 数据长度 */
				g_fdcan1x_txheade.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
				g_fdcan1x_txheade.BitRateSwitch = FDCAN_BRS_OFF;                  /* 关闭速率切换 */
				g_fdcan1x_txheade.FDFormat = FDCAN_CLASSIC_CAN;                   /* 传统的CAN模式 */
				g_fdcan1x_txheade.TxEventFifoControl = FDCAN_NO_TX_EVENTS;        /* 无发送事件 */
				g_fdcan1x_txheade.MessageMarker = 0;
				while(HAL_FDCAN_AddMessageToTxFifoQ(&g_fdcan1x_handle, &g_fdcan1x_txheade, msg)!= HAL_OK) /* 发送消息 */
					{
						i++;
						if(i >= 0xFFFF)
						{
							break;
						}
					}
				break;
			}
			case 2:                            //CAN2初始化
			{
				g_fdcan2x_txheade.Identifier = MID;                               /* 32位ID */
				g_fdcan2x_txheade.IdType = FDCAN_STANDARD_ID;                     /* 标准ID */
				g_fdcan2x_txheade.TxFrameType = FDCAN_DATA_FRAME;                 /* 使用标准帧 */
				g_fdcan2x_txheade.DataLength = FDCAN_DLC_BYTES_8;                 /* 数据长度 */
				g_fdcan2x_txheade.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
				g_fdcan2x_txheade.BitRateSwitch = FDCAN_BRS_OFF;                  /* 关闭速率切换 */
				g_fdcan2x_txheade.FDFormat = FDCAN_CLASSIC_CAN;                   /* 传统的CAN模式 */
				g_fdcan2x_txheade.TxEventFifoControl = FDCAN_NO_TX_EVENTS;        /* 无发送事件 */
				g_fdcan2x_txheade.MessageMarker = 0;
				while(HAL_FDCAN_AddMessageToTxFifoQ(&g_fdcan2x_handle, &g_fdcan2x_txheade, msg)!= HAL_OK) /* 发送消息 */
				{
					j++;
					if(j >= 0xFFFF)
					{
						break;
					}
				}
				break;
			}
			default:break;
		}
}

/******************************************************************
**SPI部分---SPI4
**SPI_CS---PE11    SPI_CLK---PE12  SPI_MISO---PE13  SPI_MOSI---PE14
*******************************************************************/
extern "C" {
static SPI_HandleTypeDef  SPI4_Handler;  //SPI4句柄
void SPI_GPIOConfig(void)
{
	GPIO_InitTypeDef gpio_init_struct;
	RCC_PeriphCLKInitTypeDef spi4_clk_init;

	__HAL_RCC_GPIOE_CLK_ENABLE();                         //GPIOE

	HAL_GPIO_DeInit(GPIOE, GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14);

	gpio_init_struct.Pin = GPIO_PIN_11;	
	gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP; 
	gpio_init_struct.Pull = GPIO_NOPULL; 
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_MEDIUM; /* 中速 */
	HAL_GPIO_Init(GPIOE, &gpio_init_struct);

	gpio_init_struct.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14;	
	gpio_init_struct.Mode = GPIO_MODE_AF_PP; 
	gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	gpio_init_struct.Alternate=GPIO_AF5_SPI4;      //复用SPI4
	HAL_GPIO_Init(GPIOE, &gpio_init_struct);	
	HAL_GPIO_WritePin(GPIOE,GPIO_PIN_11, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOE,GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14, GPIO_PIN_SET);
}
//SPI1 读写一个字节
//TxData:要写入的字节
//返回值:读取到的字节
u8 SPI4_ReadWriteByte(u8 TxData)
{		 			 
	uint8_t Rxdata;
	HAL_SPI_TransmitReceive(&SPI4_Handler,&TxData,&Rxdata,1, 1000);       
	return Rxdata;
}

void SPI_Config(void)
{
	SPI_GPIOConfig();

	__HAL_RCC_SPI4_CLK_ENABLE();                                            //使能SPI4时钟
	__HAL_SPI_DISABLE(&SPI4_Handler);                                       /* 先关闭SPI4 */
	SPI4_Handler.Instance = SPI4;                                          /* SPI4 */
	SPI4_Handler.Init.Mode = SPI_MODE_MASTER;                              /* 设置SPI工作模式，设置为主模式 */
	SPI4_Handler.Init.Direction = SPI_DIRECTION_2LINES;                    /* 设置SPI单向或者双向的数据模式:SPI设置为双线模式 */
	SPI4_Handler.Init.DataSize = SPI_DATASIZE_8BIT;                        /* 设置SPI的数据大小:SPI发送接收8位帧结构 */
	SPI4_Handler.Init.CLKPolarity = SPI_POLARITY_HIGH;                     /* 串行同步时钟的空闲状态为高电平 */
	SPI4_Handler.Init.CLKPhase = SPI_PHASE_2EDGE;                          /* 串行同步时钟的第二个跳变沿（上升或下降）数据被采样 */
	SPI4_Handler.Init.NSS = SPI_NSS_SOFT;                                  /* NSS信号由硬件（NSS管脚）还是软件（使用SSI位）管理:内部NSS信号有SSI位控制 */
	SPI4_Handler.Init.NSSPMode=SPI_NSS_PULSE_DISABLE;                      /* NSS信号脉冲失能 */
	SPI4_Handler.Init.MasterKeepIOState=SPI_MASTER_KEEP_IO_STATE_ENABLE;   /* SPI主模式IO状态保持使能 */
	SPI4_Handler.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;         /* 定义波特率预分频的值:波特率预分频值为8 */
	SPI4_Handler.Init.FirstBit = SPI_FIRSTBIT_MSB;                         /* 指定数据传输从MSB位还是LSB位开始:数据传输从MSB位开始 */
	SPI4_Handler.Init.TIMode = SPI_TIMODE_DISABLE;                         /* 关闭TI模式 */
	SPI4_Handler.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;         /* 关闭硬件CRC校验 */
	SPI4_Handler.Init.CRCPolynomial = 7;                                   /* CRC值计算的多项式 */
	HAL_SPI_Init(&SPI4_Handler);                                           /* 初始化 */

	__HAL_SPI_ENABLE(&SPI4_Handler);                                       /* 使能SPI4 */

	SPI4_ReadWriteByte(0Xff);                                             /* 启动传输 */
}
//SPI4速度设置函数
void SPI4_SetSpeed(unsigned long SPI_BaudRatePrescaler)
{
    assert_param(IS_SPI_BAUDRATE_PRESCALER(speed));   /* 判断有效性 */
    __HAL_SPI_DISABLE(&SPI4_Handler);                /* 关闭SPI */
    SPI4_Handler.Instance->CR1 &= 0XFFC7;            /* 位3-5清零，用来设置波特率 */
    SPI4_Handler.Instance->CR1 |= SPI_BaudRatePrescaler;             /* 设置SPI速度 */
    __HAL_SPI_ENABLE(&SPI4_Handler);                 /* 使能SPI */
} 
}
void Spi::Begin(void)
{
	SPI_Config();
	SPI4_SetSpeed(SPI_BAUDRATEPRESCALER_2);//设置为21M时钟,高速模式 
	W25QXX_TYPE	=	W25Q128;	//默认是W25Q128
	W25QXX_TYPE = W25QXX_ReadID();	//读取FLASH ID.
}


//4Kbytes为一个Sector
//16个扇区为1个Block
//W25Q128
//128M_bit 容量为16M字节,256块  每块64KB   每块有16页   总计4096页
													  
//读取W25QXX的状态寄存器
//BIT7  6   5   4   3   2   1   0
//SPR   RV  TB BP2 BP1 BP0 WEL BUSY
//SPR:默认0,状态寄存器保护位,配合WP使用
//TB,BP2,BP1,BP0:FLASH区域写保护设置
//WEL:写使能锁定
//BUSY:忙标记位(1,忙;0,空闲)
//默认:0x00
u8 Spi::W25QXX_ReadSR(void)   
{  
	u8 byte=0;   
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_ReadStatusReg);    //发送读取状态寄存器命令    
	byte=SPI4_ReadWriteByte(0Xff);             //读取一个字节  
	W25QXX_CS(1);                            //取消片选     
	return byte;   
} 
//写W25QXX状态寄存器
//只有SPR,TB,BP2,BP1,BP0(bit 7,5,4,3,2)可以写!!!
void Spi::W25QXX_Write_SR(u8 sr)   
{   
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_WriteStatusReg);   //发送写取状态寄存器命令    
	SPI4_ReadWriteByte(sr);               //写入一个字节  
	W25QXX_CS(1);                            //取消片选     	      
}   
//W25QXX写使能	
//将WEL置位   
void Spi::W25QXX_Write_Enable(void)   
{
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_WriteEnable);      //发送写使能  
	W25QXX_CS(1);                            //取消片选     	      
} 
//W25QXX写禁止	
//将WEL清零  
void Spi::W25QXX_Write_Disable(void)   
{  
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_WriteDisable);     //发送写禁止指令    
	W25QXX_CS(1);                            //取消片选     	      
} 		
//读取芯片ID
//返回值如下:				   
//0XEF13,表示芯片型号为W25Q80  
//0XEF14,表示芯片型号为W25Q16    
//0XEF15,表示芯片型号为W25Q32  
//0XEF16,表示芯片型号为W25Q64 
//0XEF17,表示芯片型号为W25Q128 	  
u16 Spi::W25QXX_ReadID(void)
{
	u16 Temp = 0;	 
	W25QXX_CS(0);				    
	SPI4_ReadWriteByte(0x90);//发送读取ID命令	    
	SPI4_ReadWriteByte(0x00); 	    
	SPI4_ReadWriteByte(0x00); 	    
	SPI4_ReadWriteByte(0x00); 	 			   
	Temp|=SPI4_ReadWriteByte(0xFF)<<8;  
	Temp|=SPI4_ReadWriteByte(0xFF);	 
	W25QXX_CS(1);	
	return Temp;
}   		    
//读取SPI FLASH  
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(24bit)
//NumByteToRead:要读取的字节数(最大65535)
void Spi::W25QXX_Read(u8* pBuffer,u32 ReadAddr,u16 NumByteToRead)   
{ 
 	u16 i;  
	W25QXX_CS(0);                            //使能器件   
    SPI4_ReadWriteByte(W25X_ReadData);         //发送读取命令   
    SPI4_ReadWriteByte((u8)((ReadAddr)>>16));  //发送24bit地址    
    SPI4_ReadWriteByte((u8)((ReadAddr)>>8));   
    SPI4_ReadWriteByte((u8)ReadAddr);   
    for(i=0;i<NumByteToRead;i++)
	{ 
      pBuffer[i]=SPI4_ReadWriteByte(0XFF);   //循环读数  
    }
	W25QXX_CS(1);  				    	      
}  
//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	 
void Spi::W25QXX_Write_Page(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)
{
  u16 i;  
  W25QXX_Write_Enable();                  //SET WEL 
  W25QXX_CS(0);                            //使能器件   
  SPI4_ReadWriteByte(W25X_PageProgram);      //发送写页命令   
  SPI4_ReadWriteByte((u8)((WriteAddr)>>16)); //发送24bit地址    
  SPI4_ReadWriteByte((u8)((WriteAddr)>>8));   
  SPI4_ReadWriteByte((u8)WriteAddr);   
  for(i=0;i<NumByteToWrite;i++)	SPI4_ReadWriteByte(pBuffer[i]);//循环写数  
  W25QXX_CS(1);                            //取消片选 
  W25QXX_Wait_Busy();					   //等待写入结束
} 
//无检验写SPI FLASH 
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能 
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void Spi::W25QXX_Write_NoCheck(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)   
{ 			 		 
	u16 pageremain;	   
	pageremain=256-WriteAddr%256; //单页剩余的字节数		 	    
	if(NumByteToWrite<=pageremain)pageremain=NumByteToWrite;//不大于256个字节
	while(1)
	{	   
		W25QXX_Write_Page(pBuffer,WriteAddr,pageremain);
		if(NumByteToWrite==pageremain)break;//写入结束了
	 	else //NumByteToWrite>pageremain
		{
			pBuffer+=pageremain;
			WriteAddr+=pageremain;	

			NumByteToWrite-=pageremain;			  //减去已经写入了的字节数
			if(NumByteToWrite>256)pageremain=256; //一次可以写入256个字节
			else pageremain=NumByteToWrite; 	  //不够256个字节了
		}
	};	    
} 
//写SPI FLASH  
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(24bit)						
//NumByteToWrite:要写入的字节数(最大65535)
uint8_t W25QXX_BUFFER[4096];
void Spi::W25QXX_Write(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite)   
{ 
	u32 secpos;
	u16 secoff;
	u16 secremain;	   
 	u16 i;    
	u8 * W25QXX_BUF;	  
    W25QXX_BUF=W25QXX_BUFFER;	     
 	secpos=WriteAddr/4096;//扇区地址  
	secoff=WriteAddr%4096;//在扇区内的偏移
	secremain=4096-secoff;//扇区剩余空间大小   
 	if(NumByteToWrite<=secremain)secremain=NumByteToWrite;//不大于4096个字节
	while(1) 
	{	
		W25QXX_Read(W25QXX_BUF,secpos*4096,4096);//读出整个扇区的内容
		for(i=0;i<secremain;i++)//校验数据
		{
			if(W25QXX_BUF[secoff+i]!=0XFF)break;//需要擦除  	  
		}
		if(i<secremain)//需要擦除
		{
			W25QXX_Erase_Sector(secpos);//擦除这个扇区
			for(i=0;i<secremain;i++)	   //复制
			{
				W25QXX_BUF[i+secoff]=pBuffer[i];	  
			}
			W25QXX_Write_NoCheck(W25QXX_BUF,secpos*4096,4096);//写入整个扇区  

		}else W25QXX_Write_NoCheck(pBuffer,WriteAddr,secremain);//写已经擦除了的,直接写入扇区剩余区间. 				   
		if(NumByteToWrite==secremain)break;//写入结束了
		else//写入未结束
		{
			secpos++;//扇区地址增1
			secoff=0;//偏移位置为0 	 
		   	pBuffer+=secremain;  //指针偏移
			WriteAddr+=secremain;//写地址偏移	   
		   	NumByteToWrite-=secremain;				//字节数递减
			if(NumByteToWrite>4096)secremain=4096;	//下一个扇区还是写不完
			else secremain=NumByteToWrite;			//下一个扇区可以写完了
		}	 
	};	 
}
//擦除整个芯片		  
//等待时间超长...
void Spi::W25QXX_Erase_Chip(void)   
{                                   
    W25QXX_Write_Enable();                 //SET WEL 
    W25QXX_Wait_Busy();   
  	W25QXX_CS(0);                          //使能器件   
    SPI4_ReadWriteByte(W25X_ChipErase);    //发送片擦除命令  
	W25QXX_CS(1);                          //取消片选     	      
	W25QXX_Wait_Busy();   				   //等待芯片擦除结束
}   
//擦除一个扇区
//Dst_Addr:扇区地址 根据实际容量设置
//擦除一个山区的最少时间:150ms
void Spi::W25QXX_Erase_Sector(u32 Dst_Addr)   
{    
	Dst_Addr*=4096;
	W25QXX_Write_Enable();                  //SET WEL 	 
	W25QXX_Wait_Busy();   
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_SectorErase);      //发送扇区擦除指令 
	SPI4_ReadWriteByte((u8)((Dst_Addr)>>16));  //发送24bit地址    
	SPI4_ReadWriteByte((u8)((Dst_Addr)>>8));   
	SPI4_ReadWriteByte((u8)Dst_Addr);  
	W25QXX_CS(1);                            //取消片选     	      
	W25QXX_Wait_Busy();   				   //等待擦除完成
}  
//等待空闲
void Spi::W25QXX_Wait_Busy(void)   
{   
	while((W25QXX_ReadSR()&0x01)==0x01);   // 等待BUSY位清空
}  
//进入掉电模式
void Spi::W25QXX_PowerDown(void)   
{ 
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_PowerDown);        //发送掉电命令  
	W25QXX_CS(1);                            //取消片选     	      
	delay_us(3);                               //等待TPD  
}   
//唤醒
void Spi::W25QXX_WAKEUP(void)   
{  
	W25QXX_CS(0);                            //使能器件   
	SPI4_ReadWriteByte(W25X_ReleasePowerDown);   //  send W25X_PowerDown command 0xAB    
	W25QXX_CS(1);                            //取消片选     	      
	delay_us(3);                               //等待TRES1
}   
void Spi::SaveOneDay(uint16_t N,uint8_t Y,uint8_t M,uint8_t D,uint16_t P,uint16_t J)
{//必须先格式化
	u32 Addr;
	u8 Temp[8];
	
	Addr = N * 8;
	Temp[0] = Y;
	Temp[1] = M;
	Temp[2] = D;
	Temp[3] = (P&0xFF00)>>8;
	Temp[4] = P&0x00FF;
	Temp[5] = (J&0xFF00)>>8;
	Temp[6] = J&0x00FF;
	Temp[7] = 0xFF;
	W25QXX_Write_NoCheck(Temp,Addr,8);//写入
}

void Spi::ReadOneDay(uint16_t N,uint8_t *Y,uint8_t *M,uint8_t *D,uint16_t *P,uint16_t *J)
{
	u32 Addr;
	u8 Temp[8];
	
	Addr = N * 8;
	W25QXX_Read(Temp,Addr,8);//读出
	*Y = Temp[0];
	*M = Temp[1];
	*D = Temp[2];
	*P = ((u16)Temp[3]<<8) + Temp[4];
	*J = ((u16)Temp[5]<<8) + Temp[6];	
}

//CHV30语音报警
////////////////////////////////////////语音模块函数
//0x00-0xF3 //播放语音 共243段
//0x00-------------保留
//0x01...........   播放地址
//0xE0-0xEF //15级音量 EF最大
//0xF2 循环 0xFE 停止播放
void MSG::JQCWarn(uint8_t viose)
{
	uint8_t i,temp;
	temp = viose;
	SPEK(0);
	delay_ms(6);//>3ms
	for(i=0;i<8;i++)
	{
		if(temp&0x01)
		{
			SPEK(1);
			delay_us(600);//>1200us
			SPEK(0);
			delay_us(200);//>400us
		}
		else
		{
			SPEK(1);
			delay_us(200);//>400us
			SPEK(0);
			delay_us(600);//>1200us
		}
		temp >>= 1;
	 }
	 SPEK(1);//释放总线
	 if(SoundC>0)
			SoundC--;
}	

/******************************************************************
**编码器部分
**定时器4----PB6----PB7  
**定时器3----PB5----PB4
**定时器2----PB3----PA15  
*******************************************************************/
extern "C" {
void TIM2_Code_Config(void)
{
	GPIO_InitTypeDef gpio_init_struct;
	TIM_HandleTypeDef TIM2_Handler;                         /* 定时器参数句柄 */
	TIM_Encoder_InitTypeDef TIM2_Encoder_Handler;

	__HAL_RCC_GPIOA_CLK_ENABLE();                            //GPIOA
	__HAL_RCC_GPIOB_CLK_ENABLE();                            //GPIOB
	__HAL_RCC_TIM2_CLK_ENABLE();                             //使能TIM2时钟	

	gpio_init_struct.Pin = GPIO_PIN_3 ;	
	gpio_init_struct.Mode = GPIO_MODE_AF_PP; 
	gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	gpio_init_struct.Alternate=GPIO_AF1_TIM2;      //复用定时器2
	HAL_GPIO_Init(GPIOB, &gpio_init_struct);	

	gpio_init_struct.Pin = GPIO_PIN_15 ;	
	gpio_init_struct.Mode = GPIO_MODE_AF_PP; 
	gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	gpio_init_struct.Alternate=GPIO_AF1_TIM2;      //复用定时器2
	HAL_GPIO_Init(GPIOA, &gpio_init_struct);

	TIM2_Handler.Instance = TIM2;                               /* 定时器2 */
	TIM2_Handler.Init.Period = 0xFFFF;                             /* 自动装载值 */
	TIM2_Handler.Init.Prescaler = 0;                            /* 分频系数 */
	TIM2_Handler.Init.ClockDivision=TIM_ETRPRESCALER_DIV1;     //设置时钟分频系数：不分频
	TIM2_Handler.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
	HAL_TIM_Base_Init(&TIM2_Handler);

	TIM2_Encoder_Handler.EncoderMode=TIM_ENCODERMODE_TI12;
	TIM2_Encoder_Handler.IC1Filter=0;
	TIM2_Encoder_Handler.IC1Polarity=TIM_ICPOLARITY_RISING;
	TIM2_Encoder_Handler.IC1Prescaler=TIM_ICPSC_DIV1;
	TIM2_Encoder_Handler.IC1Selection=TIM_ICSELECTION_DIRECTTI;
	TIM2_Encoder_Handler.IC2Filter=0;
	TIM2_Encoder_Handler.IC2Polarity=TIM_ICPOLARITY_RISING;
	TIM2_Encoder_Handler.IC2Selection=TIM_ICSELECTION_DIRECTTI;
	TIM2_Encoder_Handler.IC2Prescaler=TIM_ICPSC_DIV1;
	HAL_TIM_Encoder_Init(&TIM2_Handler,&TIM2_Encoder_Handler);

	HAL_TIM_Encoder_Start(&TIM2_Handler,TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start_IT(&TIM2_Handler,TIM_CHANNEL_ALL);//开启中断
	TIM2->CNT=0;
	__HAL_TIM_ENABLE_IT(&TIM2_Handler,TIM_IT_UPDATE);   //使能更新中断一定要使能这一句话困扰了我两天
}	
void TIM3_Code_Config(void)
{
	GPIO_InitTypeDef gpio_init_struct;
	TIM_HandleTypeDef TIM3_Handler;                         /* 定时器参数句柄 */
	TIM_Encoder_InitTypeDef TIM3_Encoder_Handler;

	__HAL_RCC_GPIOB_CLK_ENABLE();                            //GPIOB
	__HAL_RCC_TIM3_CLK_ENABLE();                             //使能TIM3时钟	

	gpio_init_struct.Pin = GPIO_PIN_4 | GPIO_PIN_5 ;	
	gpio_init_struct.Mode = GPIO_MODE_AF_PP; 
	gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	gpio_init_struct.Alternate=GPIO_AF2_TIM3;      //复用定时器3
	HAL_GPIO_Init(GPIOB, &gpio_init_struct);	

	TIM3_Handler.Instance = TIM3;                               /* 定时器3 */
	TIM3_Handler.Init.Period = 0xFFFF;                             /* 自动装载值 */
	TIM3_Handler.Init.Prescaler = 0;                            /* 分频系数 */
	TIM3_Handler.Init.ClockDivision=TIM_ETRPRESCALER_DIV1;     //设置时钟分频系数：不分频
	TIM3_Handler.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
	HAL_TIM_Base_Init(&TIM3_Handler);

	TIM3_Encoder_Handler.EncoderMode=TIM_ENCODERMODE_TI12;
	TIM3_Encoder_Handler.IC1Filter=0;
	TIM3_Encoder_Handler.IC1Polarity=TIM_ICPOLARITY_RISING;
	TIM3_Encoder_Handler.IC1Prescaler=TIM_ICPSC_DIV1;
	TIM3_Encoder_Handler.IC1Selection=TIM_ICSELECTION_DIRECTTI;
	TIM3_Encoder_Handler.IC2Filter=0;
	TIM3_Encoder_Handler.IC2Polarity=TIM_ICPOLARITY_RISING;
	TIM3_Encoder_Handler.IC2Selection=TIM_ICSELECTION_DIRECTTI;
	TIM3_Encoder_Handler.IC2Prescaler=TIM_ICPSC_DIV1;
	HAL_TIM_Encoder_Init(&TIM3_Handler,&TIM3_Encoder_Handler);

	HAL_TIM_Encoder_Start(&TIM3_Handler,TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start_IT(&TIM3_Handler,TIM_CHANNEL_ALL);//开启中断
	TIM3->CNT=0;
	__HAL_TIM_ENABLE_IT(&TIM3_Handler,TIM_IT_UPDATE);   //使能更新中断一定要使能这一句话困扰了我两天
}

void TIM4_Code_Config(void)
{
	GPIO_InitTypeDef gpio_init_struct;
	TIM_HandleTypeDef TIM4_Handler;                         /* 定时器参数句柄 */
	TIM_Encoder_InitTypeDef TIM4_Encoder_Handler;

	__HAL_RCC_GPIOB_CLK_ENABLE();                            //GPIOB
	__HAL_RCC_TIM4_CLK_ENABLE();                             //使能TIM4时钟	

	gpio_init_struct.Pin = GPIO_PIN_6 | GPIO_PIN_7 ;	       //定时器4----PB6----PB7  
	gpio_init_struct.Mode = GPIO_MODE_AF_PP; 
	gpio_init_struct.Pull = GPIO_PULLUP; /* 上拉 */
	gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH; /* 高速 */
	gpio_init_struct.Alternate=GPIO_AF2_TIM4;      //复用定时器4
	HAL_GPIO_Init(GPIOB, &gpio_init_struct);	

	TIM4_Handler.Instance = TIM4;                               /* 定时器4 */
	TIM4_Handler.Init.Period = 0xFFFF;                             /* 自动装载值 */
	TIM4_Handler.Init.Prescaler = 0;                            /* 分频系数 */
	TIM4_Handler.Init.ClockDivision=TIM_ETRPRESCALER_DIV1;     //设置时钟分频系数：不分频
	TIM4_Handler.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
	HAL_TIM_Base_Init(&TIM4_Handler);

	TIM4_Encoder_Handler.EncoderMode=TIM_ENCODERMODE_TI12;
	TIM4_Encoder_Handler.IC1Filter=0;
	TIM4_Encoder_Handler.IC1Polarity=TIM_ICPOLARITY_RISING;
	TIM4_Encoder_Handler.IC1Prescaler=TIM_ICPSC_DIV1;
	TIM4_Encoder_Handler.IC1Selection=TIM_ICSELECTION_DIRECTTI;
	TIM4_Encoder_Handler.IC2Filter=0;
	TIM4_Encoder_Handler.IC2Polarity=TIM_ICPOLARITY_RISING;
	TIM4_Encoder_Handler.IC2Selection=TIM_ICSELECTION_DIRECTTI;
	TIM4_Encoder_Handler.IC2Prescaler=TIM_ICPSC_DIV1;
	HAL_TIM_Encoder_Init(&TIM4_Handler,&TIM4_Encoder_Handler);

	HAL_TIM_Encoder_Start(&TIM4_Handler,TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start_IT(&TIM4_Handler,TIM_CHANNEL_ALL);//开启中断
	TIM4->CNT=0;
	__HAL_TIM_ENABLE_IT(&TIM4_Handler,TIM_IT_UPDATE);   //使能更新中断一定要使能这一句话困扰了我两天
}
}
void Code::Begin(uint8_t Ch)
{
	CH = Ch;
	switch(CH)
	{		
		case 2:       //定时2
		{
			TIM2_Code_Config();
			break;
		}
		case 3:       //定时3
		{
			TIM3_Code_Config();
			break;
		}
		case 4:        //定时4 code0 
		{
			TIM4_Code_Config();
			break;
		}	
		default:break;
	}
}

uint16_t Code::Read(void)
{
	switch(CH)
	{
		case 2:
		{
			return TIM2->CNT;
		}
		case 3:
		{
			return TIM3->CNT;
		}
		case 4:
		{
			return TIM4->CNT;
		}
		default:break;
	}						
	return 0;
}

void Code::Set(uint16_t Code)
{
	switch(CH)
	{	
		case 2:
		{
			TIM2->CNT = Code;
			break;
		}		
		case 3:
		{
			TIM3->CNT = Code;
			break;
		}
		case 4:
		{
			TIM4->CNT = Code;
			break;
		}			
		default:break;
	}	
}


