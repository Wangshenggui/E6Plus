#ifndef __ROOT1_SCREEN_H
#define __ROOT1_SCREEN_H

#include "dacai.h"
#include "RanseMsg.h"
#include "FengpianMsg.h"

class Root1Screen
{
public:
    // 控件事件回调
    void ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id);
    // root1界面弹窗
    void HandleMotorPopup(uint16_t screen_id, PCTRL_MSG msg, u8 control_id);
};

#endif