/* 运行界面 */
#include "RunningScreen.h"

void RunningScreen::ButtonEvent_Handler(PCTRL_MSG msg, u8 control_id)
{
    if (control_id == 1) // 程序界面
    {
        Pag_Num = 1;
    }
    else if (control_id == 2) // 监控界面
    {
        Pag_Num = 2;
    }
    else if (control_id == 5) // 运行界面
    {
        Pag_Num = 3;
    }
    else if (control_id == 3) // 设置界面
    {
        Pag_Num = 4;
    }
    else if (control_id == 4) // 历史界面
    {
        MyDacai.DataList_clear(5, 5);
        MyFengWok.Read_History(13); // 读取第一页的历史记录 默认先读取13条信息
        MyDacai.SetControlVisiable(5, 6, 0);
        Pag_Num = 5;
    }
    else if (control_id >= 20 && control_id <= 33) // 撤销按键
    {
        Chexiao1 = control_id - 20;
        if (MyProgRun[Chexiao1].progNum > 0)
        {
            MyDacai.TempData[0] = 0xC7;
            MyDacai.TempData[1] = 0xEB;
            MyDacai.TempData[2] = 0xCF;
            MyDacai.TempData[3] = 0xC8;
            MyDacai.TempData[4] = 0xC8;
            MyDacai.TempData[5] = 0xA1;
            MyDacai.TempData[6] = 0xD7;
            MyDacai.TempData[7] = 0xDF;
            MyDacai.TempData[8] = (MyProgRun[Chexiao1].nowGang + 1) / 10 + 0x30;
            MyDacai.TempData[9] = (MyProgRun[Chexiao1].nowGang + 1) % 10 + 0x30;
            MyDacai.TempData[10] = 0xB8;
            MyDacai.TempData[11] = 0xD7;
            MyDacai.TempData[12] = 0xC4;
            MyDacai.TempData[13] = 0xDA;
            MyDacai.TempData[14] = 0xB5;
            MyDacai.TempData[15] = 0xC4;
            MyDacai.TempData[16] = 0xBC;
            MyDacai.TempData[17] = 0xDC;
            MyDacai.TempData[18] = 0xD7;
            MyDacai.TempData[19] = 0xD3;
            MyDacai.TempData[20] = '!';
            MyDacai.TempData[21] = 0x00;
            // 切换到撤销染色提示框
            MyDacai.SetTextValue(28, 4, MyDacai.TempData); // 显示提示信息
            MyDacai.SetScreen(28);                         // 切换到程序撤销界面
        }
    }
}
