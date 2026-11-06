#include "InOutVat.h"
#include "MotorReset.h"
#include "Auxiliary.h"
#include "FengpianMsg.h"
#include "features.h"

extern MOTO MOT[15];                  //15个电机
extern DATA_Str MyData;          //电机配置结构体 喷胶等
extern RST_Str MyRst;            //电机复位完成标志
extern FengWork MyFengWok;      //封片机操作
extern uint8_t  Fengpian_State;              //封片状态

InOutVat_Structure invat_fsm = 
{
    IOV_STATE_IDLE,
};

void InVat_Fsm(InOutVat_Structure* fsm, uint32_t tick);

void InOutVat_Fsm(uint32_t tick)
{
    InVat_Fsm(&invat_fsm, tick);
}

void InVat_Fsm(InOutVat_Structure* fsm, uint32_t tick)
{
    switch(fsm->state)
    {
        // 空闲
        case(IOV_STATE_IDLE):
        {
            
        }
        break;
        
        // 启动
        case(IOV_STATE_START):
        {
            // 在里面
            if (!MOT[MOTOJG].Rst_Read())
            {
                JINGANG_DENG(0);
            }
        }
        break;
    }
}


