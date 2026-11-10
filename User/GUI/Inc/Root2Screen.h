#ifndef __ROOT2_SCREEN_H
#define __ROOT2_SCREEN_H

#include "dacai.h"
#include "RanseMsg.h"
#include "FengpianMsg.h"

class Root2Screen
{
public:
    // 控件事件回调
    void ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id);
    // root2界面弹窗
    void HandleMotorPopup(uint16_t screen_id, PCTRL_MSG msg, u8 control_id);
};

#endif