#include "InOutVat.h"
#include "MotorReset.h"
#include "Auxiliary.h"
#include "FengpianMsg.h"
#include "features.h"
#include "Interface.h"

extern MOTO MOT[15];           // 15个电机
extern DATA_Str MyData;        // 电机配置结构体 喷胶等
extern RST_Str MyRst;          // 电机复位完成标志
extern FengWork MyFengWok;     // 封片机操作
extern uint8_t Fengpian_State; // 封片状态
extern uint8_t FengTaskFlag; // 单独封片标志位

extern void TestRanse(void);

uint8_t OutVat_Lock = 0;

/* 进出缸结构体 */
struct InOutVat_Structure
{
    IOV_STATE state;
    bool vat_rack_flag; // 进出缸架子检测标志位
    bool has_rack_flag; // 有架子标志位

    uint8_t motor_index; // 电机索引
    s16 Out_End;         // 出位置
    s16 rst_speed;       // 复位速度
    s16 speed;           // 工作速度

    GPIO_TypeDef *GPIOx; // 灯端口
    uint16_t GPIO_Pin;   // 灯引脚
};

InOutVat_Structure invat_fsm =
    {
        IOV_STATE_IDLE, // 初始状态
        false,          // 进出缸架子检测标志位
        false,          // 有架子标志位

        MOTOJG, // 电机索引
        1000,   // 出位置
        50,     // 复位速度
        20,     // 工作速度

        GPIOE,      // 灯端口
        GPIO_PIN_2, // 灯引脚
};

InOutVat_Structure outvat_fsm =
    {
        IOV_STATE_IDLE, // 初始状态
        false,          // 进出缸架子检测标志位
        false,          // 有架子标志位

        MOTOCG, // 电机索引
        1000,   // 出位置
        50,     // 复位速度
        20,     // 工作速度

        GPIOE,      // 灯端口
        GPIO_PIN_3, // 灯引脚
};

void InVat_Fsm(InOutVat_Structure *fsm, uint32_t tick);

static void RefreshOutVatOccupancy(void)
{
    const bool occupied[2] = {!JIAZI1_IN, !JIAZI2_IN};
    for (uint8_t i = 0; i < 2; i++)
    {
        const uint8_t gang = 17 + i;
        const bool wasOccupied = MyZhan[gang].Zhan != 0;
        if (occupied[i])
        {
            if (!wasOccupied)
            {
                MyZhan[gang].Zhan = 0xFF;
            }
        }
        else if (wasOccupied)
        {
            MyZhan[gang].Zhan = 0;
            MyZhan[gang].InUse = 0;
        }
        // 空缸的 InUse 可能属于尚未到达的精确步骤，不能按传感器清除。
        if (occupied[i] != wasOccupied)
        {
            MyDacai.AnimationPlayFrame(2, 1 + gang, occupied[i] ? 1 : 0);
            if (!occupied[i])
            {
                MyDacai.SetTextValue(2, 57 + gang, (uint8_t *)"  ");
            }
        }
    }
}

void InOutVat_Fsm(uint32_t tick)
{
    InVat_Fsm(&invat_fsm, tick);
    InVat_Fsm(&outvat_fsm, tick);
    if (IsOutVatReady() && !OutVat_Lock)
    {
        RefreshOutVatOccupancy();
    }
}

//////////////////////
bool IsInVatOccupied(void)
{
    const uint8_t gangNum = MyRanseMsg.FindGangByName("进缸");
    if (gangNum == 0)
    {
        return false;
    }
    const uint8_t gang = gangNum - 1;
    if (MyZhan[gang].Zhan || MyZhan[gang].InUse)
    {
        return true;
    }
    // 搬运启动时会提前清除缸位标记，任务离开进缸后才允许抽屉弹出。
    for (uint8_t i = 0; i < RunALL; i++)
    {
        if (MyProgRun[i].progNum && MyProgRun[i].nowGang == gang)
        {
            return true;
        }
    }
    return false;
}

bool SetInVat_State(IOV_STATE state)
{
    if (state == IOV_STATE_START &&
        (invat_fsm.state != IOV_STATE_IDLE || MOT[MOTOJG].Get_States() ||
         (!MOT[MOTOJG].Rst_Read() && IsInVatOccupied())))
    {
        return false;
    }
    invat_fsm.state = state;
    return true;
}
void SetOutVat_State(IOV_STATE state)
{
    if (state == IOV_STATE_START &&
        (OutVat_Lock || outvat_fsm.state == IOV_STATE_START || outvat_fsm.state == IOV_STATE_RUN ||
         MOT[MOTOCG].Get_States()))
    {
        return;
    }
    outvat_fsm.state = state;
}

