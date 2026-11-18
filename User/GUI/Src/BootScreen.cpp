/* 启动界面 */
#include "BootScreen.h"

void BootScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    switch (control_id)
    {
        case 1: //R商标    点胶针脉塔电机没配置0点    立三电机XYZ没配置0点点击R默认这几个电机都完成复位了
        {
            MyRst.FLG_RST_DJZD = 0x80;
            MyRst.FLG_RST_RALL = 0xff;
            SoundMsg.JQCWarn(ERRADRR1);
        }
        break;
    default:
        break;
    }
}

