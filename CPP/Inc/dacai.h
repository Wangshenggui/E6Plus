#ifndef __DACAI_H__
#define __DACAI_H__

/************************************************************
**文件名：dacai.h
**功  能：链表头文件
**作  者：YH
**时  间：2019.7.14
*************************************************************/
#ifdef __cplusplus
extern "C"
{
#endif
#include "stm32h7xx_hal.h"
#include "Interface.h"

#define CMD_MAX_SIZE 64 /*!<单条指令大小，根据需要调整，尽量设置大一些*/

#define CMD_HEAD 0XEE		// 帧头
#define CMD_TAIL 0XFFFCFFFF // 帧尾

#define NOTIFY_TOUCH_PRESS 0X01		  // 触摸屏按下通知
#define NOTIFY_TOUCH_RELEASE 0X03	  // 触摸屏松开通知
#define SYSTEM_START_OK 0X07		  // 系统启动完成
#define NOTIFY_WRITE_FLASH_OK 0X0C	  // 写FLASH成功
#define NOTIFY_WRITE_FLASH_FAILD 0X0D // 写FLASH失败
#define NOTIFY_READ_FLASH_OK 0X0B	  // 读FLASH成功
#define NOTIFY_READ_FLASH_FAILD 0X0F  // 读FLASH失败
#define NOTIFY_MENU 0X14			  // 菜单事件通知
#define NOTIFY_TIMER 0X43			  // 定时器超时通知
#define NOTIFY_CONTROL 0XB1			  // 控件更新通知
#define NOTIFY_READ_RTC 0XF7		  // 读取RTC时间
#define MSG_GET_CURRENT_SCREEN 0X01	  // 画面ID变化通知
#define MSG_GET_DATA 0X11			  // 控件数据通知
#define MSG_FRM_DATA 0X26			  // 图标返回
#define SD_Flag 0x5C

#define PTR2U16(PTR) ((((uint8_t *)(PTR))[0] << 8) | ((uint8_t *)(PTR))[1])																	// 从缓冲区取16位数据
#define PTR2U32(PTR) ((((uint8_t *)(PTR))[0] << 24) | (((uint8_t *)(PTR))[1] << 16) | (((uint8_t *)(PTR))[2] << 8) | ((uint8_t *)(PTR))[3]) // 从缓冲区取32位数据
	extern MSG SoundMsg;																													// 语音报警
	extern Softi2c MYRTC;																													// 时钟芯片
	extern EESofti2c My_I2C;
	extern Adc My_Adc;				 // 气压采集
	extern Dac My_Dac;				 // 比例阀喷胶控制
	extern DATA_Str MyData;			 // 电机配置结构体 喷胶等
	extern WRK_Str MyWork;			 // 工作用的变量
	extern Flag_Str MyFlag;			 // 定义设置界面的一些试剂提醒节水模式什么的
	extern Page_Str MyFengMsg;		 // 封片页面信息处理
	extern uint16_t Ran_Paused;		 // 染色暂停
	extern uint16_t Feng_Paused;	 // 封片机暂停
	extern uint8_t Pag_Num;			 // 显示屏界面
	extern Zhan_Str MyZhan[GangALL]; // 缸占用状态
	extern uint16_t Chexiao1;
	extern Dly_Str MyDly;		// 延时结构体
	extern uint8_t D_Year;		// 年
	extern uint8_t D_Month;		// 月
	extern uint8_t D_Day;		// 日
	extern uint8_t D_Hour;		// 时
	extern uint8_t D_Min;		// 分
	extern uint8_t D_S;			// 秒
	extern uint8_t TimeData[6]; // 时间数组
	extern struct TIME NowTM;
	extern struct CLK_Time SetNowTM;
	extern uint8_t Cha_Flag;   // 查询标志位
	extern uint16_t FengsuPwm; // 风速控制
	extern uint8_t Modify_flag;
	extern uint8_t CarRanZhan;	 // 小车被染色占用，单独封片不能用
	extern uint8_t FengOnlyFlag; // 单独封片标志位
	extern uint8_t FengTaskFlag;	// 单封片任务标志
	extern uint16_t RunPage;	 // 显示运行页面
	extern uint8_t ChangUserEn;	 // 修改用户名和设备号使能标志位，不能随便人能设置
	extern uint16_t Produc_WLUser;
	extern uint16_t Produc_N;		  // 设备的设备编号
	extern uint8_t PJBC[10];		  // 喷胶补偿值10个值对应20片喷胶压力
	extern uint8_t CZLYTim, CZLYTemp; // 叉子沥液等待时间
	extern u8 ProgPag;				  // 手动选择界面第几页
	extern u8 GangSeN;				  // 缸位选择界面，从程序界面选择对应缸位  还是从ARS选择对应缸位呢   1是从程序步骤详情15界面去   2从ARS界面29去
	extern u8 ARSGangSeN;			  // ARS选择那个缸位总计数10个缸
	extern u8 JiaZiFlag;			  // 架子提示标志位
	extern uint8_t Reg_ContrlNum;	  // 试剂温度控制序号
	extern uint8_t FengCount10S;	  // 风扇10s计时
	extern u8 Beng1CountS;			  // 泵1开计时
	extern u8 Beng2CountS;			  // 泵2开计时
	extern u8 BP_FAN_EnFlag;		  // 玻片风扇吹风标志
	extern u8 NetRealTimFlag;		  // 网络实时上传
	extern uint8_t CtrlPenBtnFlag;	  // 监控界面喷胶标志位
	extern uint16_t FJPenEndDelay;	  // 废胶喷胶结束延时

	enum CtrlType
	{
		kCtrlUnknown = 0x0, // 空闲
		kCtrlButton = 0x10, // 按钮
		kCtrlText,			// 文本
		kCtrlProgress,		// 进度条
		kCtrlSlider,		// 滑动条
		kCtrlMeter,			// 仪表
		kCtrlDropList,		// 下拉列表
		kCtrlAnimation,		// 动画
		kCtrlRTC,			// 时间显示
		kCtrlGraph,			// 曲线图控件
		kCtrlTable,			// 表格控件
		kCtrlMenu,			// 菜单控件
		kCtrlSelector,		// 选择控件
		kCtrlQRCode,		// 二维码
		kCtrlHistory,		// 历史记录
	};

// 画笔颜色
#define WHITE 0xFFFF
#define BLACK 0x0000
#define BLUE 0x001F
#define BRED 0XF81F
#define GRED 0XFFE0
#define GBLUE 0X07FF
#define RED 0xF800
#define MAGENTA 0xF81F
#define GREEN 0x07E0
#define CYAN 0x7FFF
#define YELLOW 0xFFE0
#define BROWN 0XBC40	  // 棕色
#define BRRED 0XFC07	  // 棕红色
#define GRAY 0X8430		  // 灰色
#define SPRING_GREEN 2000 // 春绿色
#define SLATE_GRAY 29714  // 岩灰
#define DARK_GRAY 44373	  // 暗灰
#pragma pack(push)
#pragma pack(1) // 按字节对齐

	typedef struct
	{
		uint8_t cmd_head;			 // 帧头                                       1
		uint8_t cmd_type;			 // 命令类型(UPDATE_CONTROL)	                 1
		uint8_t ctrl_msg;			 // CtrlMsgType-指示消息的类型                1
		uint16_t screen_id;			 // 产生消息的画面ID                          2
		uint16_t control_id;		 // 产生消息的控件ID                         2
		uint8_t control_type;		 // 控件类型                                1
		uint8_t param[CMD_MAX_SIZE]; // 可变长度参数，最多256个字节       64

	} PDATA_MSG, *PCTRL_MSG;

#pragma pack(pop)

	typedef struct _QUEUE
	{
		uint8_t _head;		// 队列头
		uint8_t _tail;		// 队列尾
		uint8_t _data[200]; // 队列数据缓存区
	} QUEUE;

	class DACAI
	{
	private:
		Uart *UseUart;
		QUEUE que;					   // 指令队列
		uint8_t cmd_pos;			   // 当前指令指针位置
		uint8_t size;				   // 接收数据的长度
		uint8_t longth;				   // 长度
		uint8_t tx_buff[CMD_MAX_SIZE]; // 发送的一组数据
		uint8_t rx_buff[CMD_MAX_SIZE]; // 接收的一组数据

		int32_t RunTemp;											// 临时数字变量
		uint32_t cmd_state;											// 队列帧尾检测状态
		void queue_pop(uint8_t *_data);								// 从队列中取一个数据
		uint8_t queue_size(void);									// 获取队列中有效数据个数
		uint32_t GetStringLen(uint8_t *str);						// 获取字符串长度
		uint8_t queue_find_cmd(uint8_t *buffer);					// 从指令队列中取出一条完整的指令
		uint8_t MatchStrNum(uint8_t *pA, uint8_t *pB, uint8_t Num); // 匹配字符串
		uint8_t ExtractStr(uint8_t *pA, uint8_t *pB);				// 提取字符串
		uint8_t ExtractStr(uint8_t *pA, uint8_t *pB, uint8_t Num);	// 提取字符串

		uint8_t Tempj; // 临时变量

		uint16_t SetGang, SetTemp, Seti, Setj, Setk;

	public:
		uint8_t ReagName[20];  // 创建一个临时变量试剂名称
		bool ClickRegListFlag; // 点击试剂列表标志位
		uint8_t SelectStep;	   // 当前选中
		STEP_Str TempStr;	   // 设置步骤临时变量
		uint8_t SetProg, XZi;
		uint8_t TempData[CMD_MAX_SIZE]; // 临时数据
		uint8_t Tempi;					// 临时变量
		uint8_t StepPage;				// 步骤页，最大两页共计32步，单页16步
		uint8_t DeleProg;				// 删除计数
		uint16_t current_screen_id;		// 当前画面ID
		uint8_t TMIER;					// 读取时间的标志
		int32_t Str2Num(const uint8_t *pt);
		uint8_t ReagNumPage; // 试剂名称页
		void Str2Num(uint8_t *pt, uint32_t *Num);

		void Num2Str(uint8_t *pt, int16_t Num); // 数字转字符串
		void Num2Str1(uint8_t *pt, uint16_t Num);
		void Sec2Min(uint8_t *pt, int16_t Num); // 秒转分钟字符串
		void Date2Date(uint8_t *Out, uint8_t *Run);
		void Clear(uint8_t *pt, uint8_t Num);
		void ShowOneData(uint8_t Cmd, uint8_t Y, uint8_t M, uint8_t D, uint16_t P, uint16_t J);

		void queue_push(uint8_t _data);					  // 串口接收的数据，通过此函数放入指令队列
		void begin(Uart *pt);							  // 初始化
		uint16_t CheckCRC16(uint8_t *buffer, uint16_t n); // 检查数据是否符合CRC16校验
		void LockDeviceConfig(void);					  // 锁定设备配置，锁定之后需要解锁，才能修改波特率、触摸屏、蜂鸣器工作方式
		void UnlockDeviceConfig(void);					  // 解锁设备配置
		// 波特率选项范围[0~14]，对应实际波特率{1200,2400,4800,9600,19200,38400,57600,115200,1000000,2000000,218750,437500,875000,921800,2500000}
		void SetCommBps(uint8_t option);																	  // 修改串口屏的波特率
		void SetHandShake(void);																			  // 发送握手命令
		void ReadRTCTime(void);																				  // 读取时间
		void SetFcolor(uint16_t color);																		  // 设置前景色
		void SetBcolor(uint16_t color);																		  // 设置背景色
		void ColorPicker(uint8_t mode, uint16_t x, uint16_t y);												  // 设置过滤
		void GUI_ConSpaceDots(uint16_t x, uint16_t x_space, uint16_t *dot_y, uint16_t dot_cnt);				  //
		void GUI_FcolorConOffsetDots(uint16_t x, uint16_t y, uint16_t *dot_offset, uint16_t dot_cnt);		  //
		void GUI_BcolorConOffsetDots(uint16_t x, uint16_t y, uint8_t *dot_offset, uint16_t dot_cnt);		  //
		void SetPowerSaving(uint8_t enable, uint8_t bl_off_level, uint8_t bl_on_level, uint8_t bl_on_time);	  //
		void GUI_FcolorConDots(uint16_t *dot, uint16_t dot_cnt);											  //
		void GUI_BcolorConDots(uint16_t *dot, uint16_t dot_cnt);											  //
		void GUI_DispRTC(uint8_t enable, uint8_t mode, uint8_t font, uint16_t color, uint16_t x, uint16_t y); //
		void GUI_AreaInycolor(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);							  //
		void GUI_CleanScreen(void);																			  // 清除画面
		void SetTextSpace(uint8_t x_w, uint8_t y_w);														  // 设置文字间隔 x_w 横向间隔 y_w 纵向间隔
		/*!
		 *  \brief  设置文字显示限制
		 *  \param  enable 是否启用限制
		 *  \param  width 宽度
		 *  \param  height 高度
		 */
		void SetFont_Region(uint8_t enable, uint16_t width, uint16_t height);
		/*!
		 *  \brief  设置过滤色
		 *  \param  fillcolor_dwon 颜色下界
		 *  \param  fillcolor_up 颜色上界
		 */
		void SetFilterColor(uint16_t fillcolor_dwon, uint16_t fillcolor_up);
		/*!
		 *  \brief  设置过滤色
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 *  \param  back 颜色上界
		 *  \param  font 字体
		 *  \param  strings 字符串内容
		 */
		void DisText(uint16_t x, uint16_t y, uint8_t back, uint8_t font, uint8_t *strings);
		/*!
		 *  \brief    显示光标
		 *  \param  enable 是否显示
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 *  \param  width 宽度
		 *  \param  height 高度
		 */
		void DisCursor(uint8_t enable, uint16_t x, uint16_t y, uint8_t width, uint8_t height);
		/*!
		 *  \brief      显示全屏图片
		 *  \param  image_id 图片索引
		 *  \param  masken 是否启用透明掩码
		 */
		void DisFull_Image(uint16_t image_id, uint8_t masken);
		/*!
		 *  \brief      指定位置显示图片
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 *  \param  image_id 图片索引
		 *  \param  masken 是否启用透明掩码
		 */
		void DisArea_Image(uint16_t x, uint16_t y, uint16_t image_id, uint8_t masken);
		/*!
		 *  \brief      显示裁剪图片
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 *  \param  image_id 图片索引
		 *  \param  image_x 图片裁剪位置X坐标
		 *  \param  image_y 图片裁剪位置Y坐标
		 *  \param  image_l 图片裁剪长度
		 *  \param  image_w 图片裁剪高度
		 *  \param  masken 是否启用透明掩码
		 */
		void DisCut_Image(uint16_t x, uint16_t y, uint16_t image_id, uint16_t image_x, uint16_t image_y,
						  uint16_t image_l, uint16_t image_w, uint8_t masken);
		/*!
		 *  \brief      显示GIF动画
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 *  \param  flashimage_id 图片索引
		 *  \param  enable 是否显示
		 *  \param  playnum 播放次数
		 */
		void DisFlashImage(uint16_t x, uint16_t y, uint16_t flashimage_id, uint8_t enable, uint8_t playnum);
		/*!
		 *  \brief      画点
		 *  \param  x 位置X坐标
		 *  \param  y 位置Y坐标
		 */
		void GUI_Dot(uint16_t x, uint16_t y);
		/*!
		 *  \brief      画线
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void GUI_Line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
		/*!
		 *  \brief      画折线
		 *  \param  mode 模式
		 *  \param  dot 数据点
		 *  \param  dot_cnt 点数
		 */
		void GUI_ConDots(uint8_t mode, uint16_t *dot, uint16_t dot_cnt);
		/*!
		 *  \brief      画空心圆
		 *  \param  x0 圆心位置X坐标
		 *  \param  y0 圆心位置Y坐标
		 *  \param  r 半径
		 */
		void GUI_Circle(uint16_t x0, uint16_t y0, uint16_t r);
		/*!
		 *  \brief      画实心圆
		 *  \param  x0 圆心位置X坐标
		 *  \param  y0 圆心位置Y坐标
		 *  \param  r 半径
		 */
		void GUI_CircleFill(uint16_t x0, uint16_t y0, uint16_t r);
		/*!
		 *  \brief      画弧线
		 *  \param  x0 圆心位置X坐标
		 *  \param  y0 圆心位置Y坐标
		 *  \param  r 半径
		 *  \param  sa 起始角度
		 *  \param  ea 终止角度
		 */
		void GUI_Arc(uint16_t x, uint16_t y, uint16_t r, uint16_t sa, uint16_t ea);
		/*!
		 *  \brief      画空心矩形
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void GUI_Rectangle(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
		/*!
		 *  \brief      画实心矩形
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void GUI_RectangleFill(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
		/*!
		 *  \brief      画空心椭圆
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void GUI_Ellipse(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
		/*!
		 *  \brief      画实心椭圆
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void GUI_EllipseFill(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
		/*!
		 *  \brief      画线
		 *  \param  x0 起始位置X坐标
		 *  \param  y0 起始位置Y坐标
		 *  \param  x1 结束位置X坐标
		 *  \param  y1 结束位置Y坐标
		 */
		void SetBackLight(uint8_t light_level); // 背光亮度 0-255最暗
		void SetBuzzer(uint8_t time);			// 蜂鸣器设置 time 持续时间(毫秒单位)

		/*!
		 *  \brief   触摸屏设置
		 *  \param enable 触摸使能
		 *  \param beep_on 触摸蜂鸣器
		 *  \param work_mode 触摸工作模式：0按下就上传，1松开才上传，2不断上传坐标值，3按下和松开均上传数据
		 *  \param press_calibration 连续点击触摸屏20下校准触摸屏：0禁用，1启用
		 */
		void SetTouchPaneOption(uint8_t enbale, uint8_t beep_on, uint8_t work_mode, uint8_t press_calibration);
		void CalibrateTouchPane(void); // 校准触摸屏
		void TestTouchPane(void);	   // 触摸屏测试
		/*!
		 *  \brief      设置当前写入图层
		 *  \details  一般用于实现双缓存效果(绘图时避免闪烁)：
		 *  \details  uint8 layer = 0;
		 *  \details  WriteLayer(layer);    //设置写入层
		 *  \details  ClearLayer(layer);    //使图层变透明
		 *  \details  //添加一系列绘图指令
		 *  \details  //DisText(100,100,0,4,"hello hmi!!!");
		 *  \details  DisplyLayer(layer);  //切换显示层
		 *  \details  layer = (layer+1)%2;  //双缓存切换
		 *  \see DisplyLayer
		 *  \see ClearLayer
		 *  \param  layer 图层编号
		 */
		void WriteLayer(uint8_t layer);
		/*!
		 *  \brief      设置当前显示图层
		 *  \param  layer 图层编号
		 */
		void DisplyLayer(uint8_t layer);
		/*!
		 *  \brief      拷贝图层
		 *  \param  src_layer 原始图层
		 *  \param  dest_layer 目标图层
		 */
		void CopyLayer(uint8_t src_layer, uint8_t dest_layer);
		/*!
		 *  \brief      清除图层，使图层变成透明
		 *  \param  layer 图层编号
		 */
		void ClearLayer(uint8_t layer);

		/*!
		 *  \brief  写数据到串口屏用户存储区
		 *  \param  startAddress 起始地址
		 *  \param  length 字节数
		 *  \param  _data 待写入的数据
		 */
		void WriteUserFlash(uint32_t startAddress, uint16_t length, uint8_t *_data);

		/*!
		 *  \brief  从串口屏用户存储区读取数据
		 *  \param  startAddress 起始地址
		 *  \param  length 字节数
		 */
		void ReadUserFlash(uint32_t startAddress, uint16_t length);

		void GetScreen(void);				// 获取当前画面
		void SetScreen(uint16_t screen_id); // 设置当前画面

		/*!
		 *  \brief     禁用\启用画面更新
		 *  \details 禁用\启用一般成对使用，用于避免闪烁、提高刷新速度
		 *  \details 用法：
		 *	\details SetScreenUpdateEnable(0);//禁止更新
		 *	\details 一系列更新画面的指令
		 *	\details SetScreenUpdateEnable(1);//立即更新
		 *  \param  enable 0禁用，1启用
		 */
		void SetScreenUpdateEnable(uint8_t enable);

		/*!
		 *  \brief     设置控件输入焦点
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  focus 是否具有输入焦点
		 */
		void SetControlFocus(uint16_t screen_id, uint16_t control_id, uint8_t focus);

		/*!
		 *  \brief     显示\隐藏控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  visible 是否显示
		 */
		void SetControlVisiable(uint16_t screen_id, uint16_t control_id, uint8_t visible);

		/*!
		 *  \brief     设置触摸控件使能
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  enable 控件是否使能
		 */
		void SetControlEnable(uint16_t screen_id, uint16_t control_id, uint8_t enable);

		/*!
		 *  \brief     获取控件值
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void GetControlValue(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     设置按钮状态
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  value 按钮状态
		 */
		void SetButtonValue(uint16_t screen_id, uint16_t control_id, uint8_t value);

		/*!
		 *  \brief     设置文本值
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  str 文本值
		 */
		void SetTextValue1(uint16_t screen_id, uint16_t control_id, uint16_t value);
		void SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t *str);
		void SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t *str, uint8_t Longth);
		void SetTextValue(uint16_t screen_id, uint16_t control_id, uint16_t codeA, uint16_t codeB, uint8_t *str);
		void SetTextValue(uint16_t screen_id, uint16_t control_id, int16_t value);
		/*!
		 *  \brief      设置进度值
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void SetProgressValue(uint16_t screen_id, uint16_t control_id, uint32_t value);

		/*!
		 *  \brief     设置仪表值
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void SetMeterValue(uint16_t screen_id, uint16_t control_id, uint32_t value);

		/*!
		 *  \brief      设置滑动条
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void SetSliderValue(uint16_t screen_id, uint16_t control_id, uint32_t value);

		/*!
		 *  \brief      设置选择控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  item 当前选项
		 */
		void SetSelectorValue(uint16_t screen_id, uint16_t control_id, uint8_t item);

		/*!
		 *  \brief      开始播放动画
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void AnimationStart(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief      停止播放动画
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void AnimationStop(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief      暂停播放动画
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void AnimationPause(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     播放制定帧
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  frame_id 帧ID
		 */
		void AnimationPlayFrame(uint16_t screen_id, uint16_t control_id, uint8_t frame_id);

		/*!
		 *  \brief     播放上一帧
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void AnimationPlayPrev(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     播放下一帧
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void AnimationPlayNext(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     曲线控件-添加通道
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  channel 通道号
		 *  \param  color 颜色
		 */
		void GraphChannelAdd(uint16_t screen_id, uint16_t control_id, uint8_t channel, uint16_t color);

		/*!
		 *  \brief     曲线控件-删除通道
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  channel 通道号
		 */
		void GraphChannelDel(uint16_t screen_id, uint16_t control_id, uint8_t channel);

		/*!
		 *  \brief     曲线控件-添加数据
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  channel 通道号
		 *  \param  pData 曲线数据
		 *  \param  nDataLen 数据个数
		 */
		void GraphChannelDataAdd(uint16_t screen_id, uint16_t control_id, uint8_t channel, uint8_t *pData, uint16_t nDataLen);

		/*!
		 *  \brief     曲线控件-清除数据
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  channel 通道号
		 */
		void GraphChannelDataClear(uint16_t screen_id, uint16_t control_id, uint8_t channel);

		/*!
		 *  \brief     曲线控件-设置视图窗口
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  x_offset 水平偏移
		 *  \param  x_mul 水平缩放系数
		 *  \param  y_offset 垂直偏移
		 *  \param  y_mul 垂直缩放系数
		 */
		void GraphSetViewport(uint16_t screen_id, uint16_t control_id, int16_t x_offset, uint16_t x_mul, int16_t y_offset, uint16_t y_mul);
		void BatchBegin(uint16_t screen_id); // 开始批量更新 screen_id 画面ID

		/*!
		 *  \brief     批量更新按钮控件
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void BatchSetButtonValue(uint16_t control_id, uint8_t state);

		/*!
		 *  \brief     批量更新进度条控件
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void BatchSetProgressValue(uint16_t control_id, uint32_t value);

		void Set_AngleProgress(uint16_t screen_id, uint16_t control_id, uint16_t start, uint16_t end);

		/*!
		 *  \brief     批量更新滑动条控件
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void BatchSetSliderValue(uint16_t control_id, uint32_t value);

		/*!
		 *  \brief     批量更新仪表控件
		 *  \param  control_id 控件ID
		 *  \param  value 数值
		 */
		void BatchSetMeterValue(uint16_t control_id, uint32_t value);

		/*!
		 *  \brief     批量更新文本控件
		 *  \param  control_id 控件ID
		 *  \param  strings 字符串
		 */
		void BatchSetText(uint16_t control_id, uint8_t *strings);

		/*!
		 *  \brief     批量更新动画\图标控件
		 *  \param  control_id 控件ID
		 *  \param  frame_id 帧ID
		 */
		void BatchSetFrame(uint16_t control_id, uint16_t frame_id);
		void BatchEnd(void); // 结束批量更新

		/*!
		 *  \brief     设置倒计时控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  timeout 倒计时(秒)
		 */
		void SeTimer(uint16_t screen_id, uint16_t control_id, uint32_t timeout);

		/*!
		 *  \brief     开启倒计时控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void StartTimer(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     停止倒计时控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void StopTimer(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     暂停倒计时控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 */
		void PauseTimer(uint16_t screen_id, uint16_t control_id);

		/*!
		 *  \brief     设置控件背景色
		 *  \details  支持控件：进度条、文本
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  color 背景色
		 */
		void SetControlBackColor(uint16_t screen_id, uint16_t control_id, uint16_t color);

		/*!
		 *  \brief     设置控件前景色
		 * \details  支持控件：进度条
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  color 前景色
		 */
		void SetControlForeColor(uint16_t screen_id, uint16_t control_id, uint16_t color);

		/*!
		 *  \brief     显示\隐藏弹出菜单控件
		 *  \param  screen_id 画面ID
		 *  \param  control_id 控件ID
		 *  \param  show 是否显示，为0时focus_control_id无效
		 *  \param  focus_control_id 关联的文本控件(菜单控件的内容输出到文本控件)
		 */
		void ShowPopupMenu(uint16_t screen_id, uint16_t control_id, uint8_t show, uint16_t focus_control_id);

		/*!
		 *  \brief     显示\隐藏系统键盘
		 *  \param  show 0隐藏，1显示
		 *  \param  x 键盘显示位置X坐标
		 *  \param  y 键盘显示位置Y坐标
		 *  \param  type 0小键盘，1全键盘
		 *  \param  option 0正常字符，1密码，2时间设置
		 *  \param  max_len 键盘录入字符长度限制
		 */
		void DataList_add(uint16_t screen_id, uint16_t control_id, uint8_t *str);								// 添加数据列表控件数据
		void DataList_offset(uint16_t screen_id, uint16_t control_id, uint16_t Offset);							// 设置记录偏移
		void DataList_readone(uint16_t screen_id, uint16_t control_id, uint16_t Pos);							// 读取一行数据
		void DataList_clear(uint16_t screen_id, uint16_t control_id);											// 清除数据列表
		void DataList_revise(uint16_t screen_id, uint16_t control_id, uint16_t Pos, uint8_t *str);				// 修改一条数据
		void DataList_insert(uint16_t screen_id, uint16_t control_id, uint16_t Pos, uint8_t *str);				// 插入一条数据
		void DataList_delete(uint16_t screen_id, uint16_t control_id, uint16_t Pos);							// 删除一条数据
		void DataList_intoSD(uint16_t screen_id, uint16_t control_id);											// 导出到SD卡里
		void ShowKeyboard(uint8_t show, uint16_t x, uint16_t y, uint8_t type, uint8_t option, uint8_t max_len); // 显示键盘
		void SetRTCTime(uint8_t Y, uint8_t M, uint8_t D, uint8_t H, uint8_t Min, uint8_t S, uint8_t W);			// 设置时间
		void ProcessMessage(PCTRL_MSG msg, uint16_t size);
		void Cmd_process(void); // 数据处理
	};

#ifdef __cplusplus
}
#endif

#endif
