/************************************************************
**文件名：dacai.cpp
**功  能：大彩屏串口处理
**作  者：YH
**时  间：2019.7.14
*************************************************************/
#include "dacai.h"
#include "RanseMsg.h"
#include "FengpianMsg.h"
extern FengWork MyFengWok;      //封片机操作
/*************************************************************
*
*入栈
*************************************************************/
void DACAI::queue_push(uint8_t _data)
{
    uint8_t pos = (que._head + 1) % CMD_MAX_SIZE;
    if (pos != que._tail)//非满状态
    {
        que._data[que._head] = _data;
        que._head = pos;
    }
}

/*************************************************************
*
*从队列中取一个数据
*************************************************************/
void DACAI::queue_pop(uint8_t* _data)
{
    if (que._tail != que._head)//非空状态
    {
        *_data = que._data[que._tail];
        que._tail = (que._tail + 1) % CMD_MAX_SIZE;
    }
}

/*************************************************************
*
*获取队列中有效数据个数
*************************************************************/
uint8_t DACAI::queue_size(void)
{
    //	return ((que._head+QUEUE_MAX_SIZE-que._tail)%QUEUE_MAX_SIZE);	
    return ((que._head == que._tail) ? 0 : 1);
}

/*************************************************************
*初始化入口函数
*
*************************************************************/
void DACAI::begin(Uart* pt)
{
    size = 0;
    que._head = 0;
    que._tail = 0;
    cmd_pos = 0;
    cmd_state = 0;
    current_screen_id = 0;
    UseUart = pt;
}

/*************************************************************
*取一帧数据
*返回数据长度
*************************************************************/
static uint8_t CmdData;       //命令数据
uint8_t DACAI::queue_find_cmd(uint8_t* buffer)
{
    uint8_t cmd_size = 0;
    uint8_t _data = 0;
    while (queue_size() > 0)
    {
        //取一个数据
        queue_pop(&_data);
        CmdData++;
        if (cmd_pos == 0 && _data != CMD_HEAD)//指令第一个字节必须是帧头，否则跳过
            continue;
        if (cmd_pos < CMD_MAX_SIZE)//防止缓冲区溢出
            buffer[cmd_pos++] = _data;
        cmd_state = ((cmd_state << 8) | _data);//拼接最后4个字节，组成一个32位整数
        //最后4个字节与帧尾匹配，得到完整帧
        if (cmd_state == CMD_TAIL)
        {
            cmd_size = cmd_pos; //指令字节长度
            cmd_state = 0;  //重新检测帧尾巴
            cmd_pos = 0; //复位指令指针
            return cmd_size;
        }
    }
    return 0;//没有形成完整的一帧
}

void DACAI::SetHandShake(void)   //握手指令
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x00;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::ReadRTCTime(void)  //读取时间
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x82;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetFcolor(uint16_t color)  //设置前景色
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x41;
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetBcolor(uint16_t color) //设置背景色
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x42;
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::ColorPicker(uint8_t mode, uint16_t x, uint16_t y)//设置过滤
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xA3;
    tx_buff[longth++] = mode;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::GUI_CleanScreen(void)  //清空显示
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x01;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetTextSpace(uint8_t x_w, uint8_t y_w)//
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x43;
    tx_buff[longth++] = x_w;
    tx_buff[longth++] = y_w;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
 *  \brief  设置文字显示限制
 *  \param  enable 是否启用限制
 *  \param  width 宽度
 *  \param  height 高度
 */
