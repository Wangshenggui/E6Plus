#ifndef __MONITOR_SCREEN_H
#define __MONITOR_SCREEN_H

#include "dacai.h"
#include "RanseMsg.h"
#include "FengpianMsg.h"

class MonitorScreen
{
public:
    // 控件事件回调
    void ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id);
};

#endif