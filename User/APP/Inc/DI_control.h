#ifndef _DI_CONTROL_H
#define _DI_CONTROL_H

#include "DI_fsm.h"
#include "DigitalInput.h"

#ifdef __cplusplus
extern "C"
{
#endif

    void app_di_fsm_init();
    void app_di_fsm_run(uint32_t tick);

#ifdef __cplusplus
}
#endif

#endif