bool IsOutVatReady(void)
{
    return outvat_fsm.state == IOV_STATE_IDLE &&
           !MOT[MOTOCG].Get_States() && !CHUGANG_IN;
}

void RequestOutVat(void)
{
    if (OutVat_Lock)
    {
        return;
    }
    SetOutVat_State(IOV_STATE_START);
    if (!JIAZI1_IN || !JIAZI2_IN)
    {
        MyDacai.SetScreen(21);
    }
    else if (!CHUGANG_IN)
    {
        MyDacai.SetScreen(2);
    }
}
//////////////////////
void SetInHas_Flag(bool flag)
{
    invat_fsm.has_rack_flag = flag;
}
void SetOutHas_Flag(bool flag)
{
    outvat_fsm.has_rack_flag = flag;
}
//////////////////////
bool GetInVat_Rack(void)
{
    return invat_fsm.vat_rack_flag;
}
bool GetOutVat_Rack(void)
{
    return outvat_fsm.vat_rack_flag;
}

static void light(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin, GPIO_PinState PinState)
{
    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, PinState);
}

void InVat_Fsm(InOutVat_Structure *fsm, uint32_t tick)
{
    switch (fsm->state)
    {
    // 空闲
    case (IOV_STATE_IDLE):
    {
    }
    break;

    // 启动
    case (IOV_STATE_START):
    {
        // 获取速度和位置
        if (fsm == &invat_fsm)
        {
            if (!MOT[MOTOJG].Rst_Read() && IsInVatOccupied())
            {
                fsm->state = IOV_STATE_IDLE;
                break;
            }
            fsm->Out_End = MyData.JGEND;
            fsm->rst_speed = MyData.JGRST;
            fsm->speed = MyData.JGSPD;
        }
        else if (fsm == &outvat_fsm)
        {
            fsm->Out_End = MyData.CGEND;
            fsm->rst_speed = MyData.CGRST;
            fsm->speed = MyData.CGSPD;
        }
        // 点亮进缸灯
        light(fsm->GPIOx, fsm->GPIO_Pin, GPIO_PIN_RESET);
        // 在里面
        if (!MOT[fsm->motor_index].Rst_Read())
        {
            // 缸-出
            MOT[fsm->motor_index].Ctrl_Set(fsm->Out_End, fsm->speed, 3);
            fsm->state = IOV_STATE_RUN;
            // 从里面出来，不检测架子
            fsm->vat_rack_flag = false;
        }
        else // 在外面
        {
            // 缸-入，确保进缸到位
            MOT[fsm->motor_index].Ctrl_Set(-0x7FFFFFFF, fsm->rst_speed, 3);
            fsm->state = IOV_STATE_RUN;
            // 从外面进去，启动进缸架子检测
            fsm->vat_rack_flag = true;
        }
    }
    break;

    // 执行中
    case (IOV_STATE_RUN):
    {
        if (!MOT[fsm->motor_index].Get_States())
        {
            fsm->state = IOV_STATE_STOP;
        }
    }
    break;

    // 停止
    case (IOV_STATE_STOP):
    {
        light(fsm->GPIOx, fsm->GPIO_Pin, GPIO_PIN_SET);
        // 进缸，检测架子状态
        if (fsm == &invat_fsm)
        {
            // 有架子
            if (fsm->has_rack_flag == true)
            {
                // 清空架子标志
                fsm->has_rack_flag = false;
                // 单独封片的任务
                if (FengTaskFlag == 1)
                {
                    // 使用单独封片的任务
                    MyRanseMsg.Creat_Ranse(21);
                }
                else if (FengTaskFlag == 2) // 普通染色
                {
                    MyRanseMsg.Step = 1;
                    MyRanseMsg.Creat_Ranse();
                }
                else
                {
                    TestRanse();
                }
                FengTaskFlag = 0;
            }
            // 不管有没有架子，都清空FengTaskFlag
            else
            {
                FengTaskFlag = 0;
            }
        }
        else if (fsm == &outvat_fsm)
        {
            if (!CHUGANG_IN)
            {
                RefreshOutVatOccupancy();
            }
            if (!JIAZI1_IN || !JIAZI2_IN)
            {
                MyDacai.SetScreen(21);
                if (!CHUGANG_IN)
                {
                    SetOutVat_State(IOV_STATE_START);
                    break;
                }
            }
            else if (!CHUGANG_IN)
            {
                MyDacai.SetScreen(2);
            }
        }

        // 关闭进缸架子检测
        fsm->vat_rack_flag = false;
        // 空闲等待
        fsm->state = IOV_STATE_IDLE;
    }
    break;
    }
}
