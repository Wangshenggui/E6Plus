/* 程序步骤详情弹窗 */
#include "StepDetailScreen.h"

void StepDetailScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 6) // 上一页
    {
        if ((MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0) && (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL))
        { // 有步骤才显示
            if (MyDacai.StepPage > 0)
            {
                MyDacai.StepPage--;
                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, MyDacai.StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
            }
            else
            {
                MyDacai.StepPage = 0;
            }
        }
    }
    else if (control_id == 7) // 下一页
    {
        if ((MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > 0) && (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount < StepALL))
        { // 有步骤才显示
            if (MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount > (MyDacai.StepPage * 16))
            {
                MyDacai.StepPage++;
                if (MyDacai.StepPage > 2)
                {
                    MyDacai.StepPage = 2;
                }
                MyRanseMsg.SHowStepList(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1, MyDacai.StepPage, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount);
            }
        }
    }
    else if (control_id == 9) // 保存
    {
        if (!Modify_flag) // 没有程序运行
        {
            if (MyRanseMsg.Prog_Index < ProgALL)
            {
                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll = 0;
                for (MyDacai.Tempi = 0; MyDacai.Tempi < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount; MyDacai.Tempi++)
                {
                    MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll += MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.Tempi].Time;
                }
                // 写到按键控件对应的程序ID中   //只保存
                MyRanseMsg.ProgUniWrite(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
                // 刷新程序列表
                MyRanseMsg.DacaiprogRead();
                MyDacai.SetScreen(1); // 显示
            }
        }
    }
    else if (control_id == 42) // 修改
    {
        uint8_t Min[6] = {0, 0, 0, 0, 0, 0}; // 定义一个分钟数组
        if (MyRanseMsg.Prog_Index < ProgALL)
        {
            MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll = 0;
            for (MyDacai.Tempi = 0; MyDacai.Tempi < MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepCount; MyDacai.Tempi++)
            {
                MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll += MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.StepList[MyDacai.Tempi].Time;
            }
            // 写到按键控件对应的程序ID中   //只保存
            MyRanseMsg.ProgUniWrite(MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1);
            MyDacai.Sec2Min(Min, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1].ProgData.TimeAll); // 秒转换分钟
            MyDacai.SetTextValue(1, 60 + MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1], Min);                            // 步骤总时间
            MyDacai.SetScreen(1);                                                                                           // 显示
        }
    }
    else if (control_id >= 26) // 选中的行号（控件26~41，每页16行）
    {
        uint8_t row  = control_id - 26;      // 页内行号 0~15
        if (row >= 16) row = 0;              // 防误点
        MyDacai.SelectStep = row;            // ★ 关键：记录行号
        // MyDacai.StepPage 保持不变，只在翻页时改

        uint8_t prog = MyRanseMsg.ProgButton[MyRanseMsg.Prog_Index - 1] - 1;
        uint8_t idx  = MyDacai.StepPage * 16 + row;   // 全局步骤下标

        MyDacai.SetScreen(15); // 显示步骤设置界面

        if (MyRanseMsg.MyProg[prog].ProgData.StepCount < StepALL)
        {
            if (idx < MyRanseMsg.MyProg[prog].ProgData.StepCount)   // 已有步骤
            {
                MyDacai.TempStr = MyRanseMsg.MyProg[prog].ProgData.StepList[idx];
            }
            else                                                    // 新增空步骤
            {
                MyDacai.TempStr.StepID = MyRanseMsg.MyProg[prog].ProgData.StepCount + 1;
                strcpy((char *)MyDacai.TempStr.Name, (char *)"请设置");
                MyDacai.TempStr.Mode  = 0;
                MyDacai.TempStr.Time  = 0;
                MyDacai.TempStr.Jiao  = 0;
                MyDacai.TempStr.SHuai = 0;
                MyDacai.TempStr.LiYe  = 3;
            }
        }
        else // 已达48步上限
        {
            MyDacai.TempStr.StepID = 1;
            strcpy((char *)MyDacai.TempStr.Name, (char *)"请设置");
            MyDacai.TempStr.Mode  = 0;
            MyDacai.TempStr.Time  = 0;
            MyDacai.TempStr.Jiao  = 0;
            MyDacai.TempStr.SHuai = 0;
            MyDacai.TempStr.LiYe  = 3;
        }

        MyDacai.SetTextValue(15, 14, MyDacai.TempStr.StepID);
        MyDacai.SetTextValue(15, 15, MyDacai.TempStr.Name);
        if (MyDacai.TempStr.Mode == 0)
            MyDacai.SetTextValue(15, 16, (uint8_t *)"普通");
        else if (MyDacai.TempStr.Mode == 1)
            MyDacai.SetTextValue(15, 16, (uint8_t *)"优先");
        else if (MyDacai.TempStr.Mode == 2)
            MyDacai.SetTextValue(15, 16, (uint8_t *)"精确");
        MyDacai.SetTextValue(15, 17, MyDacai.TempStr.Time);
        MyDacai.SetTextValue(15, 18, MyDacai.TempStr.Jiao);
        MyDacai.SetTextValue(15, 19, MyDacai.TempStr.SHuai);
        if (MyDacai.TempStr.LiYe == 0)
            MyDacai.SetTextValue(15, 20, (uint8_t *)"不沥液");
        else
            MyDacai.SetTextValue(15, 20, MyDacai.TempStr.LiYe);
        My_BEEP.Blink(5, 8, 1);
    }
}