void DACAI::SetFont_Region(uint8_t enable, uint16_t width, uint16_t height)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x45;
    tx_buff[longth++] = enable;
    tx_buff[longth++] = (uint8_t)((width >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(width & 0x00ff);
    tx_buff[longth++] = (uint8_t)((height >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(height & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
 *  \brief  设置过滤色
 *  \param  fillcolor_dwon 颜色下界
 *  \param  fillcolor_up 颜色上界
 */
void DACAI::SetFilterColor(uint16_t fillcolor_dwon, uint16_t fillcolor_up)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x44;
    tx_buff[longth++] = (uint8_t)((fillcolor_dwon >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(fillcolor_dwon & 0x00ff);
    tx_buff[longth++] = (uint8_t)((fillcolor_up >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(fillcolor_up & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
 *  \brief  设置过滤色
 *  \param  x 位置X坐标
 *  \param  y 位置Y坐标
 *  \param  back 颜色上界
 *  \param  font 字体
 *  \param  strings 字符串内容
 */
void DACAI::DisText(uint16_t x, uint16_t y, uint8_t back, uint8_t font, uint8_t* strings)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x20;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = back;
    tx_buff[longth++] = font;
    while (*strings)
    {
        tx_buff[longth++] = *strings;
        strings++;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
 *  \brief    显示光标
 *  \param  enable 是否显示
 *  \param  x 位置X坐标
 *  \param  y 位置Y坐标
 *  \param  width 宽度
 *  \param  height 高度
 */
void DACAI::DisCursor(uint8_t enable, uint16_t x, uint16_t y, uint8_t width, uint8_t height)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x21;
    tx_buff[longth++] = enable;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = width;
    tx_buff[longth++] = height;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief      显示全屏图片
*  \param  image_id 图片索引
*  \param  masken 是否启用透明掩码
*/
void DACAI::DisFull_Image(uint16_t image_id, uint8_t masken)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x31;
    tx_buff[longth++] = (uint8_t)((image_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_id & 0x00ff);
    tx_buff[longth++] = masken;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      指定位置显示图片
*  \param  x 位置X坐标
*  \param  y 位置Y坐标
*  \param  image_id 图片索引
*  \param  masken 是否启用透明掩码
*/
void DACAI::DisArea_Image(uint16_t x, uint16_t y, uint16_t image_id, uint8_t masken)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x32;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_id & 0x00ff);
    tx_buff[longth++] = masken;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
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
void DACAI::DisCut_Image(uint16_t x, uint16_t y, uint16_t image_id, uint16_t image_x, uint16_t image_y, uint16_t image_l, uint16_t image_w, uint8_t masken)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x33;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_l >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_l & 0x00ff);
    tx_buff[longth++] = (uint8_t)((image_w >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(image_w & 0x00ff);
    tx_buff[longth++] = masken;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
 *  \brief      显示GIF动画
 *  \param  x 位置X坐标
 *  \param  y 位置Y坐标
 *  \param  flashimage_id 图片索引
 *  \param  enable 是否显示
 *  \param  playnum 播放次数
 */
void DACAI::DisFlashImage(uint16_t x, uint16_t y, uint16_t flashimage_id, uint8_t enable, uint8_t playnum)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x80;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((flashimage_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(flashimage_id & 0x00ff);
    tx_buff[longth++] = enable;
    tx_buff[longth++] = playnum;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画点
*  \param  x 位置X坐标
*  \param  y 位置Y坐标
*/
void DACAI::GUI_Dot(uint16_t x, uint16_t y)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x50;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
 *  \brief      画线
 *  \param  x0 起始位置X坐标
 *  \param  y0 起始位置Y坐标
 *  \param  x1 结束位置X坐标
 *  \param  y1 结束位置Y坐标
 */
void DACAI::GUI_Line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x51;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画折线
*  \param  mode 模式
*  \param  dot 数据点
*  \param  dot_cnt 点数
*/
void DACAI::GUI_ConDots(uint8_t mode, uint16_t* dot, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x63;
    tx_buff[longth++] = mode;
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::GUI_ConSpaceDots(uint16_t x, uint16_t x_space, uint16_t* dot_y, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x59;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x_space >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x_space & 0x00ff);
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot_y[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot_y[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}

void DACAI::GUI_FcolorConOffsetDots(uint16_t x, uint16_t y, uint16_t* dot_offset, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x75;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot_offset[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot_offset[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::GUI_BcolorConOffsetDots(uint16_t x, uint16_t y, uint8_t* dot_offset, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x76;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot_offset[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot_offset[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}

void DACAI::SetPowerSaving(uint8_t enable, uint8_t bl_off_level, uint8_t bl_on_level, uint8_t  bl_on_time)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x77;
    tx_buff[longth++] = enable;
    tx_buff[longth++] = bl_off_level;
    tx_buff[longth++] = bl_on_level;
    tx_buff[longth++] = bl_on_time;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::GUI_FcolorConDots(uint16_t* dot, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x68;
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::GUI_BcolorConDots(uint16_t* dot, uint16_t dot_cnt)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x69;
    for (i = 0; i < dot_cnt; i++)
    {
        tx_buff[longth++] = (uint8_t)((dot[i] >> 8) & 0x00ff);
        tx_buff[longth++] = (uint8_t)(dot[i] & 0x00ff);
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
 *  \brief      画空心圆
 *  \param  x0 圆心位置X坐标
 *  \param  y0 圆心位置Y坐标
 *  \param  r 半径
 */
void DACAI::GUI_Circle(uint16_t x, uint16_t y, uint16_t r)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x52;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((r >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(r & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画实心圆
*  \param  x0 圆心位置X坐标
*  \param  y0 圆心位置Y坐标
*  \param  r 半径
*/
void DACAI::GUI_CircleFill(uint16_t x, uint16_t y, uint16_t r)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x53;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((r >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(r & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画弧线
*  \param  x0 圆心位置X坐标
*  \param  y0 圆心位置Y坐标
*  \param  r 半径
*  \param  sa 起始角度
*  \param  ea 终止角度
*/
void DACAI::GUI_Arc(uint16_t x, uint16_t y, uint16_t r, uint16_t sa, uint16_t ea)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x67;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((r >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(r & 0x00ff);
    tx_buff[longth++] = (uint8_t)((sa >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(sa & 0x00ff);
    tx_buff[longth++] = (uint8_t)((ea >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(ea & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief      画空心矩形
*  \param  x0 起始位置X坐标
*  \param  y0 起始位置Y坐标
*  \param  x1 结束位置X坐标
*  \param  y1 结束位置Y坐标
*/
void DACAI::GUI_Rectangle(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x54;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画实心矩形
*  \param  x0 起始位置X坐标
*  \param  y0 起始位置Y坐标
*  \param  x1 结束位置X坐标
*  \param  y1 结束位置Y坐标
*/
void DACAI::GUI_RectangleFill(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x55;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画空心椭圆
*  \param  x0 起始位置X坐标
*  \param  y0 起始位置Y坐标
*  \param  x1 结束位置X坐标
*  \param  y1 结束位置Y坐标
*/
void DACAI::GUI_Ellipse(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x56;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      画实心椭圆
*  \param  x0 起始位置X坐标
*  \param  y0 起始位置Y坐标
*  \param  x1 结束位置X坐标
*  \param  y1 结束位置Y坐标
*/
void DACAI::GUI_EllipseFill(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x57;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//背光亮度 0-255最暗
void DACAI::SetBackLight(uint8_t light_level)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x60;
    tx_buff[longth++] = light_level;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//蜂鸣器设置 time 持续时间(毫秒单位)
void DACAI::SetBuzzer(uint8_t time)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x61;
    tx_buff[longth++] = time;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}

void DACAI::GUI_AreaInycolor(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x65;
    tx_buff[longth++] = (uint8_t)((x0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y0 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y0 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y1 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief   触摸屏设置
*  \param enable 触摸使能
*  \param beep_on 触摸蜂鸣器
*  \param work_mode 触摸工作模式：0按下就上传，1松开才上传，2不断上传坐标值，3按下和松开均上传数据
*  \param press_calibration 连续点击触摸屏20下校准触摸屏：0禁用，1启用
*/
void DACAI::SetTouchPaneOption(uint8_t enbale, uint8_t beep_on, uint8_t work_mode, uint8_t press_calibration)
{
    uint8_t options = 0;

    if (enbale)
        options |= 0x01;
    if (beep_on)
        options |= 0x02;
    if (work_mode)
        options |= (work_mode << 2);
    if (press_calibration)
        options |= (press_calibration << 5);

    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x70;
    tx_buff[longth++] = options;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//校准触摸屏
void DACAI::CalibrateTouchPane(void)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x72;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//触摸屏测试
void DACAI::TestTouchPane(void)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x73;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
//锁定设备配置，锁定之后需要解锁，才能修改波特率、触摸屏、蜂鸣器工作方式
void DACAI::LockDeviceConfig(void)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x09;
    tx_buff[longth++] = 0xDE;
    tx_buff[longth++] = 0xED;
    tx_buff[longth++] = 0x13;
    tx_buff[longth++] = 0x31;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//解锁设备配置
void DACAI::UnlockDeviceConfig(void)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x08;
    tx_buff[longth++] = 0xA5;
    tx_buff[longth++] = 0x5A;
    tx_buff[longth++] = 0x5F;
    tx_buff[longth++] = 0xF5;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//修改串口屏的波特率
void DACAI::SetCommBps(uint8_t option)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xA0;
    tx_buff[longth++] = option;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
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
void DACAI::WriteLayer(uint8_t layer)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xA1;
    tx_buff[longth++] = layer;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief      设置当前显示图层
*  \param  layer 图层编号
*/
void DACAI::DisplyLayer(uint8_t layer)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xA2;
    tx_buff[longth++] = layer;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      拷贝图层
*  \param  src_layer 原始图层
*  \param  dest_layer 目标图层
*/
void DACAI::CopyLayer(uint8_t src_layer, uint8_t dest_layer)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xA4;
    tx_buff[longth++] = src_layer;
    tx_buff[longth++] = dest_layer;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      清除图层，使图层变成透明
*  \param  layer 图层编号
*/
void DACAI::ClearLayer(uint8_t layer)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x05;
    tx_buff[longth++] = layer;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}

void DACAI::GUI_DispRTC(uint8_t enable, uint8_t mode, uint8_t font, uint16_t color, uint16_t x, uint16_t y)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x85;
    tx_buff[longth++] = enable;
    tx_buff[longth++] = mode;
    tx_buff[longth++] = font;
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief  写数据到串口屏用户存储区
*  \param  startAddress 起始地址
*  \param  length 字节数
*  \param  _data 待写入的数据
*/
void DACAI::WriteUserFlash(uint32_t startAddress, uint16_t length, uint8_t* _data)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x87;
    tx_buff[longth++] = (uint8_t)((startAddress >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((startAddress >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((startAddress >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(startAddress & 0x000000FF);
    for (i = 0; i < length; i++)
    {
        tx_buff[longth++] = _data[i];
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief  从串口屏用户存储区读取数据
*  \param  startAddress 起始地址
*  \param  length 字节数
*/
void DACAI::ReadUserFlash(uint32_t startAddress, uint16_t length)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x88;
    tx_buff[longth++] = (uint8_t)((startAddress >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((startAddress >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((startAddress >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(startAddress & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((length >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(length & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
// 获取当前画面
void DACAI::GetScreen(void)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 01;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
// 设置当前画面
void DACAI::SetScreen(uint16_t screen_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x00;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

/*!
*  \brief     禁用\启用画面更新
*  \details 禁用\启用一般成对使用，用于避免闪烁、提高刷新速度
*  \details 用法：
*	\details SetScreenUpdateEnable(0);//禁止更新
*	\details 一系列更新画面的指令
*	\details SetScreenUpdateEnable(1);//立即更新
*  \param  enable 0禁用，1启用
*/
void DACAI::SetScreenUpdateEnable(uint8_t enable)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB3;
    tx_buff[longth++] = enable;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     设置控件输入焦点
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  focus 是否具有输入焦点
*/
void DACAI::SetControlFocus(uint16_t screen_id, uint16_t control_id, uint8_t focus)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x02;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = focus;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     显示\隐藏控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  visible 是否显示
*/
void DACAI::SetControlVisiable(uint16_t screen_id, uint16_t control_id, uint8_t visible)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x03;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = visible;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     设置触摸控件使能
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  enable 控件是否使能
*/
void DACAI::SetControlEnable(uint16_t screen_id, uint16_t control_id, uint8_t enable)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x04;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = enable;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     获取控件值
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::GetControlValue(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x11;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     设置按钮状态
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  value 按钮状态
*/
void DACAI::SetButtonValue(uint16_t screen_id, uint16_t control_id, uint8_t state)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = state;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     设置文本值
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  str 文本值
*/
void DACAI::SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t* str)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    while (*str)
    {
        tx_buff[longth++] = *str;
        str++;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t* str, uint8_t Longth)
{
    uint8_t i = 0;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    for (i = 0; i < Longth; i++)
    {
        if (*str)
        {
            tx_buff[longth++] = *str++;
        }
        else
        {
            break;
        }
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetTextValue(uint16_t screen_id, uint16_t control_id, uint16_t codeA, uint16_t codeB, uint8_t* str)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    while (*str)
    {
        tx_buff[longth++] = *str;
        str++;
    }
    if (codeA > 999)
    {
        tx_buff[longth++] = codeA % 10000 / 1000 + 0x30;
        tx_buff[longth++] = codeA % 1000 / 100 + 0x30;
        tx_buff[longth++] = codeA % 100 / 10 + 0x30;
        tx_buff[longth++] = codeA % 10 + 0x30;
    }
    else if (codeA > 99)
    {
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = codeA % 1000 / 100 + 0x30;
        tx_buff[longth++] = codeA % 100 / 10 + 0x30;
        tx_buff[longth++] = codeA % 10 + 0x30;
    }
    else if (codeA > 9)
    {
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = codeA % 100 / 10 + 0x30;
        tx_buff[longth++] = codeA % 10 + 0x30;
    }
    else
    {
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = codeA % 10 + 0x30;
    }
    if (codeB > 99)
    {
        tx_buff[longth++] = codeB % 1000 / 100 + 0x30;
        tx_buff[longth++] = codeB % 100 / 10 + 0x30;
        tx_buff[longth++] = codeB % 10 + 0x30;
    }
    else if (codeB > 9)
    {
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = codeB % 100 / 10 + 0x30;
        tx_buff[longth++] = codeB % 10 + 0x30;
    }
    else
    {
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = 0x30;
        tx_buff[longth++] = codeB % 10 + 0x30;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}

void DACAI::SetTextValue(uint16_t screen_id, uint16_t control_id, int16_t value)
{
    uint8_t i, tempS[6];
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);

    Num2Str(tempS, value);//数字转字符串
    i = 0;
    while (tempS[i])
    {
        tx_buff[longth++] = tempS[i++];
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}


void DACAI::SetTextValue1(uint16_t screen_id, uint16_t control_id, uint16_t value)
{
    uint8_t i, tempS[6];
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);

    Num2Str1(tempS, value);//数字转字符串
    i = 0;
    while (tempS[i])
    {
        tx_buff[longth++] = tempS[i++];
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      设置进度值
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::SetProgressValue(uint16_t screen_id, uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     设置仪表值
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::SetMeterValue(uint16_t screen_id, uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      设置滑动条
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::SetSliderValue(uint16_t screen_id, uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief      设置选择控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  item 当前选项
*/
void DACAI::SetSelectorValue(uint16_t screen_id, uint16_t control_id, uint8_t item)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x10;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = item;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
     *  \brief      开始播放动画
     *  \param  screen_id 画面ID
     *  \param  control_id 控件ID
     */
void DACAI::AnimationStart(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x20;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      停止播放动画
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::AnimationStop(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x21;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief      暂停播放动画
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::AnimationPause(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x22;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     播放制定帧
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  frame_id 帧ID
*/
void DACAI::AnimationPlayFrame(uint16_t screen_id, uint16_t control_id, uint8_t frame_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x23;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = frame_id;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
 *  \brief     播放上一帧
 *  \param  screen_id 画面ID
 *  \param  control_id 控件ID
 */
void DACAI::AnimationPlayPrev(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x24;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     播放下一帧
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::AnimationPlayNext(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x25;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     曲线控件-添加通道
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  channel 通道号
*  \param  color 颜色
*/
void DACAI::GraphChannelAdd(uint16_t screen_id, uint16_t control_id, uint8_t channel, uint16_t color)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x30;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = channel;
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     曲线控件-删除通道
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  channel 通道号
*/
void DACAI::GraphChannelDel(uint16_t screen_id, uint16_t control_id, uint8_t channel)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x31;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = channel;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     曲线控件-添加数据
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  channel 通道号
*  \param  pData 曲线数据
*  \param  nDataLen 数据个数
*/
void DACAI::GraphChannelDataAdd(uint16_t screen_id, uint16_t control_id, uint8_t channel, uint8_t* pData, uint16_t nDataLen)
{
    uint8_t i;
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x32;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = channel;
    tx_buff[longth++] = (uint8_t)((nDataLen >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(nDataLen & 0x00ff);
    for (i = 0; i < nDataLen; i++)
    {
        tx_buff[longth++] = pData[i];
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     曲线控件-清除数据
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  channel 通道号
*/
void DACAI::GraphChannelDataClear(uint16_t screen_id, uint16_t control_id, uint8_t channel)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x33;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = channel;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     曲线控件-设置视图窗口
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  x_offset 水平偏移
*  \param  x_mul 水平缩放系数
*  \param  y_offset 垂直偏移
*  \param  y_mul 垂直缩放系数
*/
void DACAI::GraphSetViewport(uint16_t screen_id, uint16_t control_id, int16_t x_offset, uint16_t x_mul, int16_t y_offset, uint16_t y_mul)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x34;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x_offset >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x_offset & 0x00ff);
    tx_buff[longth++] = (uint8_t)((x_mul >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x_mul & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y_offset >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y_offset & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y_mul >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y_mul & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//开始批量更新 screen_id 画面ID
void DACAI::BatchBegin(uint16_t screen_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x12;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     批量更新按钮控件
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::BatchSetButtonValue(uint16_t control_id, uint8_t state)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((1 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(1 & 0x00ff);
    tx_buff[longth++] = state;
    UseUart->Write(tx_buff, longth);//发送数据
}

/*!
*  \brief     批量更新进度条控件
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::BatchSetProgressValue(uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((4 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(4 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     批量更新滑动条控件
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::BatchSetSliderValue(uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((4 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(4 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     批量更新仪表控件
*  \param  control_id 控件ID
*  \param  value 数值
*/
void DACAI::BatchSetMeterValue(uint16_t control_id, uint32_t value)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((4 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(4 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((value >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((value >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(value & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
uint32_t DACAI::GetStringLen(uint8_t* str)
{
    uint8_t* p = str;
    while (*str)
    {
        str++;
    }

    return (str - p);
}
/*!
*  \brief     批量更新文本控件
*  \param  control_id 控件ID
*  \param  strings 字符串
*/
void DACAI::BatchSetText(uint16_t control_id, uint8_t* strings)
{
    uint16_t i;
    longth = 0;
    i = GetStringLen(strings);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((i >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(i & 0x00ff);
    while (*strings)
    {
        tx_buff[longth++] = *strings;
        strings++;
    }
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     批量更新动画\图标控件
*  \param  control_id 控件ID
*  \param  frame_id 帧ID
*/
void DACAI::BatchSetFrame(uint16_t control_id, uint16_t frame_id)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((2 >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(2 & 0x00ff);
    tx_buff[longth++] = (uint8_t)((frame_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(frame_id & 0x00ff);
    UseUart->Write(tx_buff, longth);//发送数据
}
//结束批量更新
void DACAI::BatchEnd(void)
{
    longth = 0;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     设置倒计时控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  timeout 倒计时(秒)
*/
void DACAI::SeTimer(uint16_t screen_id, uint16_t control_id, uint32_t timeout)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x40;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((timeout >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((timeout >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((timeout >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(timeout & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     开启倒计时控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::StartTimer(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x41;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     停止倒计时控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::StopTimer(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x42;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     暂停倒计时控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*/
void DACAI::PauseTimer(uint16_t screen_id, uint16_t control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x44;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     设置控件背景色
*  \details  支持控件：进度条、文本
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  color 背景色
*/
void DACAI::SetControlBackColor(uint16_t screen_id, uint16_t control_id, uint16_t color)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x18;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     设置控件前景色
* \details  支持控件：进度条
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  color 前景色
*/
void DACAI::SetControlForeColor(uint16_t screen_id, uint16_t control_id, uint16_t color)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x19;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((color >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(color & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
/*!
*  \brief     显示\隐藏弹出菜单控件
*  \param  screen_id 画面ID
*  \param  control_id 控件ID
*  \param  show 是否显示，为0时focus_control_id无效
*  \param  focus_control_id 关联的文本控件(菜单控件的内容输出到文本控件)
*/
void DACAI::ShowPopupMenu(uint16_t screen_id, uint16_t control_id, uint8_t show, uint16_t focus_control_id)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x13;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = show;
    tx_buff[longth++] = (uint8_t)((focus_control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(focus_control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/*!
*  \brief     显示\隐藏系统键盘
*  \param  show 0隐藏，1显示
*  \param  x 键盘显示位置X坐标
*  \param  y 键盘显示位置Y坐标
*  \param  type 0小键盘，1全键盘
*  \param  option 0正常字符，1密码，2时间设置
*  \param  max_len 键盘录入字符长度限制
*/
void DACAI::ShowKeyboard(uint8_t show, uint16_t x, uint16_t y, uint8_t type, uint8_t option, uint8_t max_len)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x86;
    tx_buff[longth++] = show;
    tx_buff[longth++] = (uint8_t)((x >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(x & 0x00ff);
    tx_buff[longth++] = (uint8_t)((y >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(y & 0x00ff);
    tx_buff[longth++] = type;
    tx_buff[longth++] = option;
    tx_buff[longth++] = max_len;
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//设置时间	
void DACAI::SetRTCTime(uint8_t Y, uint8_t M, uint8_t D, uint8_t H, uint8_t Min, uint8_t S, uint8_t W)
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0x81;
    tx_buff[longth++] = (S / 10) * 16 + (S % 10);
    tx_buff[longth++] = (Min / 10) * 16 + (Min % 10);
    tx_buff[longth++] = (H / 10) * 16 + (H % 10);
    tx_buff[longth++] = ((D + 1) / 10) * 16 + ((D + 1) % 10);
    if (W == 6)
    {
        tx_buff[longth++] = 0x00;
    }
    else
    {
        tx_buff[longth++] = ((W + 1) / 10) * 16 + ((W + 1) % 10);
    }
    tx_buff[longth++] = ((M + 1) / 10) * 16 + ((M + 1) % 10);
    tx_buff[longth++] = ((Y + 17) / 10) * 16 + ((Y + 17) % 10);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//添加数据列表数据
void DACAI::DataList_add(uint16_t screen_id, uint16_t control_id, uint8_t* str)//添加历史记录
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x52;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    while (*str)
    {
        tx_buff[longth++] = *str;
        str++;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//清除数据列表
void DACAI::DataList_clear(uint16_t screen_id, uint16_t control_id)//清除历史记录 选择了是否存储才管用
{
    longth = 0;
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x53;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//设置记录偏移
void DACAI::DataList_offset(uint16_t screen_id, uint16_t control_id, uint16_t Offset)//设置记录偏移 滚动条位置
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x54;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((Offset >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(Offset & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
//读取一行数据
void DACAI::DataList_readone(uint16_t screen_id, uint16_t control_id, uint16_t Pos)//读取一行数据
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x56;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((Pos >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(Pos & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据	
}
//修改一条数据
void DACAI::DataList_revise(uint16_t screen_id, uint16_t control_id, uint16_t Pos, uint8_t* str)//修改一条数据
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x57;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((Pos >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(Pos & 0x00ff);
    while (*str)
    {
        tx_buff[longth++] = *str;
        str++;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//删除一条数据
void DACAI::DataList_delete(uint16_t screen_id, uint16_t control_id, uint16_t Pos)//删除一条数据
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x58;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((Pos >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(Pos & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//插入一条数据
void DACAI::DataList_insert(uint16_t screen_id, uint16_t control_id, uint16_t Pos, uint8_t* str)//插入一条数据
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x59;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((Pos >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(Pos & 0x00ff);
    while (*str)
    {
        tx_buff[longth++] = *str;
        str++;
    }
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
//将日志导出到SD卡中
void DACAI::DataList_intoSD(uint16_t screen_id, uint16_t control_id)//导出到SD卡里
{
    tx_buff[longth++] = CMD_HEAD;
    tx_buff[longth++] = 0xB1;
    tx_buff[longth++] = 0x5C;
    tx_buff[longth++] = (uint8_t)((screen_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(screen_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((control_id >> 8) & 0x00ff);
    tx_buff[longth++] = (uint8_t)(control_id & 0x00ff);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 24) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 16) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)((CMD_TAIL >> 8) & 0x000000FF);
    tx_buff[longth++] = (uint8_t)(CMD_TAIL & 0x000000FF);
    UseUart->Write(tx_buff, longth);//发送数据
}
/**********************************
*字符串提取
**********************************/
uint8_t DACAI::ExtractStr(uint8_t* pA, uint8_t* pB)
{
    uint8_t i;
    for (i = 0; i < CMD_MAX_SIZE; i++)
    {
        pB[i] = 0x00;
    }
    while (*pA)
    {
        *pB++ = *pA++;
    }
    *pB = 0x00;
    return 0;
}
uint8_t DACAI::ExtractStr(uint8_t* pA, uint8_t* pB, uint8_t Num)
{
    uint8_t i;

    for (i = 0; i < Num; i++)
    {
        pB[i] = 0x00;
    }
    for (i = 0; i < Num; i++)
    {
        if (pA[i] > 0x00)
        {
            pB[i] = pA[i];
        }
        else
        {
            pB[i] = 0x00;
            break;//遇到0退出
        }
    }
    return 0;
}
/**********************************
*字符串转数字 区分正负号
**********************************/
int32_t DACAI::Str2Num(const uint8_t* pt)
{
    if (pt == NULL) return 0;

    int32_t temp = 0;
    bool neg = false;

    if (*pt == (uint8_t)'-') {
        neg = true;
        pt++;
    }

    while (*pt) {
        if (*pt >= (uint8_t)'0' && *pt <= (uint8_t)'9') {
            int digit = *pt - (uint8_t)'0';
            // 判断溢出：temp > (INT32_MAX - digit) / 10
            if (temp > (0x7FFFFFFF - digit) / 10) {
                // INT32_MIN 用 (-0x7FFFFFFF - 1) 表示，避免 +1 溢出
                return neg ? (-0x7FFFFFFF - 1) : 0x7FFFFFFF;
            }
            temp = temp * 10 + digit;
        }
        pt++;
    }

    return neg ? -temp : temp;
}
void DACAI::Str2Num(uint8_t* pt, uint32_t* Num)
{
    uint32_t temp = 0;

    while (*pt)
    {
        if ((*pt >= 0x30) && (*pt <= 0x39))
        {
            temp *= 10;
            temp += *pt - 0x30;
        }
        pt++;
    }
    *Num = temp;
}
/**********************************
*数字转字符串
**********************************/
void DACAI::Num2Str(uint8_t* pt, int16_t Num)
{
    int16_t Temp;

    if (Num >= 0)
    {
        Temp = Num;
    }
    else
    {
        Temp = -Num;
        *pt++ = '-';
    }

    if (Temp >= 10000)
    {
        *pt++ = Temp / 10000 + 0x30;
        *pt++ = Temp % 10000 / 1000 + 0x30;
        *pt++ = Temp % 1000 / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 1000)
    {
        *pt++ = Temp / 1000 + 0x30;
        *pt++ = Temp % 1000 / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 100)
    {
        *pt++ = Temp / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 10)
    {
        *pt++ = Temp / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else
    {
        *pt++ = Temp + 0x30;
        *pt++ = 0x00;
    }
}
/**********************************
*数字转字符串 无符号
**********************************/
void DACAI::Num2Str1(uint8_t* pt, uint16_t Num)
{
    uint16_t Temp;
    Temp = Num;
    if (Temp >= 10000)
    {
        *pt++ = Temp / 10000 + 0x30;
        *pt++ = Temp % 10000 / 1000 + 0x30;
        *pt++ = Temp % 1000 / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 1000)
    {
        *pt++ = Temp / 1000 + 0x30;
        *pt++ = Temp % 1000 / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 100)
    {
        *pt++ = Temp / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else if (Temp >= 10)
    {
        *pt++ = Temp / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = 0x00;
    }
    else
    {
        *pt++ = Temp + 0x30;
        *pt++ = 0x00;
    }
}
/**********************************
*秒转分钟字符串
**********************************/

void DACAI::Sec2Min(uint8_t* pt, int16_t Num)
{
    int16_t Temp;
    Temp = Num / 60;   //取整
    if (Temp >= 100)     //大于100分钟
    {
        *pt++ = Temp / 100 + 0x30;
        *pt++ = Temp % 100 / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = ':';
    }
    else if (Temp >= 10)
    {
        *pt++ = Temp / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
        *pt++ = ':';
    }
    else
    {
        *pt++ = Temp + 0x30;
        *pt++ = ':';
    }
    Temp = Num % 60;   //求余
    if (Temp >= 10)
    {
        *pt++ = Temp / 10 + 0x30;
        *pt++ = Temp % 10 + 0x30;
    }
    else
    {
        *pt++ = 0x30;
        *pt++ = Temp + 0x30;
    }
}
/**********************************
*字符串叠加
*显示运行信息专用
**********************************/
void DACAI::Date2Date(uint8_t* Out, uint8_t* Run)
{
    longth = 0;
    Out[longth++] = '2';    //年
    Out[longth++] = '0';
    Out[longth++] = Run[0] / 10 + 0x30;    //年
    Out[longth++] = Run[0] % 10 + 0x30;
    Out[longth++] = '-';
    Out[longth++] = Run[1] / 10 + 0x30;    //月
    Out[longth++] = Run[1] % 10 + 0x30;
    Out[longth++] = '-';
    Out[longth++] = Run[2] / 10 + 0x30;    //月
    Out[longth++] = Run[2] % 10 + 0x30;
}
/**********************************
*清空数据
**********************************/
void DACAI::Clear(uint8_t* pt, uint8_t Num)
{
    uint8_t i;
    for (i = 0; i < Num; i++)
    {
        pt[i] = 0x00;
    }
}

/*********************************************************
 *  \brief  消息处理流程
 *  \param
 *  \param
 ********************************************************/
void DACAI::Cmd_process(void)
{
    size = queue_find_cmd(rx_buff); //从缓冲区中获取一条指令 
    if (size > 0 && rx_buff[1] != 0x07)//接收到指令
    {
        CmdData = 0;
        if ((rx_buff[0] == 0xEE) && (rx_buff[1] == 0xEE))
        {
            for (uint8_t i = 1; i < size; i++)
            {
                rx_buff[i] = rx_buff[i + 1];
            }
            size = size - 1;
        }
        ProcessMessage((PCTRL_MSG)rx_buff, size);//指令处理
    }
}

/*********************************************************
 *  \brief  消息处理流程 使用堆栈自动对位
 *  \param msg 待处理消息
 *  \param size 消息长度
 ********************************************************/
void DACAI::ProcessMessage(PCTRL_MSG msg, uint16_t size)
{
    uint8_t cmd_type = msg->cmd_type;//指令类型
    uint8_t ctrl_msg = msg->ctrl_msg;   //消息的类型
    uint8_t control_type = msg->control_type;//控件类型
    uint16_t screen_id = PTR2U16(&msg->screen_id);//画面ID
    uint16_t control_id = PTR2U16(&msg->control_id);//控件ID
    switch (cmd_type)
    {
    case SYSTEM_START_OK://系统启动完成
    {

        break;
    }
    case NOTIFY_READ_RTC://读取RTC时间
    {
        D_Year = (MyDacai.rx_buff[2] >> 4) * 10 + (MyDacai.rx_buff[2] & 0x0F);//年
        D_Month = (MyDacai.rx_buff[3] >> 4) * 10 + (MyDacai.rx_buff[3] & 0x0F);//月
        D_Day = (MyDacai.rx_buff[5] >> 4) * 10 + (MyDacai.rx_buff[5] & 0x0F);//日	
        D_Hour = (MyDacai.rx_buff[6] >> 4) * 10 + (MyDacai.rx_buff[6] & 0x0F);//时	
        D_Min = (MyDacai.rx_buff[7] >> 4) * 10 + (MyDacai.rx_buff[7] & 0x0F);//分
        D_S = (MyDacai.rx_buff[8] >> 4) * 10 + (MyDacai.rx_buff[8] & 0x0F);//秒				
        if ((D_Year != 0xFF) && (D_Year != 0x00))
        {
            TMIER = 1;//时间
            TimeData[0] = D_Year;
            TimeData[1] = D_Month;
            TimeData[2] = D_Day;
            TimeData[3] = D_Hour;
            TimeData[4] = D_Min;
            TimeData[5] = D_S;
            SetNowTM.second = (MyDacai.rx_buff[8] >> 4) * 10 + (MyDacai.rx_buff[8] & 0x0F);      //秒
            SetNowTM.minute = (MyDacai.rx_buff[7] >> 4) * 10 + (MyDacai.rx_buff[7] & 0x0F);      //分钟
            SetNowTM.hour = (MyDacai.rx_buff[6] >> 4) * 10 + (MyDacai.rx_buff[6] & 0x0F);        //小时

            SetNowTM.week = (MyDacai.rx_buff[4] >> 4) * 10 + (MyDacai.rx_buff[4] & 0x0F);        //星期

            SetNowTM.day = (MyDacai.rx_buff[5] >> 4) * 10 + (MyDacai.rx_buff[5] & 0x0F);         //日
            SetNowTM.month = (MyDacai.rx_buff[3] >> 4) * 10 + (MyDacai.rx_buff[3] & 0x0F);       //月
            SetNowTM.year = (MyDacai.rx_buff[2] >> 4) * 10 + (MyDacai.rx_buff[2] & 0x0F);        //年
            MYRTC.RTC_Set_Time(&SetNowTM);
        }
        break;
    }
    case NOTIFY_CONTROL:   //控件更新通知
    {
        if (ctrl_msg == MSG_GET_CURRENT_SCREEN)//画面ID变化通知
        {

        }
        else if (ctrl_msg == MSG_FRM_DATA)//图标返回
        {

        }
        else if (ctrl_msg == SD_Flag)    //SD 卡存储
        {
            switch (screen_id)        //画面ID
            {
            case 5:                //历史界面
            {
                if (control_id == 5)  //历史界面
                {
                    MyDacai.SetControlVisiable(5, 6, 1);
                    if (control_type == 0x00)  //表示数据导出成功
                    {
                        MyDacai.SetTextValue(5, 6, (uint8_t*)"数据导出成功！");
                        break;
                    }
                    else
                    {
                        MyDacai.SetTextValue(5, 6, (uint8_t*)"SD卡未检出！");
                        break;
                    }
                }
                break;
            }
            default: break;
            }
        }
        else//其他
        {
            current_screen_id = screen_id;//保存当前所在页面
            switch (control_type)          //控件类型
            {
            case kCtrlButton:          //按钮控件
            {
                switch (screen_id)        //画面ID
                {
                case 0:             //开始界面
                {
                    if (control_id == 1)   //R商标    点胶针脉塔电机没配置0点    立三电机XYZ没配置0点点击R默认这几个电机都完成复位了
                    {
                        MyRst.FLG_RST_DJZD = 0x80;
                        MyRst.FLG_RST_RALL = 0xff;
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    break;
                }
                case 1:                //程序界面
                {
                    if (control_id < 21)  //程序框被按下其他框应处于弹起状态
                    {
                        if (msg->param[1])    //按下时选择
                        {
                            MyRanseMsg.Prog_Index = control_id;    //选择的程序块
                            if (MyRanseMsg.Prog_Select_Flag)
                            {
                                MyRanseMsg.Prog_Select_Flag = 0;      //标志位置0	
                                MyFlag.PRONUM = MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1];  //第几扇区的程序	
                                My_I2C.WriteOneByte(Add_ProNum, MyFlag.PRONUM);//写
                                MyDacai.SetTextValue(4, 15, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name);//显示程序名称
                                MyDacai.SetScreen(4);    //切换设置界面
                            }
                            for (int8_t i = 1; i <= MyRanseMsg.ProgNum; i++)
                            {
                                if (i != control_id)
                                {
                                    MyDacai.SetButtonValue(1, i, 0);
                                }
                            }
                        }
                        else    //弹起
                        {
                            MyRanseMsg.Prog_Index = 0;    //选择的程序编号
                        }
                    }
                    else if (control_id == 81)   //查看程序详情程序界面当前控件值对应的程序
                    {
                        if (MyRanseMsg.Prog_Index > 0)
                        {
                            StepPage = 0;//显示第一页步骤内容
                            if (MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] == 0)
                            {
                                MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] = MyRanseMsg.Prog_Index;
                            }
                            MyRanseMsg.SHowStepList((MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1), StepPage, (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount));
                            //显示第一页
                            //先判断一下名字是否为空，空的话写'XX'
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name[0] == 0xFF)
                            {
                                MyDacai.SetTextValue(14, 5, (uint8_t*)"XX");
                            }
                            else
                            {
                                MyDacai.SetTextValue(14, 5, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name);
                            }
                            MyDacai.SetScreen(14);    //切换界面程序步骤详情
                        }
                    }
                    else if (control_id == 82)  //复制程序
                    {
                        if (!Modify_flag)   //没有程序运行
                        {
                            if (MyRanseMsg.Prog_Index > 0)//如果选择了要复制的程序
                            {
                                //复制程序就是添加程序
                                if (MyRanseMsg.ProgNum < 20)     //判断程序数是否小于总程序数
                                {
                                    MyRanseMsg.ProgNum++;
                                    //先再读取一边选择的按键对应的程序扇区
                                    MyRanseMsg.ProgUniRead(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
                                    for (Tempi = 0; Tempi < 20; Tempi++)   //循环20次
                                    {
                                        MyRanseMsg.ProgUniRead(Tempi);    //读取当前扇区的数据
                                        if (MyRanseMsg.MyProg[Tempi].ProgData.IDVlaue > 21)     //读取当前程序的ID大于21则表示本扇区为空扇区
                                        {
                                            //空的就要			
                                            memcpy(MyRanseMsg.MyProg[Tempi].U8Data, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].U8Data, sizeof(MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].U8Data));
                                            MyRanseMsg.MyProg[Tempi].ProgData.IDVlaue = MyRanseMsg.ProgNum;
                                            MyRanseMsg.ProgUniWrite(Tempi);
                                            //刷新程序列表
                                            MyRanseMsg.DacaiprogRead();
                                            MyDacai.SetScreen(1);//显示
                                            break;
                                        }
                                    }
                                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum, 1);   //按键
                                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 20, 1);  //程序名
                                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 40, 1);  //步数
                                    MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 60, 1);  //时间
                                }
                            }
                        }
                    }

                    else if (control_id == 83) //添加程序
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            //添加程序，ID值是看20个扇区中那个空着，ID值就是多少
                            if (MyRanseMsg.ProgNum < 20)
                            {
                                MyRanseMsg.ProgNum++;
                                for (uint8_t i = 0; i < 20; i++)   //循环20次
                                {
                                    MyRanseMsg.ProgUniRead(i);    //读取当前扇区的数据
                                    if (MyRanseMsg.MyProg[i].ProgData.IDVlaue > 21)     //读取当前程序的ID大于21则表示本扇区为空扇区
                                    {
                                        MyRanseMsg.ProgButton[MyRanseMsg.ProgNum - 1] = i + 1;        //按键代表的第几扇区
                                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.ProgNum - 1] - 1].ProgData.IDVlaue = i + 1;  //选择程序的ID	
                                        break;
                                    }
                                }
                                MyDacai.SetTextValue(1, 20 + MyRanseMsg.ProgNum, (uint8_t*)"Please Set");  //程序名称
                                MyDacai.SetTextValue(1, 40 + MyRanseMsg.ProgNum, (uint8_t*)"   "); //步骤数目
                                MyDacai.SetTextValue(1, 60 + MyRanseMsg.ProgNum, (uint8_t*)"   ");  //步骤总时间																						
                                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum, 1);   //按键
                                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 20, 1);  //程序名
                                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 40, 1);  //步数
                                MyDacai.SetControlVisiable(1, MyRanseMsg.ProgNum + 60, 1);  //时间
                            }
                        }
                    }
                    else if (control_id == 84) //删除程序
                    {
                        if (!Modify_flag)   //没有程序运行
                        {
                            if (DeleProg < 2)
                            {
                                DeleProg++;
                            }
                            else
                            {
                                if (MyRanseMsg.Prog_Index > 0)
                                {
                                    DeleProg = 0;
                                    MyDacai.SetTextValue(1, 20 + MyRanseMsg.Prog_Index, (uint8_t*)"请设置");  //程序名称
                                    MyDacai.SetTextValue(1, 40 + MyRanseMsg.Prog_Index, (uint8_t*)"   "); //步骤数目
                                    MyDacai.SetTextValue(1, 60 + MyRanseMsg.Prog_Index, (uint8_t*)"   ");  //步骤总时间
                                    MyDacai.SetButtonValue(1, MyRanseMsg.Prog_Index, 0);
                                    //先读取选择当前按下的位置对于的ID,删除对应的扇区
                                    My_Flash.W25QXX_Erase_Sector(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);    //擦除当前程序的扇区
                                    //刷新程序列表
                                    MyRanseMsg.DacaiprogRead();
                                    MyRanseMsg.Prog_Index = 0;
                                }
                            }
                        }
                    }
                    else if (control_id == 89)  //程序界面
                    {
                        Pag_Num = 1;
                        DeleProg = 0;
                    }
                    else if (control_id == 85)  //监控界面
                    {
                        Pag_Num = 2;
                        DeleProg = 0;
                    }
                    else if (control_id == 86)  //运行界面
                    {
                        Pag_Num = 3;
                        DeleProg = 0;
                    }
                    else if (control_id == 87)  //设置界面
                    {
                        Pag_Num = 4;
                        DeleProg = 0;
                    }
                    else if (control_id == 88)  //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                        DeleProg = 0;
                    }
                    break;
                }
                case 2:                //监控界面
                {
                    if (control_id < 95 && control_id > 75)  //监控界面的试剂缸被按下时，弹出试剂名称创建将缸的信息填充到显示界面
                    {
                        //没有程序时才可以弹出窗口
                        //将本缸位的信息填充到试剂名称创建界面
                        if (!Modify_flag)
                        {
                            MyRanseMsg.Gang_Index = control_id - 75;       //选择的当前缸位
                            MyDacai.SetTextValue(16, 14, MyRanseMsg.Gang_Index);  //当前缸位
                            MyDacai.SetTextValue(16, 15, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Name);  //当前缸位的试剂名称
                            MyDacai.SetTextValue(16, 16, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].NowUseP);  //当前使用片数
                            MyDacai.SetTextValue(16, 17, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].AllUseP);  //最大使用片数
                            MyDacai.Date2Date(TempData, MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date);
                            MyDacai.SetTextValue(16, 13, TempData);                                 //更换日期	
                            MyDacai.SetScreen(16);
                        }
                    }
                    else if (control_id == 132)  //装载程序
                    {
                        MyRanseMsg.Step = 1;
                        MyRanseMsg.Creat_Ranse();
                    }
                    else if (control_id == 130)  //染色暂停按键
                    {
                        if (msg->param[1] == 0)
                        {
                            Ran_Paused = 3;
                            SetTextValue(18, 2, (uint8_t*)"已运行!");//
                        }
                        else
                        {
                            Ran_Paused = 1;
                            SetTextValue(18, 2, (uint8_t*)"已暂停!");//
                        }
                    }
                    else if (control_id == 128)   //封片开始暂停
                    {
                        if (msg->param[1] == 0)
                        {
                            Feng_Paused = 3;
                            SetTextValue(18, 1, (uint8_t*)"已运行!");//
                            if (Modify_flag == 0)  //没有任务
                            {
                                My485_uart6.Light(0x03);            //蓝灯  
                            }
                            else
                            {
                                My485_uart6.Light(0x02);            //绿灯
                            }
                        }
                        else
                        {
                            Feng_Paused = 1;
                            SetTextValue(18, 1, (uint8_t*)"已暂停!");//
                        }
                    }
                    else if (control_id == 121)  //程序界面
                    {
                        Pag_Num = 1;
                    }
                    else if (control_id == 122)  //监控界面
                    {
                        Pag_Num = 2;
                    }
                    else if (control_id == 135)     //喷胶按键
                    {
                        //								 if(Dj_IN)                    //判断点胶针是否放上
                        //									 {
                        //										if(!MyDly.PQDLY)
                        //										{
                        //											MyDly.PQDLY=1;
                        //										}
                        //										PENJAO(0);          //开始喷胶
                        //										My_BEEP.Blink(5,12,2);//提示一下
                        //										MyDacai.SetButtonValue(2,135,1);//按键按下
                        //									}
                    }
                    else if (control_id == 129)  //取架子
                    {
                        if (JiaQ_IN)
                        {
                            if (((!CarRanZhan) && (!CarZhan)))
                            {
                                if ((MyWork.FLG_Cha_WOK != 1) && (Fengpian_State == 3))    //叉子不在水平位置
                                {
                                    //小车使能
                                    Car_En_Ctrl(1);
                                    EndLed(1);
                                    MyDacai.AnimationPlayFrame(18, 12, 1);     //
                                    MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
                                    CarRanZhan = 0;
                                    Feng_Paused = 0;          //开始
                                    Fengpian_State = 0;         //封片状态置零，叉子到水平位置	
                                    if (Modify_flag == 0)  //没有任务
                                    {
                                        My485_uart6.Light(0x03);            //蓝灯  
                                    }
                                    else
                                    {
                                        My485_uart6.Light(0x02);            //绿灯
                                    }
                                }
                                else
                                {
                                    Car_En_Ctrl(1);
                                    EndLed(1);
                                    MyDacai.AnimationPlayFrame(18, 12, 1);     //
                                    MyDacai.SetTextValue(18, 1, (uint8_t*)"封片信息！");//显示运行信息
                                    //CarRanZhan=0;
                                    Feng_Paused = 0;          //开始
                                    WarningFlag = WarningFlag & 0x01;      //将封片完成报警清空
                                    if (Modify_flag == 0)  //没有任务
                                    {
                                        My485_uart6.Light(0x03);            //蓝灯  
                                    }
                                    else
                                    {
                                        My485_uart6.Light(0x02);            //绿灯
                                    }
                                }
                                if (JiaZiFlag)
                                {
                                    MyDacai.SetScreen(2);//返回监控界面
                                    JiaZiFlag = 0;
                                }
                            }
                        }
                        else  //取架检测位置有信号
                        {
                            JiaZiFlag = 1;
                            MyDacai.SetScreen(21);//提示界面
                        }
                    }
                    else if (control_id == 123)  //运行界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 3;
                    }
                    else if (control_id == 124)  //设置界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 4;
                    }
                    else if (control_id == 125)  //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        Roor1_Flag = 0;
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                    }
                    else if (control_id == 131)    //染色取架   先找出出缸的位置   出缸位置 占用的自己占用的都清空
                    {
                        for (uint8_t i = 0; i < 19; i++)       //循环28个缸
                        {
                            if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"出缸"))   //是出缸
                            {
                                if (MyZhan[i].Zhan || MyZhan[i].InUse)
                                {
                                    MyZhan[i].Zhan = 0;                    //占用清空
                                    MyZhan[i].InUse = 0;
                                    MyDacai.AnimationPlayFrame(2, 1 + i, 0);   //背景清空
                                    MyDacai.SetTextValue(2, 57 + i, (uint8_t*)"  ");   //文字清空	
                                    WarningFlag = WarningFlag & 0x01;      //将封片完成报警清空		
                                    if (Modify_flag == 0)  //没有任务
                                    {
                                        My485_uart6.Light(0x03);            //蓝灯  
                                    }
                                    else
                                    {
                                        My485_uart6.Light(0x02);            //绿灯
                                    }
                                }
                            }
                        }
                    }
                    break;
                }
                case 3:                //运行界面
                {
                    if (control_id == 1)  //程序界面
                    {
                        Pag_Num = 1;
                    }
                    else if (control_id == 2)  //监控界面
                    {
                        Pag_Num = 2;
                    }
                    else if (control_id == 5)  //运行界面
                    {
                        Pag_Num = 3;
                    }
                    else if (control_id == 3)  //设置界面
                    {
                        Pag_Num = 4;
                    }
                    else if (control_id == 4)  //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                    }
                    else if (control_id >= 20 && control_id <= 33)    //撤销按键
                    {
                        Chexiao1 = control_id - 20;
                        if (MyProgRun[Chexiao1].progNum > 0)
                        {
                            TempData[0] = 0xC7;
                            TempData[1] = 0xEB;
                            TempData[2] = 0xCF;
                            TempData[3] = 0xC8;
                            TempData[4] = 0xC8;
                            TempData[5] = 0xA1;
                            TempData[6] = 0xD7;
                            TempData[7] = 0xDF;
                            TempData[8] = (MyProgRun[Chexiao1].nowGang + 1) / 10 + 0x30;
                            TempData[9] = (MyProgRun[Chexiao1].nowGang + 1) % 10 + 0x30;
                            TempData[10] = 0xB8;
                            TempData[11] = 0xD7;
                            TempData[12] = 0xC4;
                            TempData[13] = 0xDA;
                            TempData[14] = 0xB5;
                            TempData[15] = 0xC4;
                            TempData[16] = 0xBC;
                            TempData[17] = 0xDC;
                            TempData[18] = 0xD7;
                            TempData[19] = 0xD3;
                            TempData[20] = '!';
                            TempData[21] = 0x00;
                            //切换到撤销染色提示框
                            SetTextValue(28, 4, TempData);//显示提示信息
                            MyDacai.SetScreen(28);  //切换到程序撤销界面
                        }
                    }
                    break;
                }
                case 4:                //设置界面
                {
                    if (control_id == 2)   //喷胶模式1  A
                    {
                        My_I2C.WriteOneByte(Add_MODE, 0);//写
                    }
                    else if (control_id == 3)  //喷胶模式2  B
                    {
                        My_I2C.WriteOneByte(Add_MODE, 1);//写
                    }
                    else if (control_id == 4)  //喷胶模式3  C
                    {
                        My_I2C.WriteOneByte(Add_MODE, 2);//写
                    }
                    else if (control_id == 5)  //喷胶模式4  D
                    {
                        My_I2C.WriteOneByte(Add_MODE, 3);//写
                    }
                    else if (control_id == 42)  //喷胶模式5  E
                    {
                        My_I2C.WriteOneByte(Add_MODE, 4);//写
                    }
                    else if (control_id == 43)  //喷胶模式6  F
                    {
                        My_I2C.WriteOneByte(Add_MODE, 5);//写
                    }
                    else if (control_id == 10)   //染色程序选择切换到程序界面
                    {
                        MyRanseMsg.Prog_Select_Flag = 1;    //标记一下
                        MyDacai.SetScreen(1);    //切换界面程序
                    }
                    else if (control_id == 37)  //自动染色 是
                    {
                        My_I2C.WriteOneByte(Add_Auto_Ranse, 1);//写
                        //自动染色
                        MyFlag.Auto_Ranse = My_I2C.ReadOneByte(Add_Auto_Ranse);//自动染色
                        MyFlag.PRONUM = My_I2C.ReadOneByte(Add_ProNum);//储存的染色流程
                        if (MyFlag.PRONUM > 21)
                        {
                            MyFlag.PRONUM = 1;
                        }
                    }
                    else if (control_id == 38)  //自动染色 否
                    {
                        My_I2C.WriteOneByte(Add_Auto_Ranse, 0);//写
                        //需要更新一下监控界面缸的状态
                        MyFlag.Auto_Ranse = My_I2C.ReadOneByte(Add_Auto_Ranse);//试剂提醒
                    }
                    else if (control_id == 13)  //试剂提醒是
                    {
                        My_I2C.WriteOneByte(Add_REAWARN, 1);//写
                        //需要更新一下监控界面缸的状态
                        MyFlag.REAWARN = My_I2C.ReadOneByte(Add_REAWARN);//试剂提醒
                        MyRanseMsg.ReadGang_data();     //读取缸位信息更新监控列表
                    }
                    else if (control_id == 14)  //试剂提醒否
                    {
                        My_I2C.WriteOneByte(Add_REAWARN, 0);//写
                        MyFlag.REAWARN = My_I2C.ReadOneByte(Add_REAWARN);//试剂提醒
                        MyRanseMsg.ReadGang_data();     //读取缸位信息更新监控列表
                    }
                    else if (control_id == 18)  //水阀测试开水阀
                    {
                        JINSHUI1(0);    //开水阀
                        Water_OpenFlag = 1;
                    }
                    else if (control_id == 19)  //水阀测试关水阀
                    {
                        JINSHUI1(1);    //关水阀
                        Water_OpenFlag = 0;
                    }
                    else if (control_id == 24)  //开启水流检测  是
                    {
                        MyFlag.CHECKWATER = 1;
                        My_I2C.WriteOneByte(Add_CHECKWATER, 1);//写
                    }
                    else if (control_id == 25)  //开启水流检测  否
                    {
                        MyFlag.CHECKWATER = 0;
                        My_I2C.WriteOneByte(Add_CHECKWATER, 0);//写
                    }
                    else if (control_id == 29)  //警告选择 先读控件状态判断是否按下
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            MyFlag.WARNCLASS = MyFlag.WARNCLASS | 0x02;
                            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS);//写
                            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
                            //报警
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!msg->param[1])  //按键被抬起
                        {
                            MyFlag.WARNCLASS = MyFlag.WARNCLASS & 0x01;
                            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS);//写
                            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
                        }
                    }
                    else if (control_id == 30)  //染色完成选择 先读控件状态判断是否按下
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            MyFlag.WARNCLASS = MyFlag.WARNCLASS | 0x01;
                            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS);//写
                            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
                            //报警
                            SoundMsg.JQCWarn(ERRADRR2);
                        }
                        else if (!msg->param[1])  //按键被抬起
                        {
                            MyFlag.WARNCLASS = MyFlag.WARNCLASS & 0x02;
                            My_I2C.WriteOneByte(Add_WARNCLASS, MyFlag.WARNCLASS);//写
                            MyFlag.WARNCLASS = My_I2C.ReadOneByte(Add_WARNCLASS);
                        }
                    }
                    else if (control_id == 45)//泵1左侧泵反转排水 反转---M10(0)M11(1)  
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengLeftM10(0);
                            BengLeftM11(1);
                        }
                        else                   //刹车停止  刹车---M10(1)M11(1)
                        {
                            BengLeftM10(1);
                            BengLeftM11(1);
                        }
                    }
                    else if (control_id == 46)//泵2右侧泵反转排水  反转---M20(0)M21(1)
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengRightM20(0);
                            BengRightM21(1);
                        }
                        else                  //刹车停止  刹车---M20(1)M21(1)
                        {
                            BengRightM20(1);
                            BengRightM21(1);
                        }
                    }
                    else if (control_id == 33)    //任意缸开始按键
                    {
                        for (XZi = 0; XZi < MyRanseMsg.ProgNum; XZi++)
                        {
                            MyDacai.SetControlForeColor(26, XZi + 57, BLACK);
                        }
                        for (XZi = 0; XZi < 27; XZi++)
                        {
                            MyDacai.SetControlForeColor(26, XZi + 1, BLACK);
                        }
                        MyDacai.SetScreen(25);              //切换到任意缸染色程序
                    }
                    else if (control_id == 112)  //程序界面
                    {
                        Pag_Num = 1;
                    }
                    else if (control_id == 34)  //监控界面
                    {
                        Pag_Num = 2;
                    }
                    else if (control_id == 35)  //运行界面
                    {
                        Pag_Num = 3;
                    }
                    else if (control_id == 39)   //设置界面
                    {
                        Pag_Num = 4;
                    }
                    else if (control_id == 36)  //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                    }
                    MyData.MODE = My_I2C.ReadOne(Add_MODE);//读

                    if (MyData.MODE == 0)//喷胶模式1  A
                    {
                        MyDacai.SetButtonValue(4, 2, 1);//显示  1
                        MyDacai.SetButtonValue(4, 3, 0);//显示  2
                        MyDacai.SetButtonValue(4, 4, 0);//显示  3
                        MyDacai.SetButtonValue(4, 5, 0);//显示  4
                        MyDacai.SetButtonValue(4, 42, 0);//显示 5
                        MyDacai.SetButtonValue(4, 43, 0);//显示 6		
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MAPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MAFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MAPFGPRES);//喷胶压力
                    }
                    else if (MyData.MODE == 1)//喷胶模式2  B
                    {
                        MyDacai.SetButtonValue(4, 2, 0);//显示  1
                        MyDacai.SetButtonValue(4, 3, 1);//显示  2
                        MyDacai.SetButtonValue(4, 4, 0);//显示  3
                        MyDacai.SetButtonValue(4, 5, 0);//显示  4
                        MyDacai.SetButtonValue(4, 42, 0);//显示 5
                        MyDacai.SetButtonValue(4, 43, 0);//显示 6									
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MBPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MBFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MBPFGPRES);//喷胶压力
                    }
                    else if (MyData.MODE == 2)//喷胶模式3  C
                    {
                        MyDacai.SetButtonValue(4, 2, 0);//显示  1
                        MyDacai.SetButtonValue(4, 3, 0);//显示  2
                        MyDacai.SetButtonValue(4, 4, 1);//显示  3
                        MyDacai.SetButtonValue(4, 5, 0);//显示  4
                        MyDacai.SetButtonValue(4, 42, 0);//显示 5
                        MyDacai.SetButtonValue(4, 43, 0);//显示 6									
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MCPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MCFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MCPFGPRES);//喷胶压力
                    }
                    else if (MyData.MODE == 3)//喷胶模式4  D
                    {
                        MyDacai.SetButtonValue(4, 2, 0);//显示  1
                        MyDacai.SetButtonValue(4, 3, 0);//显示  2
                        MyDacai.SetButtonValue(4, 4, 0);//显示  3
                        MyDacai.SetButtonValue(4, 5, 1);//显示  4
                        MyDacai.SetButtonValue(4, 42, 0);//显示 5
                        MyDacai.SetButtonValue(4, 43, 0);//显示 6									
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MDPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MDFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MDPFGPRES);//喷胶压力
                    }
                    else if (MyData.MODE == 4)//喷胶模式5  E
                    {
                        MyDacai.SetButtonValue(4, 2, 0);//显示  1
                        MyDacai.SetButtonValue(4, 3, 0);//显示  2
                        MyDacai.SetButtonValue(4, 4, 0);//显示  3
                        MyDacai.SetButtonValue(4, 5, 0);//显示  4
                        MyDacai.SetButtonValue(4, 42, 1);//显示 5
                        MyDacai.SetButtonValue(4, 43, 0);//显示 6									
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MEPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MEFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MEPFGPRES);//喷胶压力
                    }
                    else if (MyData.MODE == 5)//喷胶模式6  F
                    {
                        MyDacai.SetButtonValue(4, 2, 0);//显示  1
                        MyDacai.SetButtonValue(4, 3, 0);//显示  2
                        MyDacai.SetButtonValue(4, 4, 0);//显示  3
                        MyDacai.SetButtonValue(4, 5, 0);//显示  4
                        MyDacai.SetButtonValue(4, 42, 0);//显示 5
                        MyDacai.SetButtonValue(4, 43, 1);//显示 6									
                        MyData.PFGSTAT = My_I2C.ReadOneByte(Add_MFPFGSTAT);//喷胶起始位置
                        MyData.FPGLTH = My_I2C.ReadOneByte(Add_MFFPGLTH);//喷胶长度
                        MyData.PFGPRES = My_I2C.ReadOneByte(Add_MFPFGPRES);//喷胶压力
                    }
                    My_Dac.Set1(MyData.PFGPRES * 40);               //设定比例阀的电压		
                    SetTextValue(4, 6, MyData.PFGSTAT);//显示/喷胶起始位置
                    SetTextValue(4, 7, MyData.FPGLTH);//显示喷胶长度
                    SetTextValue(4, 8, MyData.PFGPRES);//显示喷胶压力								
                    MyWork.FLG_PLA_SET = 1;//允许设置喷胶压力
                    break;
                }
                case 5:                //历史界面
                {
                    if (control_id == 1)  //程序界面
                    {
                        Pag_Num = 1;
                    }
                    else if (control_id == 2)  //监控界面
                    {
                        Pag_Num = 2;
                    }
                    else if (control_id == 3)  //运行界面
                    {
                        Pag_Num = 3;
                    }
                    else if (control_id == 4)  //设置界面
                    {
                        Pag_Num = 4;
                    }
                    else if (control_id == 36)   //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                    }
                    else if (control_id == 32)   //上一页
                    {
                    }
                    else if (control_id == 33)   //导出历史记录
                    {
                        if (msg->param[1])
                        {
                            MyDacai.DataList_intoSD(5, 5);
                        }
                    }
                    break;
                }
                case 6:                //ROOT1界面
                {
                    if (control_id == 6)      //吸盘A  Y5
                    {
                        if (msg->param[1] == 0)  //弹起来 关电磁阀
                        {
                            XIPANA(1);
                        }
                        else    //按下去 开电磁阀
                        {
                            XIPANA(0);
                        }
                    }
                    else if (control_id == 7)  //吸盘B  Y6
                    {
                        if (msg->param[1] == 0)  //弹起来 关电磁阀
                        {
                            XIPANB(1);
                        }
                        else    //按下去 开电磁阀
                        {
                            XIPANB(0);
                        }
                    }
                    else if (control_id == 8) //真空泵
                    {
                        if (msg->param[1] == 0)  //弹起来 关泵
                        {
                            XIPANMO(1);
                        }
                        else    //按下去 开泵
                        {
                            XIPANMO(0);
                        }
                    }
                    else if (control_id == 29)  //程序界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 1;
                    }
                    else if (control_id == 30)  //监控界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 2;
                    }
                    else if (control_id == 31)  //运行界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 3;
                    }
                    else if (control_id == 39)  //设置界面
                    {
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Roor1_Flag = 0;
                        Pag_Num = 4;
                    }
                    else if (control_id == 32)   //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        Roor1_Flag = 0;
                        Pag_Num = 5;
                    }
                    else if (control_id == 33)    //和监控界面封片界面的一致
                    {
                        if (msg->param[1] == 0)
                        {
                            Feng_Paused = 3;
                            SetTextValue(18, 1, (uint8_t*)"已运行!");//
                        }
                        else
                        {
                            Feng_Paused = 1;
                            SetTextValue(18, 1, (uint8_t*)"已暂停!");//
                        }
                    }
                    break;
                }
                case 7:                //吸弹框  
                {
                    if (control_id > 10 && control_id < 15)        //吸片电机
                        MyFengMsg.CTRLB = MOTOXP << 5 | control_id;//最高三位电机编码低五位控件ID
                    else if (control_id == 15)   //返回
                    {

                    }
                    break;
                }
                case 8:                //压弹框
                {
                    if (control_id > 11 && control_id < 16)        //压片电机
                        MyFengMsg.CTRLB = MOTOYP << 5 | control_id;//最高三位电机编码低五位控件ID
                    else if (control_id == 16)  //返回
                    {

                    }
                    break;
                }
                case 9:                //推弹框
                {
                    if (control_id > 12 && control_id < 17)
                        MyFengMsg.CTRLB = MOTOTP << 5 | control_id;//最高三位电机编码低五位控件ID  
                    else if (control_id == 40)  //返回
                    {

                    }
                    break;
                }
                case 10:                //升降弹窗
                {
                    if (control_id > 10 && control_id < 16)       //升降电机
                        MyFengMsg.CTRLB = MOTOSJ << 5 | control_id;//最高三位电机编码低五位控件ID  
                    else if (control_id == 16)  //返回
                    {

                    }
                    break;
                }
                case 11:                //叉子弹窗
                {
                    if (control_id > 7 && control_id < 11)         //叉子电机
                    {
                        MyFengMsg.CTRLB = MOTOCZ << 5 | control_id;//最高三位电机编码低五位控件ID  
                    }
                    if (control_id == 17 || control_id == 12)         //小车电机
                    {
                        //0x07代表小车
                        //小车使能
                        Car_En_Ctrl(1);
                        MyFengMsg.CTRLB = (MOTOCar) << 5 | control_id;//最高三位电机编码低五位控件ID  
                    }
                }
                case 12:                //ROOT2弹窗
                {
                    if (control_id == 25)  //程序界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 1;
                    }
                    else if (control_id == 26)  //监控界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 2;
                    }
                    else if (control_id == 27)  //运行界面
                    {
                        Roor1_Flag = 0;
                        Pag_Num = 3;
                    }
                    else if (control_id == 39)  //设置界面
                    {
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Roor1_Flag = 0;
                        Pag_Num = 4;
                    }
                    else if (control_id == 28)   //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        Roor1_Flag = 0;
                        Pag_Num = 5;
                    }
                    else if (control_id == 24)   //缸配置
                    {
                        Roor1_Flag = 0;
                    }
					else if (control_id == 31)   //进出缸配置
                    {
                        Roor1_Flag = 0;
                    }
                    break;
                }
                case 13:                //缸配置弹窗
                {
                    if (control_id == 7)      //快速定位调用RanseMsg函数
                    {
                        MyRanseMsg.QuickPosition();
                    }
                    else if (control_id == 8)			 //X轴复位
                    {
                        MyRanseMsg.Zrst = 0xff;
                        MyRanseMsg.Zwok = 0;//互斥
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.Xrst = 1;
                        MyRanseMsg.XYZrst = 3;  //Y轴复位
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 9)			 //Y轴复位
                    {
                        MyRanseMsg.Zrst = 0xff;
                        MyRanseMsg.Zwok = 0;//互斥
                        MyRanseMsg.Xrst = 0xff;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.Yrst = 1;
                        MyRanseMsg.XYZrst = 2;  //Y轴复位
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 10)			 //Z轴复位
                    {
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.Zwok = 0;//互斥
                        MyRanseMsg.Zrst = 1;
                        MyRanseMsg.XYZrst = 1;  //Z轴复位
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 6)  //Z轴下降
                    {
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.Zrst = 0;//互斥
                        MyRanseMsg.Zwok = 1;
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 11)			 //全部轴复位
                    {
                        MyRanseMsg.Zrst = 1;
                        MyRanseMsg.Zwok = 0;//互斥
                        MyRanseMsg.Yrst = 1;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.Xrst = 1;
                        MyRanseMsg.XYZrst = 4;  //Y轴复位
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 5)     //走位
                    {
                        MyHand.ZhuaAble = 0;//去缸位
                        MyRanseMsg.Zrst = 1;//互斥
                        MyRanseMsg.XYZrst = 1;  //Z轴复位
                        MyRanseMsg.Zwok = 0;
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Xytest = 1;
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 21)//去抓
                    {
                        MyRanseMsg.Zrst = 0;//互斥
                        MyRanseMsg.Zwok = 0;
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Goto = 1;
                        MyRanseMsg.Check_Code = 0;
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 22)//去放
                    {
                        MyRanseMsg.Zrst = 0;//互斥
                        MyRanseMsg.Zwok = 0;
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.Move = 1;
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 23)//后退升起
                    {
                        MyRanseMsg.Zrst = 0;//互斥
                        MyRanseMsg.Zwok = 0;
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.UpDown = 1;
                        MyRanseMsg.CZtest = 0;
                    }
                    else if (control_id == 24)//叉子连贯动作
                    {
                        MyRanseMsg.Zrst = 0;//互斥
                        MyRanseMsg.Zwok = 0;
                        MyRanseMsg.Yrst = 0;
                        MyRanseMsg.Xrst = 0;
                        MyRanseMsg.Goto = 0;
                        MyRanseMsg.Move = 0;
                        MyRanseMsg.Xytest = 0;
                        MyRanseMsg.UpDown = 0;
                        MyRanseMsg.CZtest = 1;
                    }
                    else if (control_id == 14)//泵1正转补水  正转---M10(1)M11(0)
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengLeftM10(1);
                            BengLeftM11(0);
                        }
                        else                //刹车停止  刹车---M10(1)M11(1)       
                        {
                            BengLeftM10(1);
                            BengLeftM11(1);
                        }
                    }
                    else if (control_id == 15)//泵1反转排水  反转---M10(0)M11(1)   
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengLeftM10(0);
                            BengLeftM11(1);
                        }
                        else              //刹车停止  刹车---M10(1)M11(1)  
                        {
                            BengLeftM10(1);
                            BengLeftM11(1);
                        }
                    }
                    else if (control_id == 25)//泵2正转补水  正转---M20(1)M21(0)
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengRightM20(1);
                            BengRightM21(0);
                        }
                        else              //刹车停止  刹车---M20(1)M21(1)
                        {
                            BengRightM20(1);
                            BengRightM21(1);
                        }
                    }
                    else if (control_id == 26)//泵2反转排水  反转---M20(0)M21(1)   
                    {
                        if (msg->param[1] == 1)   //按键被按下
                        {
                            BengRightM20(0);
                            BengRightM21(1);
                        }
                        else             //刹车停止  刹车---M20(1)M21(1) 
                        {
                            BengRightM20(1);
                            BengRightM21(1);
                        }
                    }
                    else if (control_id == 29)//查询烤缸温度补偿值SC 0x010B
                    {
                        Reg_ContrlNum = 3;
                        My485_uart6.FindSetData(0x1B, 1);
                    }
                    else if (control_id == 35)//查询烤缸温度补偿值SC 0x011D
                    {
                        Reg_ContrlNum = 4;
                        My485_uart6.FindSetData(0x2D, 1);
                    }
                    else if (control_id == 36)//查询烤缸温度补偿值SC 0x012F
                    {
                        Reg_ContrlNum = 5;
                        My485_uart6.FindSetData(0x03F, 1);
                    }
                    else if (control_id == 37)//红灯
                    {
                        My485_uart6.Light(0x01);
                    }
                    else if (control_id == 38)//绿灯
                    {
                        My485_uart6.Light(0x02);
                    }
                    else if (control_id == 40)//蓝灯
                    {
                        My485_uart6.Light(0x03);
                    }
                    else if (control_id == 41)//绿灯闪烁
                    {
                        My485_uart6.Light(0x04);
                    }
                    break;
                }
                case 14:                //程序步骤详情弹窗
                {
                    if (control_id == 6)  //上一页
                    {
                        if ((MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0) && (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL))
                        {//有步骤才显示
                            if (StepPage > 0)
                            {
                                StepPage--;
                                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                            }
                            else
                            {
                                StepPage = 0;
                            }
                        }
                    }
                    else if (control_id == 7)   //下一页
                    {
                        if ((MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0) && (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL))
                        {//有步骤才显示
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > (StepPage * 16))
                            {
                                StepPage++;
                                if (StepPage > 2)
                                {
                                    StepPage = 2;
                                }
                                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                            }
                        }
                    }
                    else if (control_id == 9)    //保存
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            if (MyRanseMsg.Prog_Index < ProgALL)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll = 0;
                                for (Tempi = 0; Tempi < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount; Tempi++)
                                {
                                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll += MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[Tempi].Time;
                                }
                                //写到按键控件对应的程序ID中   //只保存
                                MyRanseMsg.ProgUniWrite(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
                                //刷新程序列表
                                MyRanseMsg.DacaiprogRead();
                                MyDacai.SetScreen(1);//显示
                            }
                        }
                    }
                    else if (control_id == 42)    //修改
                    {
                        uint8_t Min[6] = { 0, 0, 0, 0, 0, 0 };                                    //定义一个分钟数组
                        if (MyRanseMsg.Prog_Index < ProgALL)
                        {
                            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll = 0;
                            for (Tempi = 0; Tempi < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount; Tempi++)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll += MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[Tempi].Time;
                            }
                            //写到按键控件对应的程序ID中   //只保存
                            MyRanseMsg.ProgUniWrite(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
                            MyDacai.Sec2Min(Min, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll);   //秒转换分钟
                            MyDacai.SetTextValue(1, 60 + MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1], Min);  //步骤总时间
                            MyDacai.SetScreen(1);//显示
                        }
                    }
                    else if (control_id >= 26)    //选中的行号
                    {
                        SelectStep = control_id - 26;
                        if (SelectStep > 16)
                        {
                            SelectStep = 0;
                        }
                        MyDacai.SetScreen(15);//显示步骤设置界面
                        //先判断总步数不能超过48步
                        if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL)
                        {
                            //判断一下选择的步骤数和总步数做下对比
                            if ((SelectStep + StepPage * 16) < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount)   //小于总步数
                            {
                                TempStr = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[SelectStep + StepPage * 16];  //填充缓存
                            }
                            else
                            {
                                TempStr.StepID = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount + 1;
                                strcpy((char*)TempStr.Name, (char*)"请设置");
                                TempStr.Mode = 0;
                                TempStr.Time = 0;
                                TempStr.Jiao = 0;
                                TempStr.SHuai = 0;
                                TempStr.LiYe = 3;
                            }
                        }
                        else   //如果都大于总步数了
                        {
                            TempStr.StepID = 1;
                            strcpy((char*)TempStr.Name, (char*)"请设置");
                            TempStr.Mode = 0;
                            TempStr.Time = 0;
                            TempStr.Jiao = 0;
                            TempStr.SHuai = 0;
                            TempStr.LiYe = 3;
                        }
                        MyDacai.SetTextValue(15, 14, TempStr.StepID);  //程序ID
                        MyDacai.SetTextValue(15, 15, TempStr.Name);    //当前步骤试剂名
                        if (TempStr.Mode == 0)   //普通的
                        {
                            MyDacai.SetTextValue(15, 16, (uint8_t*)"普通");
                        }
                        else if (TempStr.Mode == 1)  //优先的
                        {
                            MyDacai.SetTextValue(15, 16, (uint8_t*)"优先");
                        }
                        else if (TempStr.Mode == 2)  //精确的
                        {
                            MyDacai.SetTextValue(15, 16, (uint8_t*)"精确");
                        }
                        MyDacai.SetTextValue(15, 17, TempStr.Time);    //当前步骤运行时间
                        MyDacai.SetTextValue(15, 18, TempStr.Jiao);    //当前步骤搅拌次数
                        MyDacai.SetTextValue(15, 19, TempStr.SHuai);    //当前步骤甩片次数
                        if(TempStr.LiYe == 0)
                        {
                            MyDacai.SetTextValue(15, 20, (uint8_t*)"不沥液");    //当前步骤沥液速度
                        }
                        else
                        {
                            MyDacai.SetTextValue(15, 20, TempStr.LiYe);    //当前步骤沥液速度
                        }
                        My_BEEP.Blink(5, 8, 1);   //提示一下	
                    }
                    break;
                }
                case 15:                //步骤设置弹窗
                {
                    if (control_id == 6)    //插入
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                            }
                            //当前的数据插入在选中行中，原来的数据后移
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL)
                            {
                                if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount >= (SelectStep + StepPage * 16 + 1))
                                {
                                    for (Tempi = 0; Tempi < (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - SelectStep - StepPage * 16); Tempi++)
                                    {
                                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - Tempi] = \
                                            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - Tempi - 1];
                                        //自身ID++
                                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - Tempi].StepID++;
                                    }
                                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[SelectStep + StepPage * 16] = TempStr;//当前数据
                                }
                                else
                                {
                                    Tempi = 0;
                                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount] = TempStr;//当前数据
                                }
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount++;
                                //刷新一下当前页面数据
                                if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount <= 16)
                                {
                                    StepPage = 0;
                                }
                                else if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount <= 32)
                                {
                                    StepPage = 1;
                                }
                                else
                                {
                                    StepPage = 2;
                                }
                                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                                MyDacai.SetScreen(14);//程序步骤详情
                                My_BEEP.Blink(5, 8, 1);   //提示一下	
                            }
                            else
                            {
                                My_BEEP.Blink(5, 8, 3);   //提示一下	
                            }
                        }
                    }
                    else if (control_id == 7)   //修改
                    {
                        if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                        {
                            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                        }
                        MyDacai.SetScreen(14);//程序步骤详情
                        MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[SelectStep + StepPage * 16] = TempStr;//当前数据
                        MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);  //刷新一下
                        My_BEEP.Blink(5, 8, 1);   //提示一下
                    }
                    else if (control_id == 8) //删除
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > StepALL)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount = 0;
                            }
                            for (Tempi = SelectStep + StepPage * 16; Tempi < (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount - 1); Tempi++)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[Tempi] = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[Tempi + 1];
                                //自身ID--
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[Tempi].StepID--;
                            }
                            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0)
                            {
                                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount--;
                            }
                            MyDacai.SetScreen(14);//程序步骤详情
                            //刷新一下当前页面数据
                            MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
                            My_BEEP.Blink(5, 8, 1);   //提示一下	
                        }
                    }
                    else if (control_id == 9)  //返回
                    {
                        MyDacai.SetScreen(14);//程序步骤详情
                    }
                    else if (control_id == 5) //缸位选择
                    {
                        if (!Modify_flag) //没有程序运行
                        {
                            GangSeN = 1;
                            MyDacai.SetScreen(17);//缸位选择
                        }
                    }
                    break;
                }
                case 16:                //试剂名称创建弹窗
                {
                    if (control_id == 7)     //返回
                    {
                        SetScreen(2);     //返回到监控界面
                        ClickRegListFlag = false;
                    }
                    else if (control_id == 6)    //更换试剂
                    {
                        if (ClickRegListFlag)
                            strcpy((char*)MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Name, (char*)MyRanseMsg.MyReagName.ReagName[SelectStep + ReagNumPage * 14].Name);
                        //更换试剂就将试剂使用次数清空
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].NowUseP = 0;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[0] = D_Year;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[1] = D_Month;
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].Date[2] = D_Day;
                        //将缸位信息重新存储一边到Flash
                        //储存Flash扇区 将缸位试剂信息存到了21扇区
                        My_Flash.W25QXX_Write(MyRanseMsg.MyGang.U8Data, 21 * 4096, 550);
                        MyRanseMsg.Net_GangData(Produc_WLUser, Produc_N, FengP_AllNum);    //第一次配置网络发送缸位数据   设备编号 
                        //更新试剂缸位信息
                        MyRanseMsg.ReadGang_data();
                        ClickRegListFlag = false;
                        SetScreen(2);     //返回到监控界面
                    }
                    else if (control_id == 8)   //添加
                    {
                        //将选择的试剂添加插入
                        if (MyData.ReagNameNum > ReagNum)
                        {
                            MyData.ReagNameNum = 0;
                        }
                        //当前的数据插入在选中行中，原来的数据后移
                        if (MyData.ReagNameNum < ReagNum)
                        {
                            if (MyData.ReagNameNum >= (SelectStep + ReagNumPage * 14 + 1))
                            {
                                for (Tempi = 0; Tempi < (MyData.ReagNameNum - (SelectStep + ReagNumPage * 14)); Tempi++)
                                {
                                    strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum - Tempi].Name, (char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum - Tempi - 1].Name);
                                }
                                strcpy((char*)MyRanseMsg.MyReagName.ReagName[SelectStep + ReagNumPage * 14].Name, (char*)ReagName); //当前试剂
                            }
                            else
                            {
                                Tempi = 0;
                                strcpy((char*)MyRanseMsg.MyReagName.ReagName[MyData.ReagNameNum].Name, (char*)ReagName); //当前试剂
                            }
                            //试剂列表数量++
                            MyData.ReagNameNum++;
                            My_I2C.WriteTwoByte(Add_ReagNameNum, MyData.ReagNameNum);//写试剂名数量
                            My_Flash.W25QXX_Write(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 1200);
                            MyRanseMsg.DacaiReagNameRead();  //读取22扇区的试剂名
                            My_BEEP.Blink(5, 8, 1);   //提示一下
                        }
                    }
                    else if (control_id == 10) //删除
                    {
                        //将选择的试剂清空
                        if (MyData.ReagNameNum > ReagNum)
                        {
                            MyData.ReagNameNum = 0;
                        }
                        for (Tempi = SelectStep + ReagNumPage * 14; Tempi < (MyData.ReagNameNum - 1); Tempi++)
                        {
                            strcpy((char*)MyRanseMsg.MyReagName.ReagName[Tempi].Name, (char*)MyRanseMsg.MyReagName.ReagName[Tempi + 1].Name);
                        }
                        //试剂列表数量--
                        MyData.ReagNameNum--;
                        My_I2C.WriteTwoByte(Add_ReagNameNum, MyData.ReagNameNum);//写试剂名数量
                        My_Flash.W25QXX_Write(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 1200);
                        MyRanseMsg.DacaiReagNameRead();  //读取22扇区的试剂名
                        My_BEEP.Blink(5, 8, 1);   //提示一下
                    }
                    else if (control_id == 11) //上一页
                    {
                        if ((MyData.ReagNameNum > 0) && (MyData.ReagNameNum < ReagNum))
                        {//有试剂才显示
                            if (ReagNumPage > 0)
                            {
                                ReagNumPage--;
                                MyRanseMsg.SHowReagNameList(MyDacai.ReagNumPage, MyData.ReagNameNum);
                            }
                            else
                            {
                                ReagNumPage = 0;
                            }
                        }
                    }
                    else if (control_id == 12) //下一页
                    {
                        if ((MyData.ReagNameNum > 0) && (MyData.ReagNameNum < ReagNum))
                        {//有试剂才显示
                            if (MyData.ReagNameNum > (ReagNumPage * 16))
                            {
                                ReagNumPage++;
                                if (ReagNumPage > 6)
                                {
                                    ReagNumPage = 6;
                                }
                                MyRanseMsg.SHowReagNameList(MyDacai.ReagNumPage, MyData.ReagNameNum);
                            }
                        }
                    }
                    else if ((control_id >= 33) && (control_id <= 46))    //选中的试剂列表的行号
                    {
                        SelectStep = control_id - 33;
                        if (SelectStep > 13)
                        {
                            SelectStep = 0;
                        }
                        //判断试剂名数小于总的试剂名数
                        if (MyData.ReagNameNum < ReagNum)
                        {
                            //判断一下选择的试剂位置和总步数位置
                            if ((SelectStep + ReagNumPage * 14) < MyData.ReagNameNum)   //小于总的试剂名数
                            {
                                MyDacai.SetTextValue(16, 15, MyRanseMsg.MyReagName.ReagName[SelectStep + ReagNumPage * 14].Name);    //当前步骤试剂名
                                MyDacai.SetTextValue(16, 9, MyRanseMsg.MyReagName.ReagName[SelectStep + ReagNumPage * 14].Name);    //当前步骤试剂名
                                ClickRegListFlag = true;
                            }
                            else
                            {
                                MyDacai.SetTextValue(16, 15, (uint8_t*)" ");    //当前步骤试剂名
                                MyDacai.SetTextValue(16, 9, (uint8_t*)" ");    //当前步骤试剂名
                            }
                        }
                    }
                    else if (control_id == 8)     //试剂列表添加
                    {

                    }
                    else if (control_id == 10)     //试剂列表删除
                    {

                    }
                    break;
                }
                case 17:                //步骤试剂名选择
                {
                    if ((control_id >= 20) && (control_id <= 38))
                    {
                        if (GangSeN == 1)   //回15界面
                        {
                            SetScreen(15);//显示步骤设置界面
                            TempStr.Gang = control_id - 19;
                            strcpy((char*)TempStr.Name, (char*)MyRanseMsg.MyGang.GangData[TempStr.Gang - 1].Name);
                            MyDacai.SetTextValue(15, 15, TempStr.Name, 20);//显示试剂名称										
                        }
                        else if (GangSeN == 2)//回ARS界面
                        {
                            SetScreen(29);//显示步骤设置界面
                            TempStr.Gang = control_id - 19;
                            MyDacai.SetTextValue(29, ARSGangSeN, TempStr.Gang);//显示缸位号
                            strcpy((char*)TempStr.Name, (char*)MyRanseMsg.MyGang.GangData[TempStr.Gang - 1].Name);
                            MyDacai.SetTextValue(29, 10 + ARSGangSeN, TempStr.Name, 20);//显示试剂名称
                            MyFlag.ARS_GangNum[ARSGangSeN - 1] = TempStr.Gang;          //ARS要智能的缸位号
                            //从0x200开始存60个字节给ARS自动加时间用0x23C
                            My_I2C.WriteOneByte(0x200 + 6 * (ARSGangSeN - 1), TempStr.Gang);//写
                        }
                    }
                    else if (control_id == 57)  //返回对应界面
                    {
                        if (GangSeN == 1)   //回15界面
                        {
                            SetScreen(15);//显示步骤设置界面							
                        }
                        else if (GangSeN == 2)//回ARS界面
                        {
                            SetScreen(29);//显示步骤设置界面
                            TempStr.Gang = 0xFF;
                            MyDacai.SetTextValue(29, ARSGangSeN, (uint8_t*)"**");//显示缸位号
                            MyDacai.SetTextValue(29, 10 + ARSGangSeN, (uint8_t*)"***");//显示试剂名称
                            MyFlag.ARS_GangNum[ARSGangSeN - 1] = TempStr.Gang;          //ARS要智能的缸位号
                            //从0x200开始存60个字节给ARS自动加时间用0x23C
                            My_I2C.WriteOneByte(0x200 + 6 * (ARSGangSeN - 1), TempStr.Gang);//写
                        }
                    }
                    break;
                }
                case 18:                //监控状态详情
                {
                    if (control_id == 8)        //推片出
                    {
                        if (Tuipian_End)
                        {
                            MyWork.FLG_KaPian_WOK = 1;
                        }
                    }
                    else if (control_id == 9)      //推片入
                    {
                        MyWork.FLG_KaPian_WOK = 16;
                    }
                    else if ((control_id < 34) && (control_id > 28))  //当程序按键选择了
                    {
                        MyRanseMsg.Prog_Index = 5 * ProgPag + (control_id - 28);    //选择的程序块
                        MyFlag.PRONUM = MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1]; //第几扇区的程序	
                        MyRanseMsg.Creat_Ranse(MyFlag.PRONUM);
                    }
                    else if (control_id == 34)    //烤缸温度
                    {
                        Reg_ContrlNum = 0;
                        My485_uart6.FindSetData(0, 1);
                    }
                    else if (control_id == 37)    //试剂1温度
                    {
                        Reg_ContrlNum = 1;
                        My485_uart6.FindSetData(1, 1);
                    }
                    else if (control_id == 38)    //试剂2温度
                    {
                        Reg_ContrlNum = 2;
                        My485_uart6.FindSetData(2, 1);
                    }
                    else if (control_id == 63)    //右翻页
                    {
                        if (ProgPag < (PGNum / 5))  //0  1  2  3
                        {
                            u8 j = 0;
                            ProgPag++;
                            for (uint8_t i = 0; i < 5; i++)
                            {
                                MyDacai.SetControlEnable(18, i + 29, 0);    //监控状态详情程序选择按键失能
                                MyDacai.SetTextValue(18, 24 + i, (uint8_t*)" ");       //监控状态详情程序名称
                            }
                            for (uint8_t i = 5 * ProgPag; i < PGNum; i++)
                            {
                                MyDacai.SetTextValue(18, 24 + j, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[i] - 1].ProgData.Name);  //监控状态详情程序名称
                                MyDacai.SetControlEnable(18, j + 29, 1);    //监控状态详情程序选择按键使能
                                j++;
                                if (j == 5) break;
                            }
                        }
                    }
                    else if (control_id == 62)    //左翻页
                    {
                        if (ProgPag > 0)  //0  1  2  3
                        {
                            u8 j = 0;
                            ProgPag--;
                            for (uint8_t i = 0; i < 5; i++)
                            {
                                MyDacai.SetControlEnable(18, i + 29, 0);    //监控状态详情程序选择按键失能
                                MyDacai.SetTextValue(18, 24 + i, (uint8_t*)" ");  //监控状态详情程序名称
                            }
                            for (uint8_t i = 5 * ProgPag; i < PGNum; i++)
                            {
                                MyDacai.SetTextValue(18, 24 + j, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[i] - 1].ProgData.Name);  //监控状态详情程序名称
                                MyDacai.SetControlEnable(18, j + 29, 1);    //监控状态详情程序选择按键使能
                                j++;
                                if (j == 5) break;
                            }
                        }
                    }
                    else if (control_id == 41)       //烤缸加热开
                    {
                        KGFengsan(0);     //开风扇
                        KGFengsan1(0);     //开风扇
                        MyData.Kaogang_Heat = 1;
                        My_I2C.WriteOneByte(Add_Kaogang_Heat, 1);//写
                    }
                    else if (control_id == 40)       //烤缸加热关
                    {
                        MyData.Kaogang_Heat = 0;
                        FengCount10S = 10;//烤缸关了之后10s计时
                        My_I2C.WriteOneByte(Add_Kaogang_Heat, 0);//写
                    }
                    else if (control_id == 65)       //试剂1加热开
                    {
                        Beng1CountS = 0;
                        MyData.Reag1_Heat = 1;
                        My_I2C.WriteOneByte(Add_Reag1_Heat, 1);//写
                    }
                    else if (control_id == 67)       //试剂1加热关
                    {
                        MyData.Reag1_Heat = 0;
                        //显示灰色
                        ReagHeat1(0);
                        BengRightM20(1);           //关闭进注水泵刹车 刹车---M20(1)M21(1)
                        BengRightM21(1);
                        My_I2C.WriteOneByte(Add_Reag1_Heat, 0);//写
                    }
                    else if (control_id == 66)       //试剂2加热开
                    {
                        MyData.Reag2_Heat = 1;
                        My_I2C.WriteOneByte(Add_Reag2_Heat, 1);//写
                    }
                    else if (control_id == 68)       //试剂2加热关
                    {
                        Beng2CountS = 0;
                        MyData.Reag2_Heat = 0;
                        //显示灰色
                        ReagHeat2(0);
                        BengLeftM10(1);           //关闭注水泵刹车 刹车---M10(1)M11(1)
                        BengLeftM11(1);
                        My_I2C.WriteOneByte(Add_Reag2_Heat, 0);//写
                    }
                    else if (control_id == 69)   //单独封片
                    {
                        if ((!CarRanZhan) && (!Feng_Paused))            //只有没架子才行  切染色机没有分配
                        {
                            MyFengWok.HandFengFlag = 1;
                            MyRanseMsg.CZtest = 1;
                            FengOnlyFlag = 1;                      //单独封片标志1
                            MyDacai.AnimationPlayFrame(2, 1, 1);      //显示占用的缸位	
                            MyDacai.SetScreen(2);//返回监控界面 		
                            CarRanZhan = 1;     //             
                        }
                    }
                    break;
                }
                case 19:         //开机第一次喷胶
                {
                    if (control_id == 2)     //喷胶按键
                    {
                        if (Dj_IN)                    //判断点胶针是否放上必须拿出来才能喷胶
                        {
                            if (!MyDly.PQDLY)
                            {
                                MyDly.PQDLY = 1;
                            }
                            PENJAO(0);          //开始喷胶
                            My_BEEP.Blink(5, 12, 2);//提示一下
                            MyDacai.SetButtonValue(2, 140, 1);//按键按下
                        }
                    }
                    break;
                }
                case 20:      //断电异常
                {
                    if (control_id == 2)        //继续断电前程序
                    {
                        if (msg->param[1] == 0)   //按键被按下
                        {
                            //断电前程序处理函数
                            MyRanseMsg.Power_ON_Continue();
                            MyDacai.SetScreen(2);  //切换到监控界面
                        }
                    }
                    else if (control_id == 3)   //不处理断电异常函数
                    {
                        if (msg->param[1] == 0)   //按键被按下
                        {
                            for (uint8_t i = 0; i < 42; i++)
                            {
                                PD_Data[i] = 0;
                            }
                            MyDacai.SetScreen(2);  //切换到监控界面
                        }
                    }
                    break;
                }
                case 21:      //取架框提示
                {
                    if (control_id == 2)
                    {
                        MyDacai.SetScreen(2);//返回监控界面	
                    }
                    break;
                }
                case 28:                  //程序撤销提示框
                {
                    if (control_id == 3)      //撤销程序 确定键按下
                    {
                        if (MyProgRun[Chexiao1].progNum > 0)
                        {
                            MyProgRun[Chexiao1].chexiao = 1;//标记删除这个程序										
                            My_BEEP.Blink(5, 8, 1); ;
                        }
                        else
                        {
                            My_BEEP.Blink(5, 8, 3);
                        }
                        MyDacai.SetScreen(3);  //切换到运行界面
                    }
                    else if (control_id == 2)     //撤销程序取消
                    {
                        MyDacai.SetScreen(3);  //切换到运行界面
                    }
                    break;
                }
                case 25:      //任意缸开始界面
                {
                    if (control_id == 150)  //程序界面
                    {
                        Pag_Num = 1;
                    }
                    else if (control_id == 151)  //监控界面
                    {
                        Pag_Num = 2;
                    }
                    else if (control_id == 152)  //运行界面
                    {
                        Pag_Num = 3;
                    }
                    else if (control_id == 153)  //设置界面
                    {
                        Pag_Num = 4;
                    }
                    else if (control_id == 154)  //历史界面
                    {
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(13);   //读取第一页的历史记录 默认先读取13条信息
                        MyDacai.SetControlVisiable(5, 6, 0);
                        Pag_Num = 5;
                    }
                    else if ((control_id >= 77) && (control_id <= 96))//选择程序
                    {
                        SetProg = control_id - 77;//选择程序
                        for (XZi = 0; XZi < MyRanseMsg.ProgNum; XZi++)
                        {
                            if (XZi == SetProg)
                            {
                                MyDacai.SetControlForeColor(26, XZi + 57, RED);
                            }
                            else
                            {
                                MyDacai.SetControlForeColor(26, XZi + 57, BLACK);
                            }
                        }
                    }
                    else if ((control_id >= 29) && (control_id <= 56))//选择缸位
                    {
                        SetGang = control_id - 29;                   //从此缸位开始
                        if (SetProg >= 0 && SetProg < 20)
                        {
                            SetTemp = 0xAA;
                            for (Seti = 0; Seti < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.StepCount; Seti++)
                            {
                                if (!strcmp((char*)MyRanseMsg.MyGang.GangData[SetGang].Name, (char*)MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.StepList[Seti].Name))
                                {
                                    if ((Seti + 1) < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.StepCount)
                                    {//不能是最后一步
                                        SetTemp = 0xFF;
                                        for (Setj = 0; Setj < RunALL; Setj++)
                                        {
                                            if (MyProgRun[Setj].progNum == 0)
                                            {
                                                Modify_flag = 1;                //表示有程序创建
                                                MyRanseMsg.OneDayRunNum++;
                                                MyZhan[SetGang].Zhan = MyRanseMsg.OneDayRunNum;//程序占用这个缸
                                                MyZhan[SetGang].InUse = MyRanseMsg.OneDayRunNum;
                                                MyProgRun[Setj].serial = MyRanseMsg.OneDayRunNum;//第一个
                                                MyProgRun[Setj].progNum = MyRanseMsg.ProgButton[SetProg];
                                                MyProgRun[Setj].allStep = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.StepCount;
                                                MyProgRun[Setj].nowStep = Seti + 1;//下一步
                                                MyProgRun[Setj].ChaoShi = 0;
                                                MyProgRun[Setj].chexiao = 0;
                                                MyProgRun[Setj].nowGang = SetGang;
                                                MyProgRun[Setj].nowDelay = 0;
                                                MyProgRun[Setj].timeAdd = 0;
                                                for (Setk = 0; Setk < (Seti + 1); Setk++)
                                                {
                                                    MyProgRun[Setj].timeAdd += MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.StepList[Setk].Time;
                                                }
                                                MyProgRun[Setj].timeAll = MyRanseMsg.MyProg[MyRanseMsg.ProgButton[SetProg] - 1].ProgData.TimeAll - MyProgRun[Setj].timeAdd;
                                                MyProgRun[Setj].timeAdd = 0;
                                                SetTemp = 0x00;
                                                Power_Pro_Num = 1;
                                                MyDacai.SetControlForeColor(26, SetGang + 1, RED);
                                                My_BEEP.Blink(5, 8, 1);//提示一下
                                                //创建完成以后  循环一下看看有几个程序在运行  然后有几个就显示几个撤销
                                                if (!RunPage)  //第一页
                                                {
                                                    for (uint8_t i = 0; i < 14; i++)
                                                    {
                                                        if (MyProgRun[i].progNum)//不为0 说明有程序运行
                                                        {
                                                            MyDacai.SetControlVisiable(3, 20 + i, 1);
                                                        }
                                                        else
                                                        {
                                                            MyDacai.SetControlVisiable(3, 20 + i, 0);
                                                        }
                                                    }
                                                }
                                                break;
                                            }
                                        }
                                        if (SetTemp == 0xFF)
                                        {
                                            My_BEEP.Blink(5, 8, 3);//提示一下
                                        }
                                    }
                                    else
                                    {
                                        My_BEEP.Blink(5, 8, 3);//提示一下
                                    }
                                    break;
                                }
                            }
                            if (SetTemp == 0xAA)
                            {
                                My_BEEP.Blink(5, 8, 3);//提示一下
                            }
                        }
                    }
                    break;
                }
                case 26:     //自动点胶针按钮控件
                {
                    if (control_id == 11)  //复位
                    {
                        MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJRST, 0);              //0xA6 位置闭环命令 (u16 Add,u8 cmd,u8 Dir,u16 Spe,u16 Site)
                    }
                    else if (control_id == 12)  //浸针位置按钮
                    {
                        MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJSPD, MyData.DJJZW);    //0xA6 位置闭环命令 (u16 Add,u8 cmd,u8 Dir,u16 Spe,u16 Site)
                    }
                    else if (control_id == 13) //废胶位置按钮
                    {
                        MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJSPD, MyData.DJFJW);    //0xA6 位置闭环命令 (u16 Add,u8 cmd,u8 Dir,u16 Spe,u16 Site)
                    }
                    else if (control_id == 14) //点胶位置按钮  参数范围是0~35999
                    {
                        MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJSPD, MyData.DJDJW);
                    }
                    else if (control_id == 28) //点胶抬起位置按钮  
                    {
                        MOT[MOTMTDJ].SetMTSP(0x141, 0xA4, 0x00, MyData.DJSPD, MyData.DJTQW);
                    }
                    else if (control_id == 22)  //点胶针电机零点保存
                    {
                        DJMOTO(0);
                        delay_ms(800);
                        MOT[MOTMTDJ].SetMTDATA(0x64);
                        delay_ms(800);
                        MOT[MOTMTDJ].SetMTDATA(0x76);
                        delay_ms(800);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 23)    //点胶针电机失能
                    {
                        DJMOTO(1);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 24)  //点胶针电机使能
                    {
                        DJMOTO(0);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 26)  //读取电机角度
                    {
                        MOT[MOTMTDJ].SetMTDATA(0x92);   //读取多圈角度
                        MyDacai.SetTextValue(26, 25, MyData.MTAngle);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    break;
                }
                case 30:           //玻片架储存测试
                {
                    if (control_id > 7 && control_id < 13)      //储存前后电机
                    {

                    }
                    else if (control_id == 13)

                    {
                        SetScreen(10);

                    }

                    break;
                }
                case 29:     //ARS智能染色界面
                {
                    if ((control_id >= 51) && (control_id <= 60))    //选择对应染色程序
                    {
                        if ((!Modify_flag) && (MyFlag.RanseMODE == 1)) //没有程序运行  ARS开启才能去选择缸位
                        {
                            GangSeN = 2;
                            ARSGangSeN = control_id - 50;
                            MyDacai.SetScreen(17);//缸位选择
                        }
                    }
                    else if (control_id == 61)   //ARS开启
                    {
                        My_I2C.WriteOneByte(Add_RanseMODE, 1);//写
                        MyFlag.RanseMODE = My_I2C.ReadOneByte(Add_RanseMODE);
                        MyDacai.AnimationPlayFrame(29, 62, 1);
                        MyDacai.AnimationPlayFrame(29, 64, 0);
                    }
                    else if (control_id == 63)  //ARS关闭
                    {
                        My_I2C.WriteOneByte(Add_RanseMODE, 0);//写
                        MyFlag.RanseMODE = My_I2C.ReadOneByte(Add_RanseMODE);
                        MyDacai.AnimationPlayFrame(29, 62, 0);
                        MyDacai.AnimationPlayFrame(29, 64, 1);
                    }
                    else if (control_id == 67)  //计数模式 次数
                    {
                        My_I2C.WriteOneByte(Add_DayCnt, 2);//写
                        MyFlag.DayCnt = My_I2C.ReadOneByte(Add_DayCnt);//试剂提醒
                        MyDacai.AnimationPlayFrame(29, 65, 1);
                        MyDacai.AnimationPlayFrame(29, 66, 0);
                    }
                    else if (control_id == 68)  //计数模式 天数
                    {
                        My_I2C.WriteOneByte(Add_DayCnt, 1);//写
                        MyFlag.DayCnt = My_I2C.ReadOneByte(Add_DayCnt);//试剂提醒
                        MyDacai.AnimationPlayFrame(29, 65, 0);
                        MyDacai.AnimationPlayFrame(29, 66, 1);
                    }
                    break;
                }
                case 31:  //XYZ三轴设置零点保存失能使能解除报警
                {
                    if (control_id == 1)          //X轴零点保存
                    {
                        MyRanseMsg.XZero = 1;
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 2)     //Y轴零点保存
                    {
                        MyRanseMsg.YZero = 1;
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 3)     //Z轴零点保存
                    {
                        MyRanseMsg.ZZero = 1;
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 4 || control_id == 5 || control_id == 6)  //X12   Y13   Z14  电机使能
                    {
                        //2B 40 60 00 07 00 00 00
                        MOT[8 + control_id].SetRegiste2B(0x6040, 0x00, 0x07);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 7 || control_id == 8 || control_id == 9)  //X12   Y13   Z14   电机失能
                    {
                        //2B 40 60 00 06 00 00 00
                        MOT[5 + control_id].SetRegiste2B(0x6040, 0x00, 0x06);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 10 || control_id == 11 || control_id == 12)  //X12   Y13   Z14   电机接触故障
                    {
                        //2B 57 20 00 01 00 00 00
                        MOT[2 + control_id].SetRegiste2B(0x2057, 0x00, 0x01);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    else if (control_id == 13)   //一键配置
                    {
                        MyRst.FLG_RST_DJZD = 0x80;
                        //MyRst.FLG_RST_RALL=0xff;
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                    break;
                }
				case 32:  //进出缸电机配置
                {
                    if (control_id == 14)          //复位测试
                    {
						MyDacai.SetScreen(0);  //切换到初始化界面
						
						NVIC_SystemReset();
                    }
                    break;
                }
                default: break;
                }
                break;
            }

            case kCtrlText://文本控件
            {
                Clear(TempData, CMD_MAX_SIZE);//清空缓存
                ExtractStr(msg->param, TempData);//提取有效数据
                RunTemp = Str2Num(TempData);//获取有效数据
                switch (screen_id)        //画面ID
                {
                case 4:                //设置界面   参数保存
                {
                    if (control_id == 1)     //参数码配置
                    {
                        if (!strcmp((char*)TempData, (char*)""))
                        {
//							MyDacai.SetScreen(12);  //切换到root2染色机配置界面
//                            Roor1_Flag = 2;
//                            SoundMsg.JQCWarn(ERRADRR1);
							
							
                            MyDacai.SetScreen(6);  //切换到ROOT1封片机配置界面
                            Roor1_Flag = 1;
                            //											//卡片时将推片电机终点限位失能
                            //	                    MOT[MOTOTP].SetEndCheck(0);
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"penjiao"))   //进入喷胶管理界面
                        {
                            MyDacai.SetScreen(27);
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"1"))
                        {
                            MyDacai.SetScreen(12);  //切换到root2染色机配置界面
                            Roor1_Flag = 2;
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"dingwei"))  //防止染色机快速定位误操作，开机失能快速定位按键，只能输入参数码才能使能
                        {
                            //使能快速定位按键
                            MyDacai.SetControlEnable(13, 7, 1);
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"save"))  //点击保存将所有配置的但是存到一个Flash里，恢复就全部恢复
                        {
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"reset2"))  //染色机程序，缸位布置恢复出厂  浅度复位
                        {
                            My_I2C.WriteOneByte(Add_FIRSTFLAG, 0xFE);//重新读取一边
                            //清空Flash扇区
                            for (uint8_t i = 0; i < 23; i++)
                            {
                                My_Flash.W25QXX_Erase_Sector(i);
                            }
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"HISC"))  //历史记录   清除
                        {
                            My_I2C.WriteTwoByte(Add_HisNum, 0xFFFF);//写
                            //清空Flash扇区  第5块 总计16个扇区  
                            for (uint8_t i = 80; i < 96; i++)
                            {
                                My_Flash.W25QXX_Erase_Sector(i);
                            }
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"FUWEI"))  //染色机程序，缸位布置恢复出厂  深度复位 缸位坐标啥的都复位了
                        {
                            My_I2C.WriteOneByte(Add_FIRSTFLAG, 0xFF);//重新读取一边
                            //清空Flash扇区
                            for (uint8_t i = 0; i < 23; i++)
                            {
                                My_Flash.W25QXX_Erase_Sector(i);
                            }
                            SoundMsg.JQCWarn(ERRADRR1);
                        }
                        else if (!strcmp((char*)TempData, (char*)"CGEN"))   //能修改客户编号 设备编号
                        {
                            ChangUserEn = 1;
                        }
                        else if (!strcmp((char*)TempData, (char*)"FANON"))   //排风扇打开
                        {
                            My_I2C.WriteOneByte(Add_FANONOFF, 1);//写
                            FanOnOff(0);
                        }
                        else if (!strcmp((char*)TempData, (char*)"FANOFF"))   //排风扇关闭
                        {
                            My_I2C.WriteOneByte(Add_FANONOFF, 0);//写
                            FanOnOff(1);
                        }
                        //保存当前大气压的值					
                        else if (!strcmp((char*)TempData, (char*)"qiya"))//保存标准大气压
                        {
                            My_BEEP.Blink(4, 10, 3);
                            MyData.XTOLD = My_Adc.Get(3);//系统压力 初始值
                            My_I2C.WriteTwoByte(Add_XTOLD, MyData.XTOLD);//写
                        }
                        //玻片风扇吹风					
                        else if (!strcmp((char*)TempData, (char*)"bpfon"))//打开
                        {
                            My_BEEP.Blink(4, 10, 3);
                            BP_FAN_EnFlag = 1;
                            My_I2C.WriteOneByte(Add_BP_FAN_En, BP_FAN_EnFlag);//写
                        }
                        else if (!strcmp((char*)TempData, (char*)"bpfoff"))//关闭
                        {
                            My_BEEP.Blink(4, 10, 3);
                            FengChuiJia(1);                                //风扇吹架关	
                            BP_FAN_EnFlag = 0;
                            My_I2C.WriteOneByte(Add_BP_FAN_En, BP_FAN_EnFlag);//写
                        }
                        else if (!strcmp((char*)TempData, (char*)"NRTN"))   //实时上报运行记录关闭 0
                        {
                            NetRealTimFlag = 0;
                            My_I2C.WriteOneByte(Add_NetRealTim, NetRealTimFlag);//写										
                        }
                        else if (!strcmp((char*)TempData, (char*)"NRTY"))   //实时上报运行记录打开 1
                        {
                            NetRealTimFlag = 1;
                            My_I2C.WriteOneByte(Add_NetRealTim, NetRealTimFlag);//写										
                        }
                        else if (!strcmp((char*)TempData, (char*)"openon"))   //打开罩子暂停
                        {
                            My_I2C.WriteOneByte(Add_OPEN_PRO, 0x01);//写
                            MyData.OPEN_PRO = My_I2C.ReadOneByte(Add_OPEN_PRO);//读										
                        }
                        else if (!strcmp((char*)TempData, (char*)"openoff"))   //打开罩子不起作用
                        {
                            My_I2C.WriteOneByte(Add_OPEN_PRO, 0x00);//写 
                            MyData.OPEN_PRO = My_I2C.ReadOneByte(Add_OPEN_PRO);//读										
                        }
                    }
                    else if (control_id == 6)//封片起始位置
                    {
                        if (MyData.MODE == 0)   //喷胶模式1
                        {
                            My_I2C.WriteOneByte(Add_MAPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MAPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;                 //喷胶起始位
                        }
                        else if (MyData.MODE == 1)   //喷胶模式2
                        {
                            My_I2C.WriteOneByte(Add_MBPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MBPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;               //喷胶起始位
                        }
                        else if (MyData.MODE == 2)   //喷胶模式3
                        {
                            My_I2C.WriteOneByte(Add_MCPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MCPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 3)   //喷胶模式4
                        {
                            My_I2C.WriteOneByte(Add_MDPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MDPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 4)   //喷胶模式5
                        {
                            My_I2C.WriteOneByte(Add_MEPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MEPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 5)   //喷胶模式6
                        {
                            My_I2C.WriteOneByte(Add_MFPFGSTAT, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MFPFGSTAT);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGSTAT = RunTemp;             //喷胶起始位
                        }
                    }
                    else if (control_id == 7)  //封片长度
                    {
                        if (MyData.MODE == 0)   //喷胶模式1
                        {
                            My_I2C.WriteOneByte(Add_MAFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MAFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;                 //喷胶起始位
                        }
                        else if (MyData.MODE == 1)   //喷胶模式2
                        {
                            My_I2C.WriteOneByte(Add_MBFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MBFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;               //喷胶起始位
                        }
                        else if (MyData.MODE == 2)   //喷胶模式3
                        {
                            My_I2C.WriteOneByte(Add_MCFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MCFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 3)   //喷胶模式4
                        {
                            My_I2C.WriteOneByte(Add_MDFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MDFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 4)   //喷胶模式5
                        {
                            My_I2C.WriteOneByte(Add_MEFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MEFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 5)   //喷胶模式6
                        {
                            My_I2C.WriteOneByte(Add_MFFPGLTH, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MFFPGLTH);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.FPGLTH = RunTemp;             //喷胶起始位
                        }
                    }
                    else if (control_id == 8)  //喷胶压力
                    {
                        if (MyData.MODE == 0)   //喷胶模式1
                        {
                            My_I2C.WriteOneByte(Add_MAPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MAPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;                 //喷胶起始位
                        }
                        else if (MyData.MODE == 1)   //喷胶模式2
                        {
                            My_I2C.WriteOneByte(Add_MBPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MBPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;               //喷胶起始位
                        }
                        else if (MyData.MODE == 2)   //喷胶模式3
                        {
                            My_I2C.WriteOneByte(Add_MCPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MCPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 3)   //喷胶模式4
                        {
                            My_I2C.WriteOneByte(Add_MDPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MDPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 4)   //喷胶模式5
                        {
                            My_I2C.WriteOneByte(Add_MEPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MEPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;             //喷胶起始位
                        }
                        else if (MyData.MODE == 5)   //喷胶模式6
                        {
                            My_I2C.WriteOneByte(Add_MFPFGPRES, RunTemp);//写
                            RunTemp = My_I2C.ReadOneByte(Add_MFPFGPRES);//读
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                            MyData.PFGPRES = RunTemp;             //喷胶起始位
                        }
                        My_Dac.Set1(MyData.PFGPRES * 40);               //设定比例阀的电压
                    }
                    else if (control_id == 9)  //系统压力 Kpa
                    {
                        My_I2C.WriteOneByte(Add_SYSPRES, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_SYSPRES);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        SetTextValue(6, 27, RunTemp);                //ROOT1显示
                        MyData.SYSPRES = RunTemp;                //系统压力
                    }
                    else if (control_id == 16)            //多少片提醒
                    {
                        My_I2C.WriteOneByte(Add_REANUM, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_REANUM);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyFlag.REANUM = RunTemp;                 //多少片提示
                        MyRanseMsg.ReadGang_data();     //读取缸位信息更新监控列表
                    }
                    else if (control_id == 26)            //提前开阀时间
                    {
                        My_I2C.WriteOneByte(Add_PRETIME, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_PRETIME);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyFlag.PRETIME = RunTemp;                 //提前开阀时间
                    }
                    else if (control_id == 31)            //报警间隔
                    {
                        My_I2C.WriteOneByte(Add_WARNINTER, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_WARNINTER);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyFlag.WARNINTER = RunTemp;                 //报警间隔时长
                    }
                    else if (control_id == 32)            //报警次数
                    {
                        My_I2C.WriteOneByte(Add_WARNTIME, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_WARNTIME);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyFlag.WARNTIME = RunTemp;                 //报警次数
                    }
                    break;
                }
                case 5:                 //历史界面
                {
                    if (control_id == 25)   //输入要显示的天数
                    {
                        Cha_Flag = 1;
                        MyDacai.DataList_clear(5, 5);
                        MyFengWok.Read_History(RunTemp);
                        MyDacai.SetControlVisiable(5, 6, 0);
                    }
                    break;
                }
                case 6:                //Root1  封片部分储存
                {
                    if (control_id == 27)            //设定系统压力
                    {
                        My_I2C.WriteOneByte(Add_SYSPRES, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_SYSPRES);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        SetTextValue(4, 9, RunTemp);//显示
                        MyData.SYSPRES = RunTemp;                 //
                    }
                    else if (control_id == 28)            //压力矫正系数
                    {
                        My_I2C.WriteOneByte(Add_PLAPRES, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_PLAPRES);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.PLAPRES = RunTemp;                 //
                    }
                    break;
                }
                case 7:                //Root1  吸弹窗控制
                {
                    if (control_id == 5)            //设定吸片电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_XPRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定吸片电机工作速度
                    {
                        My_I2C.WriteTwoByte(Add_XPSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPSPD = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定吸片电机工作位置
                    {
                        My_I2C.WriteTwoByte(Add_XPWRK, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPWRK);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPWRK = RunTemp;                 //
                    }
                    else if (control_id == 8)            //设定吸片电机吸片位置
                    {
                        My_I2C.WriteTwoByte(Add_XPXPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPXPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPXPD = RunTemp;                 //
                    }
                    else if (control_id == 9)            //设定吸片电机废片位置
                    {
                        My_I2C.WriteTwoByte(Add_XPFPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPFPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPFPD = RunTemp;                 //
                    }
                    else if (control_id == 10)            //设定吸片电机废片延时
                    {
                        My_I2C.WriteTwoByte(Add_XPDLY, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XPDLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.XPDLY = RunTemp;                 //
                    }
                    break;
                }
                case 8:                //Root1  压片电机控制
                {
                    if (control_id == 5)            //设定压片电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_YPRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定压片电机工作速度
                    {
                        My_I2C.WriteTwoByte(Add_YPSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPSPD = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定压片电机压片速度
                    {
                        My_I2C.WriteTwoByte(Add_YPYPSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPYPSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPYPSPD = RunTemp;                 //
                    }
                    else if (control_id == 8)            //设定压片电机压片位置
                    {
                        My_I2C.WriteTwoByte(Add_YPWRK, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPWRK);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPWRK = RunTemp;                 //
                    }
                    else if (control_id == 9)            //设定压片电机吸片位置
                    {
                        My_I2C.WriteTwoByte(Add_YPALL, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPALL);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPALL = RunTemp;                 //
                    }
                    else if (control_id == 10)            //设定压片电机压片距离
                    {
                        My_I2C.WriteTwoByte(Add_YPEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPEND = RunTemp;                 //
                    }
                    else if (control_id == 11)            //设定压片电机压片延时
                    {
                        My_I2C.WriteTwoByte(Add_YPDLY, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YPDLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.YPDLY = RunTemp;                 //
                    }
                    break;
                }
                case 9:                //Root1  推片电机控制
                {
                    if (control_id == 5)            //设定推片电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_TPRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定推片电机检测速度
                    {
                        My_I2C.WriteTwoByte(Add_TPSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPSPD = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定推片电机工作速度
                    {
                        My_I2C.WriteTwoByte(Add_TPSP2, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPSP2);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPSP2 = RunTemp;                 //
                    }
                    else if (control_id == 8)            //设定推片电机喷胶速度
                    {
                        My_I2C.WriteTwoByte(Add_TPSP3, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPSP3);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPSP3 = RunTemp;                 //
                    }
                    else if (control_id == 9)            //设定推片电机检测位置
                    {
                        My_I2C.WriteTwoByte(Add_TPCHK, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPCHK);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPCHK = RunTemp;                 //
                    }
                    else if (control_id == 10)            //设定推片电机喷胶位置
                    {
                        My_I2C.WriteTwoByte(Add_TPPRE, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPPRE);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPPRE = RunTemp;                 //
                    }
                    else if (control_id == 11)            //设定推片电机终点位置
                    {
                        My_I2C.WriteTwoByte(Add_TPEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPEND = RunTemp;                 //
                    }
                    else if (control_id == 12)            //设定喷胶延时
                    {
                        My_I2C.WriteTwoByte(Add_TPDLY, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPDLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPDLY = RunTemp;                 //
                    }
                    else if (control_id == 22)            //设定喷胶延时  特殊的
                    {
                        My_I2C.WriteTwoByte(Add_TPDLY1, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPDLY1);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPDLY1 = RunTemp;                 //
                    }
                    else if (control_id == 23)            //设定长时间不喷胶的时间上限
                    {
                        My_I2C.WriteTwoByte(Add_TPTimeUP, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPTimeUP);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPTimeUP = RunTemp;                 //
                    }
                    else if (control_id == 24)            //喷胶后延时
                    {
                        My_I2C.WriteTwoByte(Add_TPAfterDLY, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_TPAfterDLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPAfterDLY = RunTemp;                 //
                    }
                    else if (control_id == 25)            //开机喷胶延时
                    {
                        My_I2C.WriteTwoByte(Add_OPEN_TPDLY, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_OPEN_TPDLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.TPSTARTDLY = RunTemp;                 //
                    }
                    break;
                }
                case 10:                //Root1  升降电机控制
                {
                    if (control_id == 5)            //设定升降电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_SJRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定升降电机工作速度
                    {
                        My_I2C.WriteTwoByte(Add_SJSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJSPD = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定升降电机工作位置
                    {
                        My_I2C.WriteTwoByte(Add_SJWRK, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJWRK);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJWRK = RunTemp;                 //
                    }
                    else if (control_id == 8)            //设定升降电机单片长度
                    {
                        My_I2C.WriteTwoByte(Add_SJONE, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJONE);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJONE = RunTemp;                 //
                    }
                    else if (control_id == 9)            //设定升降电机单片补偿
                    {
                        My_I2C.WriteTwoByte(Add_SJGAN, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJGAN);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJGAN = RunTemp;                 //
                    }
                    else if (control_id == 10)            //设定升降电机送架位置
                    {
                        My_I2C.WriteTwoByte(Add_SJEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_SJEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.SJEND = RunTemp;                 //
                    }
                    break;
                }
                case 11:                //Root1  叉子电机控制
                {
                    if (control_id == 5)            //设定叉子电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_CZRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CZRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CZRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定叉子工作速度
                    {
                        My_I2C.WriteTwoByte(Add_CZSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CZSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CZSPD = RunTemp;                 //
                    }
                    else if (control_id == 11)            //设定叉子水平位置
                    {
                        My_I2C.WriteTwoByte(Add_CZEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CZEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CZEND = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定叉子打架子位置
                    {
                        My_I2C.WriteTwoByte(Add_H_CZHA_DIS, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_H_CZHA_DIS);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.H_CZHA_DIS = RunTemp;
                    }
                    else if (control_id == 18)            //设定小车复位速度
                    {
                        My_I2C.WriteOneByte(Add_CARRST, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_CARRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CARRST = RunTemp;                 //
                    }
                    else if (control_id == 19)            //设定小车工作速度
                    {
                        My_I2C.WriteTwoByte(Add_CARSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CARSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CARSPD = RunTemp;                 //
                    }
                    else if (control_id == 20)            //设定小车工作位置
                    {
                        My_I2C.WriteTwoByte(Add_CAREND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CAREND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CAREND = RunTemp;
                    }
                    else if (control_id == 21)            //叉子沥液等待时间
                    {
                        My_I2C.WriteOneByte(Add_CZLY, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_CZLY);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        CZLYTim = RunTemp;
                    }
                    break;
                }
                case 12:                //Root2  染色机X Y  Z电机配置参数
                {
                    if (control_id == 10)            //X轴电机复位值
                    {
                        My_I2C.WriteTwoByte(Add_XREST, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_XREST);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.XREST = RunTemp;                 //
                    }
                    else if (control_id == 11)            //X轴空架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_X_EMPTY_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_X_EMPTY_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.X_EMPTY_SPD = RunTemp;                 //
                    }
                    else if (control_id == 12)            //X轴带架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_X_OCC_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_X_OCC_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.X_OCC_SPD = RunTemp;                 //
                    }
                    else if (control_id == 13)            //X轴控件电机抓取速度
                    {
                        My_I2C.WriteTwoByte(Add_X_ZHA_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_X_ZHA_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.X_ZHA_SPD = RunTemp;                 //
                    }
                    else if (control_id == 14)            //X轴电机抓取距离
                    {
                        My_I2C.WriteTwoByte(Add_X_ZHA_DIS, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_X_ZHA_DIS);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.X_ZHA_DIS = RunTemp;                 //
                    }
                    else if (control_id == 32)            //X轴抓取补偿
                    {
                        My_I2C.WriteTwoByte(Add_X_ZQ_GAIN, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_X_ZQ_GAIN);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.X_ZQ_GAIN = RunTemp;                 //
                    }
                    else if (control_id == 15)            //Y轴电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_YREST, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_YREST);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.YREST = RunTemp;                 //
                    }
                    else if (control_id == 16)            //Y轴空架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_Y_EMPTY_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Y_EMPTY_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Y_EMPTY_SPD = RunTemp;                 //
                    }
                    else if (control_id == 17)            //Y轴带架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_Y_OCC_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Y_OCC_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Y_OCC_SPD = RunTemp;                 //
                    }
                    else if (control_id == 18)            //Z轴电机复位值
                    {
                        My_I2C.WriteTwoByte(Add_ZREST, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_ZREST);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.ZREST = RunTemp;                 //
                    }
                    else if (control_id == 19)            //Z轴空架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_Z_RUN_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_RUN_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_RUN_SPD = RunTemp;                 //
                    }
                    else if (control_id == 20)            //Z轴带架电机速度
                    {
                        My_I2C.WriteTwoByte(Add_Z_SLW_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_SLW_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_SLW_SPD = RunTemp;                 //
                    }
                    else if (control_id == 21)            //Z轴沥液位置
                    {
                        My_I2C.WriteTwoByte(Add_Z_LYWAIT, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_LYWAIT);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_LYWAIT = RunTemp;                 //
                    }
                    else if (control_id == 22)            //Z轴甩片位置
                    {
                        My_I2C.WriteTwoByte(Add_Z_SPPO, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_SPPO);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_SPPO = RunTemp;                 //
                    }
                    else if (control_id == 23)            //Z轴搅拌位置
                    {
                        My_I2C.WriteTwoByte(Add_Z_JBPO, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_JBPO);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_JBPO = RunTemp;                 //
                    }
                    else if (control_id == 31)            //Z轴搅拌电机速度
                    {
                        My_I2C.WriteTwoByte(Add_Z_JB_SPD, (uint16_t)RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Z_JB_SPD);//读
                        SetTextValue1(screen_id, control_id, (uint16_t)RunTemp);//显示
                        MyData.Z_JB_SPD = RunTemp;                 //
                    }
                    break;
                }
                case 13:                //Root2  缸位定位界面
                {
                    if (control_id == 1)            //缸位编号 读取缸位号然后读取缸位的地址
                    {
                        MyRanseMsg.GangNum = RunTemp;      //当前缸位
                        MyHand.HandNow = RunTemp - 1;
                        MyHand.HandNext = RunTemp - 1;
                        MyRanseMsg.SYS_GANG[MyHand.HandNext].X = My_I2C.ReadTwoByte((RunTemp - 1) * 6 + 0x60);
                        MyRanseMsg.SYS_GANG[MyHand.HandNext].Y = My_I2C.ReadTwoByte((RunTemp - 1) * 6 + 0x62);
                        MyRanseMsg.SYS_GANG[MyHand.HandNext].Z = My_I2C.ReadTwoByte((RunTemp - 1) * 6 + 0x64);

                        SetTextValue(screen_id, 2, MyRanseMsg.SYS_GANG[MyHand.HandNext].X);//显示
                        SetTextValue(screen_id, 3, MyRanseMsg.SYS_GANG[MyHand.HandNext].Y);//显示
                        SetTextValue(screen_id, 4, MyRanseMsg.SYS_GANG[MyHand.HandNext].Z);//显示
                    }
                    else if (control_id == 2)            //缸位的X坐标
                    {
                        My_I2C.WriteTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x60, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x60);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyRanseMsg.SYS_GANG[MyRanseMsg.GangNum - 1].X = RunTemp;
                    }
                    else if (control_id == 3)            //缸位的Y坐标
                    {
                        My_I2C.WriteTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x62, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x62);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyRanseMsg.SYS_GANG[MyRanseMsg.GangNum - 1].Y = RunTemp;
                    }
                    else if (control_id == 4)            //缸位的Z坐标
                    {
                        My_I2C.WriteTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x64, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte((MyRanseMsg.GangNum - 1) * 6 + 0x64);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyRanseMsg.SYS_GANG[MyRanseMsg.GangNum - 1].Z = RunTemp;
                    }
                    else if (control_id == 12)            //烤缸SC误差值
                    {
                        My485_uart6.SetTemp(0x1B, RunTemp * 10);
                    }
                    else if (control_id == 27)           //试剂1SC误差值
                    {
                        My485_uart6.SetTemp(0x2D, RunTemp * 10);
                    }
                    else if (control_id == 28)           //试剂2SC误差值
                    {
                        My485_uart6.SetTemp(0x3F, RunTemp * 10);
                    }
                    else if (control_id == 29)          //到位Y轴前进距离
                    {
                        My_I2C.WriteTwoByte(Add_Y_GO_DIS, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Y_GO_DIS);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.Y_GO_DIS = RunTemp;                 //
                    }
                    else if (control_id == 31)          //生产场地  1宁波  2山东
                    {
                        My_I2C.WriteOneByte(Add_Produc, RunTemp);//写
                        RunTemp = My_I2C.ReadOneByte(Add_Produc);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                    }
                    else if (control_id == 33)          //生产日期
                    {
                        My_I2C.WriteTwoByte(Add_Data_P, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_Data_P);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                    }
                    else if (control_id == 34)          //生产数量
                    {
                        if (ChangUserEn == 1)
                        {
                            My_I2C.WriteTwoByte(Add_Produc_N, RunTemp);//写
                            RunTemp = My_I2C.ReadTwoByte(Add_Produc_N);//读
                            Produc_N = RunTemp;
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                        }
                    }
                    else if (control_id == 13)       //物联网用户名
                    {
                        if (ChangUserEn == 1)
                        {
                            My_I2C.WriteTwoByte(Add_WL_num, RunTemp);//写
                            RunTemp = My_I2C.ReadTwoByte(Add_WL_num);//读
                            Produc_WLUser = RunTemp;
                            SetTextValue(screen_id, control_id, RunTemp);//显示
                        }
                    }
                    break;
                }
                case 14:       //程序步骤详情
                {
                    if (control_id == 5)   //程序名称
                    {
                        snprintf((char*)MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.Name, 20, "%s", (char*)TempData);
                    }
                    break;
                }
                case 15:     //步骤设置界面
                {
                    if (control_id == 17)            //步骤时间
                    {
                        TempStr.Time = RunTemp;
                    }
                    break;
                }
                case 16:  //试剂名称创建界面
                {
                    if (control_id == 9)   //试剂名
                    {
                        // 将 TempData 作为字符串写入 ReagName，最大长度为 20，自动处理 \0
                        snprintf((char*)ReagName, sizeof(ReagName), "%s", (char*)TempData);
                    }
                    else if (control_id == 17)    //最大染色片数
                    {
                        MyRanseMsg.MyGang.GangData[MyRanseMsg.Gang_Index - 1].AllUseP = RunTemp;
                    }
                    break;
                }
                case 18:   //监控状态详情
                {
                    if (control_id == 3)            //烤缸温度
                    {
                        My_I2C.WriteOneByte(Add_KaogangT, RunTemp);   //写
                        RunTemp = My_I2C.ReadOneByte(Add_KaogangT);  //读
                        SetTextValue(screen_id, control_id, RunTemp);  //显示
                        MyData.KaogangT = RunTemp;                   //烤缸温度
                        My485_uart6.SetTemp(0, MyData.KaogangT * 10);
                    }
                    else if (control_id == 35)            //试剂1温度
                    {
                        My_I2C.WriteOneByte(Add_Reag1T, RunTemp);   //写
                        RunTemp = My_I2C.ReadOneByte(Add_Reag1T);  //读
                        SetTextValue(screen_id, control_id, RunTemp);  //显示
                        MyData.Reag1T = RunTemp;                 //试剂1温度
                        My485_uart6.SetTemp(1, MyData.Reag1T * 10);
                    }
                    else if (control_id == 36)            //试剂2温度
                    {
                        My_I2C.WriteOneByte(Add_Reag2T, RunTemp);   //写
                        RunTemp = My_I2C.ReadOneByte(Add_Reag2T);  //读
                        SetTextValue(screen_id, control_id, RunTemp);  //显示
                        MyData.Reag2T = RunTemp;                   //试剂2温度
                        My485_uart6.SetTemp(2, MyData.Reag2T * 10);
                    }
                    break;
                }
                case 27:   //喷胶管理界面
                {
                    My_I2C.WriteOneByte(Add_PJBC1 + (control_id - 1), RunTemp);   //写喷胶补偿
                    PJBC[control_id - 1] = My_I2C.ReadOneByte(Add_PJBC1 + (control_id - 1));  //读
                    SetTextValue(screen_id, control_id, PJBC[control_id - 1]);  //显示
                    break;
                }

                case 26:     //自动点胶针按钮控件
                {
                    if (control_id == 5)            //设定点胶针复位速度
                    {
                        My_I2C.WriteTwoByte(Add_DJRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJRST = RunTemp;                 //
                    }
                    else if (control_id == 6)            //设定点胶针工作速度
                    {
                        My_I2C.WriteTwoByte(Add_DJSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJSPD = RunTemp;                 //
                    }
                    else if (control_id == 7)            //设定点胶针浸针位置
                    {
                        My_I2C.WriteTwoByte(Add_DJJZW, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJJZW);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJJZW = RunTemp;                 //
                    }
                    else if (control_id == 8)            //设定点胶针废胶位置
                    {
                        My_I2C.WriteTwoByte(Add_DJFJW, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJFJW);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJFJW = RunTemp;                 //
                    }
                    else if (control_id == 9)            //设定点胶针点胶位置
                    {
                        My_I2C.WriteTwoByte(Add_DJDJW, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJDJW);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJDJW = RunTemp;                 //
                    }
                    else if (control_id == 10)            //设定点胶针废胶喷时长
                    {
                        My_I2C.WriteTwoByte(Add_DJFJYT, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJFJYT);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJFJYT = RunTemp;                 //
                    }
                    else if (control_id == 20)            //设定开机喷胶喷胶时长
                    {
                        My_I2C.WriteTwoByte(Add_powerOnGlueDelay, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_powerOnGlueDelay);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.powerOnGlueDelay = RunTemp;                 //
                    }
                    else if (control_id == 21)            //设定点胶针废胶喷后延时
                    {
                        My_I2C.WriteTwoByte(Add_DJFJHYT, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJFJHYT);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJFJHYT = RunTemp;                 //
                    }
                    else if (control_id == 27)            //设定点胶针抬起位
                    {
                        My_I2C.WriteTwoByte(Add_DJTQW, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_DJTQW);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.DJTQW = RunTemp;                 //
                    }
                    break;
                }

                case 30:                //Root1  玻片架储存测试
                {
                    if (control_id == 1)            //玻片存储前后复位速度
                    {
                        My_I2C.WriteTwoByte(Add_CCQHRS, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHRS);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHRS = RunTemp;                 //
                    }
                    else if (control_id == 2)            //玻片存储前后工作速度
                    {
                        My_I2C.WriteTwoByte(Add_CCQHWS, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHWS);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHWS = RunTemp;                 //
                    }
                    else if (control_id == 3)            //玻片存储前后复位距离
                    {
                        My_I2C.WriteTwoByte(Add_CCQHRD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHRD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHRD = RunTemp;                 //
                    }
                    else if (control_id == 4)            //玻片存储前后储存位置1
                    {
                        My_I2C.WriteTwoByte(Add_CCQHD1, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHD1);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHD1 = RunTemp;                 //
                    }
                    else if (control_id == 5)            //玻片存储前后储存位置2
                    {
                        My_I2C.WriteTwoByte(Add_CCQHD2, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHD2);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHD2 = RunTemp;                 //
                    }
                    else if (control_id == 6)            //玻片存储前后储存位置3
                    {
                        My_I2C.WriteTwoByte(Add_CCQHD3, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHD3);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHD3 = RunTemp;                 //
                    }
                    else if (control_id == 7)            //玻片存储前后储存位置4
                    {
                        My_I2C.WriteTwoByte(Add_CCQHD4, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CCQHD4);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CCQHD4 = RunTemp;                 //            //
                    }
                    break;
                }
                case 29:  //ARS智能染色界面
                {
                    if (control_id >= 21 && control_id <= 30)   //多少天 多少片后  2个字节
                    {
                        MyFlag.ARS_GAfterp[control_id - 21] = RunTemp;
                        My_I2C.WriteTwoByte(0x201 + 6 * (control_id - 21), RunTemp);//写
                    }
                    else if (control_id >= 31 && control_id <= 40)   //每隔多少天 每隔多少片  2个字节
                    {
                        MyFlag.ARS_GEvery[control_id - 31] = RunTemp;
                        My_I2C.WriteTwoByte(0x203 + 6 * (control_id - 31), RunTemp);//写
                    }
                    else if (control_id >= 41 && control_id <= 50)   //增加多少秒    1个字节
                    {
                        MyFlag.ARS_GTimAdd[control_id - 41] = RunTemp;
                        My_I2C.WriteOneByte(0x205 + 6 * (control_id - 41), RunTemp);//写
                    }
                    break;
                }
                case 32:  //进出缸电机配置界面
                {
                    if (control_id == 2)            //进缸电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_JGRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_JGRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.JGRST = RunTemp;                 //
                    }
					else if (control_id == 4)            //出缸电机复位速度
                    {
                        My_I2C.WriteTwoByte(Add_CGRST, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CGRST);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CGRST = RunTemp;                 //
                    }
					
					else if (control_id == 6)            //进缸工作速度
                    {
                        My_I2C.WriteTwoByte(Add_JGSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_JGSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.JGSPD = RunTemp;                 //
                    }
					else if (control_id == 8)            //出缸工作速度
                    {
                        My_I2C.WriteTwoByte(Add_CGSPD, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CGSPD);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CGSPD = RunTemp;                 //
                    }
					
					else if (control_id == 10)            //进缸-出位置
                    {
                        My_I2C.WriteTwoByte(Add_JGEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_JGEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.JGEND = RunTemp;                 //
                    }
					else if (control_id == 12)            //出缸-出位置
                    {
                        My_I2C.WriteTwoByte(Add_CGEND, RunTemp);//写
                        RunTemp = My_I2C.ReadTwoByte(Add_CGEND);//读
                        SetTextValue(screen_id, control_id, RunTemp);//显示
                        MyData.CGEND = RunTemp;                 //
                    }
                    break;
                }
				default: break;
                }
                break;
            }
            case kCtrlHistory://历史记录
            {
                switch (screen_id)   //画面ID
                {

                    if (control_id == 21)   //单击程序详情列表框行，弹出步骤设置界面
                    {
                        MyDacai.SetScreen(15);    //切换界面程序步骤详情
                    }
                default:break;
                }
                break;
            }

            case kCtrlSlider://滑动条
            {
                switch (screen_id)//画面ID
                {
                case 4:                      //设置界面
                {
                    if (control_id == 17)      //音量控制
                    {
                        //CHV30语音芯片
                        MyFlag.VOLUME = (msg->param[3]) * 2;//记录音量大小值
                        My_I2C.WriteOneByte(Add_VOLUME, MyFlag.VOLUME);//写
                        MyFlag.VOLUME = My_I2C.ReadOneByte(Add_VOLUME);//读
                        MyFlag.VOLUME = ((MyFlag.VOLUME - 1 + 0xE0) > 0xEF) ? 0xEF : (MyFlag.VOLUME - 1 + 0xE0);
                        //报警
                        SoundMsg.JQCWarn(MyFlag.VOLUME);
                    }
                    break;
                }
                default: break;
                }
                break;
            }
            case kCtrlTable:
            {

                break;
            }
            case kCtrlMenu:  //菜单控件
            {
                switch (screen_id)   //画面ID
                {
                case 15:                    //步骤设置界面
                {
                    if (control_id == 21)      //优先级别
                    {
                        if (msg->param[0] == 0)                   //普通按键
                        {
                            TempStr.Mode = 0;
                        }
                        else if (msg->param[0] == 1)        //优先按键
                        {
                            TempStr.Mode = 1;
                        }
                        else if (msg->param[0] == 2)       //精确按键
                        {
                            TempStr.Mode = 2;
                        }
                    }
                    else if (control_id == 22)    //搅拌次数
                    {
                        if (msg->param[0] == 0)                   //0次
                        {
                            TempStr.Jiao = 0;
                        }
                        else if (msg->param[0] == 1)        //1次
                        {
                            TempStr.Jiao = 1;
                        }
                        else if (msg->param[0] == 2)       //2次
                        {
                            TempStr.Jiao = 2;
                        }
                        else if (msg->param[0] == 3)    //3次
                        {
                            TempStr.Jiao = 3;
                        }
                        else if (msg->param[0] == 4)   //4次
                        {
                            TempStr.Jiao = 4;
                        }
                    }
                    else if (control_id == 23)   //甩片次数
                    {
                        if (msg->param[0] == 0)                   //0次
                        {
                            TempStr.SHuai = 0;
                        }
                        else if (msg->param[0] == 1)        //1次
                        {
                            TempStr.SHuai = 1;
                        }
                        else if (msg->param[0] == 2)       //2次
                        {
                            TempStr.SHuai = 2;
                        }
                        else if (msg->param[0] == 3)    //3次
                        {
                            TempStr.SHuai = 3;
                        }
                        else if (msg->param[0] == 4)   //4次
                        {
                            TempStr.SHuai = 4;
                        }
                    }
                    else if (control_id == 24)   //沥液速度
                    {
                        if (msg->param[0] == 0)                   //不沥液：Z轴直接以Z_RUN_SPD回原点，不在沥液位停顿
                        {
                            TempStr.LiYe = 0;
                        }
                        else if (msg->param[0] == 1)        //1挡
                        {
                            TempStr.LiYe = 1;
                        }
                        else if (msg->param[0] == 2)       //2挡
                        {
                            TempStr.LiYe = 2;
                        }
                        else if (msg->param[0] == 3)    //3挡
                        {
                            TempStr.LiYe = 3;
                        }
                        else if (msg->param[0] == 4)   //4挡
                        {
                            TempStr.LiYe = 4;
                        }
                    }
                    break;
                }
                default: break;
                }
                break;
            }
            default:
                break;
            }
        }
        break;
    }
    }
}




