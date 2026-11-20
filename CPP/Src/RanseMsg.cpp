#include "RanseMsg.h"
/**************************************************
**程序信息存放在FLASH里面 简便起见一页一套程序
**默认0-19共20页 
**************************************************/
void RanseMsg::ProgUniRead(uint8_t Prog)
{
    if (Prog > 19)
    {
        return;//防止溢出
    }
    My_Flash.W25QXX_Read(MyRanseMsg.MyProg[Prog].U8Data, Prog * 4096, 1500);
}

/**************************************************
**写程序，最多20个程序
**此处做一下处理，重新筛选一下程序
**************************************************/
void RanseMsg::ProgUniWrite(uint8_t Prog)
{
    if (Prog > 19)
    {
        return;   // 防止溢出
    }

    uint16_t stepCnt = MyRanseMsg.MyProg[Prog].ProgData.StepCount;
    uint16_t List_Stop_Num = stepCnt;   // 默认：不截断

    for (uint16_t i = 0; i < stepCnt; i++)
    {
        if (!strcmp((char*)MyRanseMsg.MyProg[Prog].ProgData.StepList[i].Name, (char*)"转运车")
            || !strcmp((char*)MyRanseMsg.MyProg[Prog].ProgData.StepList[i].Name, (char*)"出缸"))
        {
            List_Stop_Num = i;          // 记录“最后一个”匹配位置，不 break
        }
    }

    if (List_Stop_Num < stepCnt)        // 命中了才截断
    {
        MyRanseMsg.MyProg[Prog].ProgData.StepCount = List_Stop_Num + 1;  // 保留到命中步（含）
    }
    // 没命中：StepCount 保持原值，不截断

    MyRanseMsg.MyProg[Prog].ProgData.TimeAll = 0;
    for (uint16_t i = 0; i < MyRanseMsg.MyProg[Prog].ProgData.StepCount; i++)
    {
        MyRanseMsg.MyProg[Prog].ProgData.TimeAll += MyRanseMsg.MyProg[Prog].ProgData.StepList[i].Time;
    }

    My_Flash.W25QXX_Write(MyRanseMsg.MyProg[Prog].U8Data, Prog * 4096, 1500);
}

/**************************************************
**第一次开机，将默认的试剂存到Flash里
**恢复出厂设置
**************************************************/
void RanseMsg::Reagent_list()
{
    char Reag[40][20] ={
        "进缸","出缸","烤缸","转运车","备用","水洗",            //0  1  2  3  4  5 
		 "苏木素","苏木素1","助染液","伊红",                     //6  7  8  9
		 "伊红1", "分化液","分化液1", "返蓝液",                  //10 11 12 13 
		 "返蓝液1","氨水","碳酸锂","橘黄","EA50",                //14 15 16 17 18
		 "100%乙醇1","100%乙醇2","100%乙醇3","100%乙醇4",        //19 20 21 22
		 "固定液1","固定液2","95%乙醇1","95%乙醇2","95%乙醇3",   //23 24 25 26 27
		 "95%乙醇4","85%乙醇1","85%乙醇2","75%乙醇","透明液1",   //28 29 30 31 32
		 "透明液2","透明液3","二甲苯1","二甲苯2","二甲苯3",      //33 34 35 36 37
	   "二甲苯4","二甲苯5"}
    ;                                   //38 39
                                        //将试剂存到22扇区
    for (uint8_t i = 0; i < 40; i++)
    {
        strcpy((char*)MyRanseMsg.MyReagName.ReagName[i].Name, (char*)Reag[i]);
    }
    My_I2C.WriteTwoByte(Add_ReagNameNum, 40);          //写试剂名数量
    My_Flash.W25QXX_Write(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 2000);     //22页
                                                                              //缸位试剂名布局
    /********************************************************************************************************************
	                                    01                                                                       转运车       
	                          10   06   02                                       98%乙醇1    95%乙醇1  85%乙醇1    烤缸
	                17   14   11   07   03                          二甲苯5       水洗        水洗      水洗       100%乙醇2
	                18   15   12   08   04                          二甲苯4       水洗        水洗      水洗       100%乙醇1    
	                19   16   13   09   05                          100%乙醇4    95%乙醇2    苏木素     二甲苯2    进缸                                                                         进缸
	 **********************************************************************************************************************/
    strcpy((char*)MyRanseMsg.MyGang.GangData[0].Name, Reag[3]);     //缸1    转运车
    strcpy((char*)MyRanseMsg.MyGang.GangData[1].Name, Reag[2]);     //缸2    烤缸
    strcpy((char*)MyRanseMsg.MyGang.GangData[2].Name, Reag[20]);      //缸3   100%乙醇2
    strcpy((char*)MyRanseMsg.MyGang.GangData[3].Name, Reag[36]);      //缸4    二甲苯2
    strcpy((char*)MyRanseMsg.MyGang.GangData[4].Name, Reag[0]);      //缸5    进缸
    strcpy((char*)MyRanseMsg.MyGang.GangData[5].Name, Reag[29]);      //缸6    85%乙醇1   
    strcpy((char*)MyRanseMsg.MyGang.GangData[6].Name, Reag[5]);      //缸7    水洗
    strcpy((char*)MyRanseMsg.MyGang.GangData[7].Name, Reag[5]);     //缸8    水洗
    strcpy((char*)MyRanseMsg.MyGang.GangData[8].Name, Reag[6]);     //缸9    苏木素
    strcpy((char*)MyRanseMsg.MyGang.GangData[9].Name, Reag[25]);      //缸10  95%乙醇1
    strcpy((char*)MyRanseMsg.MyGang.GangData[10].Name, Reag[26]);    //缸11  95%乙醇2
    strcpy((char*)MyRanseMsg.MyGang.GangData[11].Name, Reag[27]);    //缸12   95%乙醇3
    strcpy((char*)MyRanseMsg.MyGang.GangData[12].Name, Reag[9]);    //缸13   伊红
    strcpy((char*)MyRanseMsg.MyGang.GangData[13].Name, Reag[35]);     //缸14   二甲苯1
    strcpy((char*)MyRanseMsg.MyGang.GangData[14].Name, Reag[11]);    //缸15  分化
    strcpy((char*)MyRanseMsg.MyGang.GangData[15].Name, Reag[19]);     //缸16   100%乙醇1
    strcpy((char*)MyRanseMsg.MyGang.GangData[16].Name, Reag[13]);     //缸17   反蓝
    strcpy((char*)MyRanseMsg.MyGang.GangData[17].Name, Reag[1]);     //缸18   出缸
    strcpy((char*)MyRanseMsg.MyGang.GangData[18].Name, Reag[1]);     //缸19   出缸

}
/**************************************************
**第一次开机，在21页自动创建缸位布局，储存19个缸的缸位信息
**恢复出厂设置
**************************************************/
void RanseMsg::Gang_first_boot()
{
    MyRanseMsg.Reagent_list();
    for (uint8_t i = 0; i < 19; i++)      //标准19个缸位
    {
        MyRanseMsg.MyGang.GangData[i].NowUseP = 0;    //当前使用片数为0
        MyRanseMsg.MyGang.GangData[i].AllUseP = 1000;   //最大使用片数1000
        MyRanseMsg.MyGang.GangData[i].Date[0] = 26;    //年
        MyRanseMsg.MyGang.GangData[i].Date[1] = 3;     //月
        MyRanseMsg.MyGang.GangData[i].Date[2] = 16;    //日
    }
    //储存Flash扇区 将缸位试剂信息存到了21扇区
    My_Flash.W25QXX_Write(MyRanseMsg.MyGang.U8Data, 21 * 4096, 550);
}
/**************************************************
**开机读取21页flash,更新缸位信息
**
**************************************************/
void RanseMsg::ReadGang_data()
{
    int32_t SurPlus_P;      //剩余的片数
    My_Flash.W25QXX_Read(MyRanseMsg.MyGang.U8Data, 21 * 4096, 550); //读取Flash	
    //剩余片数控件39~56对应2~19号缸(38 + i)，1号缸(i=0)没有剩余片数控件，38是19号缸名称控件
    for (uint8_t i = 0; i < 19; i++)
    {
        MyDacai.SetTextValue(2, 20 + i, (uint8_t*)MyRanseMsg.MyGang.GangData[i].Name);  //写监控界面的缸位信息
        MyDacai.SetTextValue(17, 1 + i, (uint8_t*)MyRanseMsg.MyGang.GangData[i].Name);  //写试剂选择界面的缸试剂名
        MyDacai.SetTextValue(25, 1 + i, (uint8_t*)MyRanseMsg.MyGang.GangData[i].Name);  //写试剂任意缸界面的缸试剂名
        if (MyFlag.REAWARN == 1)  //试剂提醒打开  总片数-使用片数
        {
            SurPlus_P = MyRanseMsg.MyGang.GangData[i].AllUseP - MyRanseMsg.MyGang.GangData[i].NowUseP;
            //判断是否是 出缸，进缸，叉子，流水，水洗  这些一律不计算次数
            if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"出缸"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"进缸"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"流水"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"叉子"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗1"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗2"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗3"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗4"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗5"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"小车"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"转运车"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"备用"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"烤缸"))
            {
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            }
            else
            {
                //判断试剂是否大于提醒试剂
                if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第0帧
                {
                    MyDacai.AnimationPlayFrame(2, 1 + i, 0);
                }
                else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧
                {
                    MyDacai.AnimationPlayFrame(2, 1 + i, 2);
                }
                else if (SurPlus_P <= 0)                           //已经过期
                {
                    MyDacai.AnimationPlayFrame(2, 1 + i, 4);
                }
                if (i >= 1) MyDacai.SetTextValue(2, 38 + i, SurPlus_P);
            }
        }
        else
        {
            if (i >= 1) MyDacai.SetTextValue(2, 38 + i, (uint8_t*)" ");
            MyDacai.AnimationPlayFrame(2, 1 + i, 0);
        }
    }
}

/**************************************************
**根据试剂名称查找对应的缸位号
**参数: reagentName - 试剂名称
**返回: 缸位号(1-19)，如果未找到返回0
**************************************************/
uint8_t RanseMsg::FindGangByName(const char* reagentName)
{
    for (uint8_t i = 0; i < 19; i++)  // 遍历所有19个缸位
    {
        if (strcmp((char*)MyGang.GangData[i].Name, reagentName) == 0)
        {
            return i + 1;  // 返回缸位号(1-19)
        }
    }
    return 0;  // 未找到，返回0
}

/**************************************************
**设置程序步骤（简化代码）
**参数: 
**  progIdx - 程序索引
**  stepIdx - 步骤索引
**  reagentName - 试剂名称
**  mode - 模式 (0=普通 1=优先 2=精确)
**  time - 时间(秒)
**  jiao - 搅拌次数
**  shuai - 甩片次数
**  liye - 沥液速度
**************************************************/
void RanseMsg::SetProgramStep(uint8_t progIdx, uint8_t stepIdx, const char* reagentName, 
                              uint8_t mode, uint16_t time, uint8_t jiao, uint8_t shuai, uint8_t liye)
{
    STEP_Str* step = &MyRanseMsg.MyProg[progIdx].ProgData.StepList[stepIdx];
    
    step->StepID = stepIdx + 1;
    step->Gang = FindGangByName(reagentName);
    
    if (step->Gang > 0) {
        strcpy((char*)step->Name, (char*)MyRanseMsg.MyGang.GangData[step->Gang - 1].Name);
    } else {
        strcpy((char*)step->Name, reagentName);  // 如果未找到，使用原名称
    }
    
    step->Mode = mode;
    step->Time = time;
    step->Jiao = jiao;
    step->SHuai = shuai;
    step->LiYe = liye;
}

/**************************************************
**第一次开机，在0页自动创建2个程序 1个标准HE 一个是冰冻
**恢复出厂设置
**************************************************/
void RanseMsg::First_boot()
{
	char ProgName1[20]="冰冻";
	/***********************************************************
	程序冰冻 - 使用数据驱动方式配置
	************************************************************/
	MyRanseMsg.MyProg[0].ProgData.IDVlaue = 1;     //程序编号
	strcpy((char*)MyRanseMsg.MyProg[0].ProgData.Name, ProgName1);  //程序名称
	MyRanseMsg.MyProg[0].ProgData.StepCount = 16;      //步骤数目
	MyRanseMsg.MyProg[0].ProgData.TimeAll = 401;      //染色总时间
	
	// 步骤配置表：试剂名称, 模式(0=普通 1=优先 2=精确), 时间, 搅拌, 甩片, 沥液速度
	struct
    {
		const char* reagent;
		uint8_t mode;
		uint16_t time;
		uint8_t jiao;
		uint8_t shuai;
		uint8_t liye;
	} stepConfig[] = {
		{"95%乙醇1",   1,   3, 1, 0, 3},  // 步骤1
		{"水洗",       1,  20, 1, 0, 3},  // 步骤2
		{"苏木素",     2,  60, 1, 0, 3},  // 步骤3
		{"水洗",       1,  30, 1, 0, 3},  // 步骤4
		{"分化液",     2,   2, 0, 0, 3},  // 步骤5
		{"水洗",       1,  30, 1, 0, 3},  // 步骤6
		{"返蓝液",     2,   5, 0, 0, 3},  // 步骤7
		{"水洗",       1,  30, 1, 0, 3},  // 步骤8
		{"95%乙醇2",   2,  10, 1, 0, 3},  // 步骤9
		{"伊红",       2,  20, 1, 0, 3},  // 步骤10
		{"95%乙醇3",   2,  10, 1, 0, 3},  // 步骤11
		{"100%乙醇1",  1,  30, 1, 0, 3},  // 步骤12
		{"100%乙醇2",  1,  30, 1, 0, 3},  // 步骤13
		{"二甲苯1",    1,  60, 1, 0, 3},  // 步骤14
		{"二甲苯2",    1,  60, 1, 0, 3},  // 步骤15
		{"转运车",     0,   1, 0, 0, 3},  // 步骤16
	};
	
	// 循环设置所有步骤
	for (uint8_t i = 0; i < 16; i++)
	{
		SetProgramStep(
            0, i, stepConfig[i].reagent, stepConfig[i].mode, stepConfig[i].time, 
            stepConfig[i].jiao, stepConfig[i].shuai, stepConfig[i].liye);
	}
	
    //储存程序1到flash第一扇区
	My_Flash.W25QXX_Write(MyRanseMsg.MyProg[0].U8Data,0*4096,1500);
}
/**************************************************
**第一次启动，将所有的数据保存一边
**
**************************************************/
void RanseMsg::First_Data_Boot()  //第一次开机将所有的数据保存一边
{
    My_I2C.WriteOneByte(Add_REAWARN, 0);    //试剂提醒 0
    My_I2C.WriteOneByte(Add_Auto_Ranse, 0); //自动染色 0 不开启
    My_I2C.WriteOneByte(Add_REANUM, 60);    //多少片提醒 60片
    My_I2C.WriteOneByte(Add_SYSPRES, 120);  //默认气压值120
    My_I2C.WriteOneByte(Add_MODE, 0);       //喷胶模式
    My_I2C.WriteOneByte(Add_MAPFGSTAT, 30); //喷胶模式1 起始长度
    My_I2C.WriteOneByte(Add_MAFPGLTH, 120); //喷胶模式1 喷胶长度
    My_I2C.WriteOneByte(Add_MAPFGPRES, 0);  //喷胶模式1 喷胶压力
    My_I2C.WriteOneByte(Add_PRETIME, 20);   //提前开阀时间 20S
    My_I2C.WriteOneByte(Add_CHECKWATER, 0); //关闭流水检测
    My_I2C.WriteOneByte(Add_WARNCLASS, 0x03);//开启报警和染色提醒
    My_I2C.WriteOneByte(Add_VOLUME, 0xE7);   //设置最大音量
    My_I2C.WriteOneByte(Add_WARNINTER, 60);  //报警间隔60S
    My_I2C.WriteOneByte(Add_WARNTIME, 2);    //报警次数2次
    My_I2C.WriteTwoByte(Add_XTOLD, 8202);    //系统气压初始值（标准大气压）
    My_I2C.WriteOneByte(Add_PLAPRES, 18);    //气压校准系数 18
                                             //吸片电机
    My_I2C.WriteTwoByte(Add_XPRST, 20);      //吸片电机复位速度
    My_I2C.WriteTwoByte(Add_XPSPD, 20);      //吸片电机工作速度
    My_I2C.WriteTwoByte(Add_XPWRK, 1025);    //吸片电机工作位置
    My_I2C.WriteTwoByte(Add_XPXPD, 4080);    //吸片位置
    My_I2C.WriteTwoByte(Add_XPFPD, 2800);    //废片位置
    My_I2C.WriteTwoByte(Add_XPDLY, 5);       //吸片延时
                                             //压片电机
    My_I2C.WriteTwoByte(Add_YPRST, 10);     //压片电机复位速度
    My_I2C.WriteTwoByte(Add_YPSPD, 15);     //压片电机工作速度
    My_I2C.WriteTwoByte(Add_YPYPSPD, 220);  //压片电机压片速度
    My_I2C.WriteTwoByte(Add_YPWRK, 1060);   //压片电机压片位置
    My_I2C.WriteTwoByte(Add_YPALL, 5060);   //压片最大位置
    My_I2C.WriteTwoByte(Add_YPEND, 1800);   //压片距离
    My_I2C.WriteTwoByte(Add_YPDLY, 5);      //压片延时
                                            //推片电机
    My_I2C.WriteTwoByte(Add_TPRST, 20);     //推片电机复位速度
    My_I2C.WriteTwoByte(Add_TPSPD, 45);     //推片电机检测速度
    My_I2C.WriteTwoByte(Add_TPSP2, 20);     //推片电机工作速度
    My_I2C.WriteTwoByte(Add_TPSP3, 60);     //推片电机喷胶速度
    My_I2C.WriteTwoByte(Add_TPCHK, 1200);   //推片检测位置
    My_I2C.WriteTwoByte(Add_TPPRE, 3000);   //推片喷胶位置
    My_I2C.WriteTwoByte(Add_TPEND, 5750);   //推片终点位置
    My_I2C.WriteTwoByte(Add_TPDLY, 100);    //推片喷胶延时
    My_I2C.WriteTwoByte(Add_TPDLY1, 320);    //推片喷胶特殊延时
    My_I2C.WriteTwoByte(Add_TPTimeUP, 1200); //推片喷胶特殊延时 时间上限
    My_I2C.WriteTwoByte(Add_TPAfterDLY, 100);//推片喷胶后延时
    My_I2C.WriteTwoByte(Add_OPEN_TPDLY, 5);//推片喷胶延时
                                           //升降电机
    My_I2C.WriteTwoByte(Add_SJRST, 30);     //升降电机复位速度
    My_I2C.WriteTwoByte(Add_SJSPD, 30);     //升降电机工作速度
    My_I2C.WriteTwoByte(Add_SJWRK, 9953);   //升降电机工作位置
    My_I2C.WriteTwoByte(Add_SJONE, 457);    //升降电机单片长度
    My_I2C.WriteTwoByte(Add_SJGAN, 29);     //升降电机单片补偿
    My_I2C.WriteTwoByte(Add_SJEND, 26500);  //升降电机送架位置
                                            //玻片架储存电机
    My_I2C.WriteTwoByte(Add_CCQHRS, 20);     //储存前后复位速度
    My_I2C.WriteTwoByte(Add_CCQHWS, 20);     //储存前后工作速度
    My_I2C.WriteTwoByte(Add_CCQHRD, 10000);  //储存前后复位距离
    My_I2C.WriteTwoByte(Add_CCQHD1, 100);    //储存前后储存位置1
    My_I2C.WriteTwoByte(Add_CCQHD2, 3160);   //储存前后储存位置2
    My_I2C.WriteTwoByte(Add_CCQHD3, 6350);   //储存前后储存位置3	
    My_I2C.WriteTwoByte(Add_CCQHD4, 9450);   //储存前后储存位置4	
                                             //叉子电机
    My_I2C.WriteTwoByte(Add_CZRST, 60);        //叉子电机复位速度
    My_I2C.WriteTwoByte(Add_CZSPD, 60);        //叉子电机速度
    My_I2C.WriteTwoByte(Add_H_CZHA_DIS, 3550);//叉子在小车位置稍微抬起来的位置
    My_I2C.WriteTwoByte(Add_CZEND, 4015);     //叉子水平位置
                                              //小车电机
    My_I2C.WriteOneByte(Add_CARRST, 20);      //小车电机复位速度
    My_I2C.WriteTwoByte(Add_CARSPD, 20);      //小车电机速度
    My_I2C.WriteTwoByte(Add_CAREND, 6000);    //小车终点位置
                                              //ROOT2染色 X Y Z配置
    My_I2C.WriteTwoByte(Add_XREST, 26000);      //X电机复位值
    My_I2C.WriteTwoByte(Add_X_EMPTY_SPD, 6000);  //X电机空架速度
    My_I2C.WriteTwoByte(Add_X_OCC_SPD, 6000);    //电机带架速度
    My_I2C.WriteTwoByte(Add_X_ZHA_SPD, 120);    //X电机抓取速度
    My_I2C.WriteTwoByte(Add_X_ZHA_DIS, 800);    //X电机抓取距离
    My_I2C.WriteTwoByte(Add_X_ZQ_GAIN, 50);     //X电机抓取补偿
    My_I2C.WriteTwoByte(Add_YREST, 9600);       //Y电机复位值
    My_I2C.WriteTwoByte(Add_Y_EMPTY_SPD, 6000);  //Y电机空架速度	
    My_I2C.WriteTwoByte(Add_Y_OCC_SPD, 200);    //Y电机带架速度
    My_I2C.WriteTwoByte(Add_ZREST, 6000);       //Z电机复位值	
    My_I2C.WriteTwoByte(Add_Z_RUN_SPD, 6000);    //Z电机空架速度	
    My_I2C.WriteTwoByte(Add_Z_SLW_SPD, 6000);    //Z电机带架速度
    My_I2C.WriteTwoByte(Add_Z_LYWAIT, 2000);    //z电机沥液位置	
    My_I2C.WriteTwoByte(Add_Z_SPPO, 2000);      //Z电机甩片位置
    My_I2C.WriteTwoByte(Add_Z_JBPO, 4000);      //z电机搅拌位置
    My_I2C.WriteTwoByte(Add_Z_JB_SPD, 150);     //z电机搅拌速度
                                                //储存19个缸位XYZ
                                                //1号缸位置
    My_I2C.WriteTwoByte(0x60, 1000);
    My_I2C.WriteTwoByte(0x62, 250);
    My_I2C.WriteTwoByte(0x64, 5500);
    //2号缸位置
    My_I2C.WriteTwoByte(1 * 6 + 0x60, 1000);
    My_I2C.WriteTwoByte(1 * 6 + 0x62, 2130);
    My_I2C.WriteTwoByte(1 * 6 + 0x64, 5500);
    //3号缸位置
    My_I2C.WriteTwoByte(2 * 6 + 0x60, 1000);
    My_I2C.WriteTwoByte(2 * 6 + 0x62, 3900);
    My_I2C.WriteTwoByte(2 * 6 + 0x64, 5500);
    //6号缸位置
    My_I2C.WriteTwoByte(5 * 6 + 0x60, 1000);
    My_I2C.WriteTwoByte(5 * 6 + 0x62, 7600);
    My_I2C.WriteTwoByte(5 * 6 + 0x64, 5500);
    QuickPosition();
    My_I2C.WriteOneByte(Add_KaogangT, 0);   //写烤缸温度
    My_I2C.WriteOneByte(Add_Kaogang_Heat, 100);   //写烤缸风速
    My_I2C.WriteOneByte(Add_Reag1_Heat, 0);//写试剂1加热关
    My_I2C.WriteOneByte(Add_Reag2_Heat, 0);//写试剂2加热关
}

/**************************************************
**开机读取Flash 0-19共20页然后刷新大彩屏程序界面
**
**************************************************/
void RanseMsg::DacaiprogRead()
{
    MyRanseMsg.ProgNum = 20;                                           //定义20个程序数
    uint8_t Min[6] = { 0, 0, 0, 0, 0, 0 };                                    //定义一个分钟数组
    uint8_t j = 0;     //临时变量
    PGNum = 0;
    for (int8_t i = 0; i < 20; i++)//先清空
    {
        MyRanseMsg.ProgButton[i] = 0;
        MyDacai.SetTextValue(25, 49 + i, (uint8_t*)"");  //任意缸界面程序名称
    }
    for (int8_t i = 0; i < 20; i++)
    {
        ProgUniRead(i);
        if ((MyRanseMsg.MyProg[i].ProgData.IDVlaue < 21) && (MyRanseMsg.MyProg[i].ProgData.IDVlaue > 0))     //读取当前程序的ID
        {
            MyRanseMsg.ProgButton[j] = i + 1;
            MyDacai.SetTextValue(1, 21 + j, MyRanseMsg.MyProg[i].ProgData.Name);  //程序名称
            MyDacai.SetControlVisiable(25, i + 49, 1);  //任意缸界面程序名
            MyDacai.SetTextValue(25, 49 + j, MyRanseMsg.MyProg[i].ProgData.Name);  //任意缸界面程序名称
            MyDacai.SetControlEnable(25, i + 69, 1);    //任意缸界面按键使能
            MyDacai.SetTextValue(1, 41 + j, MyRanseMsg.MyProg[i].ProgData.StepCount); //步骤数目
            MyDacai.Sec2Min(Min, MyRanseMsg.MyProg[i].ProgData.TimeAll);   //秒转换分钟
            MyDacai.SetTextValue(1, 61 + j, Min);  //步骤总时间
            PGNum++;                                      //有多少个程序
            j++;
        }
        else    //如果没有程序则隐藏程序按键框里的所有控件
        {
            MyRanseMsg.ProgNum--;
        }
        for (uint8_t i = 0; i < 6; i++)
        {
            Min[i] = 0;
        }
    }
    for (int8_t i = MyRanseMsg.ProgNum; i < 20; i++)      //先隐藏没有程序的控件
    {
        MyDacai.SetControlVisiable(1, i + 1, 0);   //按键
        MyDacai.SetControlVisiable(1, i + 21, 0);  //程序名
        MyDacai.SetControlVisiable(25, i + 49, 0);  //任意缸界面程序名
        MyDacai.SetControlEnable(25, i + 69, 0);    //任意缸界面按键失能
        MyDacai.SetControlVisiable(1, i + 41, 0);  //步数
        MyDacai.SetControlVisiable(1, i + 61, 0);  //时间
    }
    ProgPag = 0;                      //第1页
                                      //默认显示前五个程序	
    if ((PGNum / 5) > 0)   //多余5个程序
    {
        for (uint8_t i = 0; i < 5; i++)
        {
            MyDacai.SetTextValue(18, 24 + i, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[i] - 1].ProgData.Name);  //监控状态详情程序名称
            MyDacai.SetControlEnable(18, i + 29, 1);    //监控状态详情程序选择按键使能
        }
    }
    else  //小于五套程序
    {
        for (uint8_t i = 0; i < 5; i++)
        {
            MyDacai.SetTextValue(18, 24 + i, (uint8_t*)" ");  //监控状态详情程序名称
            MyDacai.SetControlEnable(18, i + 29, 0);    //监控状态详情程序选择按键失能
        }
        for (uint8_t i = 0; i < PGNum; i++)
        {
            MyDacai.SetTextValue(18, 24 + i, MyRanseMsg.MyProg[MyRanseMsg.ProgButton[i] - 1].ProgData.Name);  //监控状态详情程序名称
            MyDacai.SetControlEnable(18, i + 29, 1);    //监控状态详情程序选择按键使能
        }
    }
    
    // 初始化第21个程序（MyProg[20]）- 单独封片专用程序
    MyRanseMsg.MyProg[20].ProgData.IDVlaue = 0;  // ID为0，不显示在程序列表中
    strcpy((char*)MyRanseMsg.MyProg[20].ProgData.Name, "封片");
    MyRanseMsg.MyProg[20].ProgData.StepCount = 2;
    MyRanseMsg.MyProg[20].ProgData.TimeAll = 0;
    
    // 步骤1: 转运车（0号缸位）
    MyRanseMsg.MyProg[20].ProgData.StepList[0].StepID = 1;
    MyRanseMsg.MyProg[20].ProgData.StepList[0].Gang = 0;  // 转运车是0号缸位
    strcpy((char*)MyRanseMsg.MyProg[20].ProgData.StepList[0].Name, "转运车");
    MyRanseMsg.MyProg[20].ProgData.StepList[0].Mode = 0;  // 普通优先级
    MyRanseMsg.MyProg[20].ProgData.StepList[0].Time = 0;  // 0秒
    MyRanseMsg.MyProg[20].ProgData.StepList[0].Jiao = 0;  // 不搅拌
    MyRanseMsg.MyProg[20].ProgData.StepList[0].SHuai = 0; // 不甩片
    MyRanseMsg.MyProg[20].ProgData.StepList[0].LiYe = 0;  // 不沥液
    
    // 步骤2: 出缸（19号是出缸位置）
    MyRanseMsg.MyProg[20].ProgData.StepList[1].StepID = 2;
    MyRanseMsg.MyProg[20].ProgData.StepList[1].Gang = 19; // 出缸位置
    strcpy((char*)MyRanseMsg.MyProg[20].ProgData.StepList[1].Name, "出缸");
    MyRanseMsg.MyProg[20].ProgData.StepList[1].Mode = 1;  // 优先优先级
    MyRanseMsg.MyProg[20].ProgData.StepList[1].Time = 0;  // 0秒
    MyRanseMsg.MyProg[20].ProgData.StepList[1].Jiao = 0;  // 不搅拌
    MyRanseMsg.MyProg[20].ProgData.StepList[1].SHuai = 0; // 不甩片
    MyRanseMsg.MyProg[20].ProgData.StepList[1].LiYe = 0;  // 不沥液
}
/**************************************************
**开机读取Flash 41扇区的所有试剂名称数据
**
**************************************************/
void RanseMsg::DacaiReagNameRead()
{
    MyDacai.ReagNumPage = 0;                                           //设置试剂列表第一页                 
    My_Flash.W25QXX_Read(MyRanseMsg.MyReagName.U8Data, 22 * 4096, 2000); //读取Flash	
    SHowReagNameList(MyDacai.ReagNumPage, MyData.ReagNameNum);
}
/**********************************
*字符串叠加 显示步骤信息
**********************************/
void RanseMsg::SHowStepList(uint8_t * Out, STEP_Str * List)
{
    // 假设 Out 缓冲区足够大
    int len = 0;
    const char* name = (const char*)(List->Name);
    int name_width = 25; // 设定名称区域的总宽度
    int name_len = strlen(name);
    // 1. 序号
    len += sprintf((char*)Out + len, "  %02d", List->StepID);
    // 2.试剂名称
    if (name_len >= name_width)
    {
        // 超长直接输出
        len += sprintf((char*)Out + len, "%s", name);
    }
    else
    {
        // 计算居中所需的左侧空格数
        int padding = (name_width - name_len) / 2;
        // 动态输出左侧空格、名称、右侧空格
        len += sprintf((char*)Out + len, "%*s%s%*s",
                        padding, "",
                        name,
                        name_width - padding - name_len, "");
    }
    // 3. 优先级   //优先级 5个字节
    if (List->Mode == 0)        //普通
    {
        len += sprintf((char*)Out + len, "%s", "普通");
    }
    else if (List->Mode == 1)   //优先
    {
        len += sprintf((char*)Out + len, "%s", "优先");
    }
    else//精确
    {
        len += sprintf((char*)Out + len, "%s", "精确");
    }
    // 4. 步骤时间：格式化为 MM:SS，前面补 空格
    len += sprintf((char*)Out + len, "     %02d:%02d", List->Time / 60, List->Time % 60);
    // 5.搅拌次数
    len += sprintf((char*)Out + len, "      %02d", List->Jiao);
    // 6.甩片次数
    len += sprintf((char*)Out + len, "    %02d", List->SHuai);
    // 7.沥液
    len += sprintf((char*)Out + len, "     %02d", List->LiYe);
}
/**********************************
*字符串叠加 
*显示运行信息专用
**********************************/
void RanseMsg::SHowRunList(uint8_t * Out, uint8_t Num, ProgRun_Str * Run)
{
    // 假设 Out 缓冲区足够大
    int len = 0;
    const char* name = (const char*)(MyProg[Run->progNum - 1].ProgData.Name);
    int name_width = 25; // 设定名称区域的总宽度
    int name_len = strlen(name);
    // 1. 架子ID：右对齐，占10个字符宽度，不足补空格
    len += sprintf((char*)Out + len, "    %02d", Num);
    // 2. 程序名称：左对齐，占20个字符宽度，不足补空格
    // 注意：需确保 Name 是合法的以 '\0' 结尾的字符串
    // 2. 程序名称：居中对齐，占25个字符宽度
    if (name_len >= name_width)
    {
        // 超长直接输出
        len += sprintf((char*)Out + len, "%s", name);
    }
    else
    {
        // 计算居中所需的左侧空格数
        int padding = (name_width - name_len) / 2;
        // 动态输出左侧空格、名称、右侧空格
        len += sprintf((char*)Out + len, "%*s%s%*s",
                        padding, "",
                        name,
                        name_width - padding - name_len, "");
    }
    // 3. 站点：右对齐，占10个字符宽度
    len += sprintf((char*)Out + len, "%02d", Run->nowGang + 1);
    // 4. 步骤时间：如果暂停显示"封片中"，否则格式化为 MM:SS
    if (Run->paused)
    {
        len += sprintf((char*)Out + len, "      封片中");
    }
    else
    {
        len += sprintf((char*)Out + len, "       %02d:%02d", Run->nowDelay / 60, Run->nowDelay % 60);
    }
    // 5. 总时间：格式化为 MM:SS，前面补 空格
    len += sprintf((char*)Out + len, "       %02d:%02d", Run->timeAll / 60, Run->timeAll % 60);
}
/**********************************
*字符串叠加 
*显示历史记录专用
**********************************/
void RanseMsg::SHowHisList(uint8_t * Out, History_Str * His)
{
    longth = 0;
    //程序序号  5个字节  当序号个位数   当序号十位数   当序号百位
    //当序号千位 
    if (His->ID_Num < 10)   //个位
    {
        Out[longth++] = His->ID_Num % 10 + 0x30;
    }
    else if (His->ID_Num < 100)  //十位
    {
        Out[longth++] = His->ID_Num / 10 + 0x30;
        Out[longth++] = His->ID_Num % 10 + 0x30;
    }
    else if (His->ID_Num < 1000)  //百位
    {
        Out[longth++] = His->ID_Num / 100 + 0x30;
        Out[longth++] = (His->ID_Num % 100) / 10 + 0x30;
        Out[longth++] = His->ID_Num % 10 + 0x30;
    }
    else if (His->ID_Num < 10000)  //千位
    {
        Out[longth++] = His->ID_Num / 1000 + 0x30;
        Out[longth++] = (His->ID_Num % 1000) / 100 + 0x30;
        Out[longth++] = (His->ID_Num % 100) / 10 + 0x30;
        Out[longth++] = His->ID_Num % 10 + 0x30;
    }
    Out[longth++] = ';';
    //封片数量（片）  15
    Out[longth++] = His->WRKNUM / 1000 + 0x30;
    Out[longth++] = His->WRKNUM % 1000 / 100 + 0x30;
    Out[longth++] = His->WRKNUM % 100 / 10 + 0x30;
    Out[longth++] = His->WRKNUM % 10 + 0x30;
    Out[longth++] = ';';
    //染色数量（架）  15字节
    Out[longth++] = His->WRKJNUM / 100 + 0x30;
    Out[longth++] = His->WRKJNUM % 100 / 10 + 0x30;
    Out[longth++] = His->WRKJNUM % 10 + 0x30;
    Out[longth++] = ';';
    //制片时间    17个字节   2019-09-23(10bit)  19/09/23
    Out[longth++] = '2';
    Out[longth++] = '0';
    Out[longth++] = His->YEAR / 10 + 0x30;
    Out[longth++] = His->YEAR % 10 + 0x30;
    Out[longth++] = '/';
    Out[longth++] = His->MONTH / 10 + 0x30;
    Out[longth++] = His->MONTH % 10 + 0x30;
    Out[longth++] = '/';
    Out[longth++] = His->DATE / 10 + 0x30;
    Out[longth++] = His->DATE % 10 + 0x30;
    Out[longth++] = 0x00;
}
/**********************************
*字符串叠加 
*显示缺少试剂专用
**********************************/
void RanseMsg::SHowReagList(uint8_t * Out, uint8_t * Data, uint8_t * Reag)
{
    longth = 0;//当前步骤ID
    while (*Data)
    {
        Out[longth++] = *Data;
        Data++;
    }
    Out[longth++] = '-';
    Out[longth++] = '-';
    while (*Reag)
    {
        Out[longth++] = *Reag;
        Reag++;
    }
    Out[longth++] = '!';
    Out[longth++] = 0x00;
}
/**********************************
*程序名称复制的时候加个数
**********************************/
void RanseMsg::CopyProgList(uint8_t * Out, uint8_t * ProgN)
{
    longth = 0;//当前步骤ID
    while (*ProgN)
    {
        Out[longth++] = *ProgN;
        ProgN++;
    }
    Out[longth++] = '1';
    Out[longth++] = 0x00;
}
/**********************************
*显示试剂列表专用
*最多98个试剂名，工7页
**********************************/
void RanseMsg::SHowReagNameList(uint8_t Page, uint8_t Num)
{
    if (Page > 6)
    {
        return;
    }
    else
    {
        if ((Num > Page * 14) && (Num < ReagNum))   //读取的步数不应该大于总步数
        {
            for (Tempi = 0; Tempi < (Num - (Page * 14)); Tempi++)//共16条 一页
            {
                MyDacai.SetTextValue(16, 19 + Tempi, MyRanseMsg.MyReagName.ReagName[Tempi + Page * 14].Name);//修改数据
                delay_ms(10);
            }
            for (Tempi = (Num - (Page * 14)); Tempi < 14; Tempi++)//共16条 一页
            {
                MyDacai.SetTextValue(16, 19 + Tempi, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
        else if (Num <= 14)      //小于14，就1页
        {
            for (Tempi = 0; Tempi < (Num - (Page * 14)); Tempi++)//共16条 一页
            {
                MyDacai.SetTextValue(16, 19 + Tempi, MyRanseMsg.MyReagName.ReagName[Tempi + Page * 14].Name);//修改数据
                delay_ms(10);
            }
            for (Tempi = (Num - (Page * 14)); Tempi < 14; Tempi++)//共14条 一页
            {
                MyDacai.SetTextValue(16, 19 + Tempi, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
        else    //空白工程
        {
            for (uint8_t i = 0; i < 14; i++)//共14条 一页
            {
                MyDacai.SetTextValue(16, 19 + i, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
    }
}
/**********************************
*显示步骤列表专用
**********************************/
void RanseMsg::SHowStepList(uint8_t Prog, uint8_t Page, uint8_t Num)
{
    if (Prog > ProgALL)
    {
        return;
    }
    else if (Page > 2)
    {
        return;
    }
    else
    {
        if ((Num > Page * 16) && (Num < StepALL))   //读取的步数不应该大于总步数
        {
            for (Tempi = 0; Tempi < (Num - (Page * 16)); Tempi++)//共16条 一页
            {
                SHowStepList(TempData, &MyProg[Prog].ProgData.StepList[Tempi + Page * 16]);
                MyDacai.SetTextValue(14, 10 + Tempi, TempData);//修改数据
                delay_ms(10);
            }
            for (Tempi = (Num - (Page * 16)); Tempi < 16; Tempi++)//共16条 一页
            {
                MyDacai.SetTextValue(14, 10 + Tempi, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
        else if (Num <= 16)      //小于16，就1页
        {
            for (Tempi = 0; Tempi < (Num - (Page * 16)); Tempi++)//共16条 一页
            {
                SHowStepList(TempData, &MyProg[Prog].ProgData.StepList[Tempi + Page * 16]);
                MyDacai.SetTextValue(14, 10 + Tempi, TempData);//修改数据
                delay_ms(10);
            }
            for (Tempi = (Num - (Page * 16)); Tempi < 16; Tempi++)//共16条 一页
            {
                MyDacai.SetTextValue(14, 10 + Tempi, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
        else    //空白工程
        {
            for (uint8_t i = 0; i < 16; i++)//共16条 一页
            {
                MyDacai.SetTextValue(14, 10 + i, (uint8_t*)"  ");//修改数据
                delay_ms(10);
            }
        }
    }
}
/**************************************************
**缸位配置界面 
**按钮快速定位
**************************************************/
/********************************************************************************************************************
	                                  01                                                                       转运车       
	                          10   06   02                                       返蓝液      分化液     85%乙醇1   烤缸
	                17   14   11   07   03                          二甲苯5       水洗        水洗      水洗       烤缸 
	                18   15   12   08   04                          二甲苯4       水洗        水洗      水洗       烤缸        
	                19   16   13   09   05                          100%乙醇4    95%乙醇2    苏木素     二甲苯2    进缸 
 **********************************************************************************************************************/
void RanseMsg::QuickPosition()
{
    int16_t Y_Space, X_Space, Z_Sit;     //缸位之间X Y间隙
                                         //读取2和3之间的Y间距
    MyRanseMsg.SYS_GANG[0].Y = My_I2C.ReadTwoByte(0x62);
    MyRanseMsg.SYS_GANG[1].Y = My_I2C.ReadTwoByte(1 * 6 + 0x62);
    Y_Space = MyRanseMsg.SYS_GANG[1].Y - MyRanseMsg.SYS_GANG[0].Y;
    //读取2 和6之间的X间距
    MyRanseMsg.SYS_GANG[0].X = My_I2C.ReadTwoByte(0x60);
    MyRanseMsg.SYS_GANG[7].X = My_I2C.ReadTwoByte(7 * 6 + 0x60);
    X_Space = MyRanseMsg.SYS_GANG[7].X - MyRanseMsg.SYS_GANG[0].X;
    //读取2 Z轴位置
    Z_Sit = My_I2C.ReadTwoByte(0x64);
    //3 4 5 6 7号缸位
    My_I2C.WriteTwoByte(2 * 6 + 0x60, MyRanseMsg.SYS_GANG[0].X);//写
    My_I2C.WriteTwoByte(2 * 6 + 0x62, 3900);//写
    My_I2C.WriteTwoByte(2 * 6 + 0x64, Z_Sit);//写

    My_I2C.WriteTwoByte(3 * 6 + 0x60, MyRanseMsg.SYS_GANG[0].X);//写
    My_I2C.WriteTwoByte(3 * 6 + 0x62, 5130);//写
    My_I2C.WriteTwoByte(3 * 6 + 0x64, Z_Sit);//写

    My_I2C.WriteTwoByte(4 * 6 + 0x60, MyRanseMsg.SYS_GANG[0].X);//写
    My_I2C.WriteTwoByte(4 * 6 + 0x62, 6350);//写
    My_I2C.WriteTwoByte(4 * 6 + 0x64, Z_Sit);//写

    My_I2C.WriteTwoByte(5 * 6 + 0x60, MyRanseMsg.SYS_GANG[0].X);//写
    My_I2C.WriteTwoByte(5 * 6 + 0x62, 7600);//写
    My_I2C.WriteTwoByte(5 * 6 + 0x64, Z_Sit);//写

    My_I2C.WriteTwoByte(6 * 6 + 0x60, MyRanseMsg.SYS_GANG[0].X);//写
    My_I2C.WriteTwoByte(6 * 6 + 0x62, 9470);//写
    My_I2C.WriteTwoByte(6 * 6 + 0x64, Z_Sit);//写
                                             //先定位8到19号 18个缸
    for (uint8_t i = 7; i < 19; i++)
    {
        MyRanseMsg.SYS_GANG[i].X = MyRanseMsg.SYS_GANG[0].X + (i / 6) * X_Space;
        My_I2C.WriteTwoByte(i * 6 + 0x60, MyRanseMsg.SYS_GANG[i].X);//写
        MyRanseMsg.SYS_GANG[i].Y = MyRanseMsg.SYS_GANG[0].Y + (i % 6) * Y_Space;
        My_I2C.WriteTwoByte(i * 6 + 0x62, MyRanseMsg.SYS_GANG[i].Y);//写
        MyRanseMsg.SYS_GANG[i].Z = Z_Sit;
        My_I2C.WriteTwoByte(i * 6 + 0x64, MyRanseMsg.SYS_GANG[i].Z);//写
    }
}
/**************************************************
**Z轴零点保存
*2F 60 60 00 06 00 00 00         //模式选择---回原模式
*2B 40 60 00 07 00 00 00         //电机状态---使能锁机
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*2F 98 60 00 23 00 00 00         //回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点
*23 99 60 01 88 13 00 00         //回原点速度--子索引01--5000速度
*23 99 60 02 F4 01 00 00         //回原点速度--子索引02--500速度
*23 7C 60 00 00 00 00 00         //设置找原点偏移量 0
*23 9A 60 00 E8 03 00 00         //设置回原点加速度 1000
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*2B 40 60 00 1F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*查询电机状态停止到位就保存
*23 10 10 01 73 61 76 65         //保存参数
**************************************************/
void RanseMsg::ZeroMZ(void)       //Z轴零点保存
{
    switch (ZZero)
    {
        case 1:       //模式选择  ---选择回原模式
            {
                MOT[MOTZ].SetMotMod(RunMode, 0x00, Back0M);                  //6060  回原点模式   06
                ZZero++;
                break;
            }
        case 2:
            {
                if (MOT[MOTZ].SetMotModeSucFlag)                        //设置回零模式成功
                {
                    MOT[MOTZ].SetMotEnFlag = 0;                           //电机状态使能锁机
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, Back0M);    // 运动模式 6060   01
                }
                break;
            }
        case 3:                                                //电机状态使能锁机成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 4:                        //设置35回零模式
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].SetMotModeFlag = 0;                         //	回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点	
                    MOT[MOTZ].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 5:                        //设置好回零模式后就开始设置回原点速度------快速
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;              //回度点速度   子索引01--5000速度
                    MOT[MOTZ].SetMotSpeed(BackS0, 0x01, MyData.Z_SLW_SPD);    //回原点速度设置 0x6099 
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                }
                break;
            }
        case 6:                        //设置好回零模式后就开始设置回原点速度------慢速
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;              //回度点速度   子索引02--500速度
                    MOT[MOTZ].SetMotSpeed(BackS0, 0x02, MyData.Z_SLW_SPD);    //回原点速度设置 0x6099 
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(BackS0, 0x01, MyData.Z_SLW_SPD);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 7:                        //设置找原点偏移量   0
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotRPulFlag = 0;
                    MOT[MOTZ].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(BackS0, 0x02, MyData.Z_SLW_SPD);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 8:                        //设置回原点加速度   1000
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;                  //回度点加速度   1000速度
                    MOT[MOTZ].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                }
                break;
            }
        case 9:                        //电机状态-电机准备好、接通主回路电、快速停机1无效、驱动运行
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 11:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        ZZero++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        ZZero = 9;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 12: //6041h.bit6 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit6 = 0 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    ZZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ2Suc = 2;                               //电机原点完成
                        MOT[MOTZ].PZ15Suc = 2;                              //目标原点零点完成
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        ZZero++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x0F
                        ZZero = 12;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 14:                        //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].PZ15Suc == 1))  //6041h.bit12 = 1 && 6041h.bit15 = 1     原点完成  原点零点完成
                    {
                        ZZero = 0xFF;
                        MOT[MOTZ].SetRegiste23(SaveData, 0x01, 0x73617665);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**Y轴零点保存
*2F 60 60 00 06 00 00 00         //模式选择---回原模式
*2B 40 60 00 07 00 00 00         //电机状态---使能锁机
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*2F 98 60 00 23 00 00 00         //回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点
*23 99 60 01 88 13 00 00         //回原点速度--子索引01--5000速度
*23 99 60 02 F4 01 00 00         //回原点速度--子索引02--500速度
*23 7C 60 00 00 00 00 00         //设置找原点偏移量 0
*23 9A 60 00 E8 03 00 00         //设置回原点加速度 1000
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*查询电机状态停止到位就保存
*23 10 10 01 73 61 76 65         //保存参数
**************************************************/
void RanseMsg::ZeroMY(void)       //Y轴零点保存
{
    switch (YZero)
    {
        case 1:       //模式选择  ---选择回原模式
            {
                MOT[MOTY].SetMotMod(RunMode, 0x00, Back0M);                  //6060  回原点模式   06
                YZero++;
                break;
            }
        case 2:
            {
                if (MOT[MOTY].SetMotModeSucFlag)                        //设置回零模式成功
                {
                    MOT[MOTY].SetMotEnFlag = 0;                           //电机状态使能锁机
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotMod(RunMode, 0x00, Back0M);    // 运动模式 6060   01
                }
                break;
            }
        case 3:                                                //电机状态使能锁机成功
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 4:                        //设置35回零模式
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].SetMotModeFlag = 0;                         //	回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点	
                    MOT[MOTY].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 5:                        //设置好回零模式后就开始设置回原点速度------快速
            {
                if (MOT[MOTY].SetMotModeSucFlag)
                {
                    MOT[MOTY].SetMotSpeedFlag = 0;              //回度点速度   子索引01--5000速度
                    MOT[MOTY].SetMotSpeed(BackS0, 0x01, 0x1388);    //回原点速度设置 0x6099 
                    YZero++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                }
                break;
            }
        case 6:                        //设置好回零模式后就开始设置回原点速度------慢速
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)
                {
                    MOT[MOTY].SetMotSpeedFlag = 0;              //回度点速度   子索引02--500速度
                    MOT[MOTY].SetMotSpeed(BackS0, 0x02, 0x01F4);    //回原点速度设置 0x6099 
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotSpeed(BackS0, 0x01, 0x1388);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 7:                        //设置找原点偏移量   0
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)
                {
                    MOT[MOTY].SetMotRPulFlag = 0;
                    MOT[MOTY].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotSpeed(BackS0, 0x02, 0x01F4);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 8:                        //设置回原点加速度   1000
            {
                if (MOT[MOTY].SetMotRPulSucFlag)
                {
                    MOT[MOTY].SetMotSpeedFlag = 0;                  //回度点加速度   1000速度
                    MOT[MOTY].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                }
                break;
            }
        case 9:                        //电机状态-电机准备好、接通主回路电、快速停机1无效、驱动运行
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)
                {
                    MOT[MOTY].SetMotEnFlag = 0;
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 11:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        YZero++;
                    }
                    else
                    {
                        MOT[MOTY].SetMotSpeedSucFlag = 1;
                        YZero = 9;
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 12: //6041h.bit6 = 1 等待定位开始
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                         // 6041h.bit6 = 0 等待定位开始
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    YZero++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTY].AskMotStaFlag = 0;
                        MOT[MOTY].PZ2Suc = 2;                               //电机原点完成
                        MOT[MOTY].PZ15Suc = 2;                              //目标原点零点完成
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        YZero++;
                    }
                    else
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x0F
                        YZero = 12;
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 14:         //case 14                //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTZ].PZ15Suc == 1))  //6041h.bit10 = 1 && 6041h.bit15 = 1  位置到达   原点完成  原点零点完成
                    {
                        YZero = 0xFF;
                        MOT[MOTY].SetRegiste23(SaveData, 0x01, 0x73617665);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**X轴零点保存
*2F 60 60 00 06 00 00 00         //模式选择---回原模式
*2B 40 60 00 07 00 00 00         //电机状态---使能锁机
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*2F 98 60 00 23 00 00 00         //回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点
*23 99 60 01 88 13 00 00         //回原点速度--子索引01--5000速度
*23 99 60 02 F4 01 00 00         //回原点速度--子索引02--500速度
*23 7C 60 00 00 00 00 00         //设置找原点偏移量 0
*23 9A 60 00 E8 03 00 00         //设置回原点加速度 1000
*2B 40 60 00 0F 00 00 00         //电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行
*查询电机状态停止到位就保存
*23 10 10 01 73 61 76 65         //保存参数
**************************************************/
void RanseMsg::ZeroMX(void)       //X轴零点保存
{
    switch (XZero)
    {
        case 1:       //模式选择  ---选择回原模式
            {
                MOT[MOTX].SetMotMod(RunMode, 0x00, Back0M);                  //6060  回原点模式   06
                XZero++;
                break;
            }
        case 2:
            {
                if (MOT[MOTX].SetMotModeSucFlag)                        //设置回零模式成功
                {
                    MOT[MOTX].SetMotEnFlag = 0;                           //电机状态使能锁机
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, Back0M);    // 运动模式 6060   01
                }
                break;
            }
        case 3:                                                //电机状态使能锁机成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 4:                        //设置35回零模式
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].SetMotModeFlag = 0;                         //	回原点模式--35--35号回原过程描述：回原启动后，电机不运行，设置当前位置为原点	
                    MOT[MOTX].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 5:                        //设置好回零模式后就开始设置回原点速度------快速
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].SetMotSpeedFlag = 0;              //回度点速度   子索引01--5000速度
                    MOT[MOTX].SetMotSpeed(BackS0, 0x01, 0x1388);    //回原点速度设置 0x6099 
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(Back0Mod, 0x00, MZero23);         //设置模式 0x6098   0x23
                }
                break;
            }
        case 6:                        //设置好回零模式后就开始设置回原点速度------慢速
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    MOT[MOTX].SetMotSpeedFlag = 0;              //回度点速度   子索引02--500速度
                    MOT[MOTX].SetMotSpeed(BackS0, 0x02, 0x01F4);    //回原点速度设置 0x6099 
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(BackS0, 0x01, 0x1388);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 7:                        //设置找原点偏移量   0
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    MOT[MOTX].SetMotRPulFlag = 0;
                    MOT[MOTX].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(BackS0, 0x02, 0x01F4);    //回原点速度设置 0x6099 
                }
                break;
            }
        case 8:                        //设置回原点加速度   1000
            {
                if (MOT[MOTX].SetMotRPulSucFlag)
                {
                    MOT[MOTX].SetMotSpeedFlag = 0;                  //回度点加速度   1000速度
                    MOT[MOTX].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(OffsetZO, 0x00, 0);         // 原点偏移量   0x607C  0
                }
                break;
            }
        case 9:                        //电机状态-电机准备好、接通主回路电、快速停机1无效、驱动运行
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(BackSU, 0x00, 0x03E8);    //回原点速度设置 0x609A 
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 11:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        XZero++;
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        XZero = 9;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 12: //6041h.bit6 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit6 = 0 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    XZero++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTX].AskMotStaFlag = 0;
                        MOT[MOTX].PZ2Suc = 2;                               //电机原点完成
                        MOT[MOTX].PZ15Suc = 2;                              //目标原点零点完成
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        XZero++;
                    }
                    else
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x0F
                        XZero = 12;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 14:                        //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ15Suc == 1))  //6041h.bit10 = 1 && 6041h.bit15 = 1 位置到达    原点完成  原点零点完成
                    {
                        XZero = 0xFF;
                        MOT[MOTX].SetRegiste23(SaveData, 0x01, 0x73617665);
                        SoundMsg.JQCWarn(ERRADRR1);
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**Z轴复位
**位置模式   绝对位置0
**1-6064h    先查询下编码器的值
**2-6060h = 1 切换到位置模式
**3-6061h = 1 查询是否切换位置模式完成
**4-6040h = 07  先使能锁机
**3-607Ah = 位置 6081h = 速度 写入运动数据
**************************************************/
void RanseMsg::RestZ(void)       //Z轴复位
{
    switch (Zrst)
    {
        //先查询下Z编码器值
        case 1://设定电机运动速度
            {
                MyDacai.SetTextValue(0, 3, (uint8_t*)"染色Z电机复位...");//
                MOT[MOTZ].AskMotStaFlag = 0;
                MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值6064
                Zrst++;
                break;
            }
        case 2:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    MOT[MOTZ].SetMotModeFlag = 0;                         //电机运动模式配置
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);          //6060  位置模式1
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);           //查询6064编码器的值
                }
                break;
            }
        case 3:                                                   //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                           //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);      //查询状态 6061
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 4:                                                //位置模式设置好了就再使能锁机
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式     
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Zrst++;
                    }
                    else
                    {
                        Zrst = 1;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 5:                                                     //使能锁机完毕  发送0F
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 6://配置电机运动参数
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].SetMotRPulFlag = 0;
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A  0
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 7: //定位命令准备
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)
                {
                    //				MyData.Z_SLW_SPD=MyData.Z_SLW_SPD>6000?6000:MyData.Z_SLW_SPD;    //Z轴带架速度
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_SLW_SPD);    // 电机运动速度 6081
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A 0 
                }
                break;
            }
        case 8: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_SLW_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 9:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Zrst++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Zrst = 8;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 11: //6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit2 = 0 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Zrst++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 12:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ10Suc = 2;                               //电机位置到达
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        Zrst++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Zrst = 11;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0))  //6041h.bit10 = 1     电机位置到达
                    {
                        Zrst = 0xFF;
                    }
                    else if (MOT[MOTZ].PZ7Suc == 1) //电机驱动器报警  或者电机释放
                    {
                        RstWarnCount++;
                        if (RstWarnCount < 3)
                        {
                            Zrst = 0xFE;
                            WarnMoto = MOTZ;                        //报警电机为Z轴
                            WarnClearStep = 1;
                        }
                        else
                        {
                            //提示Z轴故障
                            Zrst = 0xFE;
                            Ran_Paused = 1;                        //暂停标志
                            WarnMoto = MOTZ;                        //报警电机为Z轴
                            MyDacai.SetButtonValue(2, 157, 1);       //染色开始暂停键按下
                                                                     //报警声
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件110 显示状态 
                            MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴故障
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴复位故障ZR13！");
                            MyDacai.SetScreen(18);//监控状态详情界面					
                        }
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                                //电机到位
                        MOT[MOTZ].PZ7Suc = 2;                                 //电机报警
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                                //电机到位
                    MOT[MOTZ].PZ7Suc = 2;                                 //电机报警
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**Z轴下降   用绝对位置命令
**1-6060h = 1切换到位置模式
**2-6061h = 1 等待切换位置模式完成
**3-607Ah = 位置 6081h = 速度 写入运动数据
**4-6040h = 0x0F 定位命令准备
**5-6041h.bit12 = 0 定位命令准备
**6-6040h = 0x1F 定位命令触发
**7-6041h.bit12 = 1 等待定位开始
**8-6040h.bit4 = 0 复位定位触发
**9-查询电机状态6041
**10-6041h.bit10 = 1 且 6041h.bit12 = 0或 6041.bit15 = 1 目标位置到达，定位完成
**************************************************/
void RanseMsg::DownZ(void)
{
    switch (Zwok)
    {
        case 1://设定电机运动模式
            {
                SendCount = 0;
                MOT[MOTZ].SetMotModeFlag = 0;
                MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                Zwok++;
                break;
            }
        case 2: //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Zwok++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 3://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Zwok = 0xA1;
                    }
                    else
                    {
                        Zwok = 1;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 0xA1:
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MyHand.StepZTemp = (MyRanseMsg.SYS_GANG[MyHand.HandNow].Z > 8000) ? 8000 : (MyHand.StepZTemp = MyRanseMsg.SYS_GANG[MyHand.HandNow].Z);        //Z轴下降值;        //Z轴下降值
                    MOT[MOTZ].SetMotRPulFlag = 0;
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  300
                    Zwok = 4;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 4:  //配置电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    //				MyData.Z_RUN_SPD=MyData.Z_RUN_SPD>6000?6000:MyData.Z_RUN_SPD;
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                    Zwok++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  
                }
                break;
            }
        case 5: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Zwok++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 6: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Zwok++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 7: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Zwok++;
                    }
                    else if (MOT[MOTZ].PZ7Suc == 1) //电机报警  释放
                    {
                        Zwok = 0xFE;
                        Ran_Paused = 1;                        //暂停标志
                        WarnMoto = MOTZ;     //报警电机为Z轴
                                             //封片开始键按下显示暂停
                        MyDacai.SetButtonValue(2, 157, 1);       //染色开始暂停键按下
                                                                 //报警声
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件110 显示状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴故障
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴下故障ZW7！");
                        MyDacai.SetScreen(18);//监控状态详情界面
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Zwok = 5;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 0;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 8: //6041h.bit2 = 0 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ7Suc = 0;                         // 6041h.bit7 = 0 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Zwok++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 9://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0))  //6041h.bit10 = 1 目标位置到达，定位完成
                    {
                        //读取下编码器的值，如果编码器到位了，那就OK
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Zwok++;
                    }
                    else if (MOT[MOTZ].PZ7Suc == 1) //电机报警  释放
                    {
                        Zwok = 0xFE;
                        Ran_Paused = 1;                        //暂停标志
                        WarnMoto = MOTZ;     //报警电机为Z轴
                                             //封片开始键按下显示暂停
                        MyDacai.SetButtonValue(2, 157, 1);       //染色开始暂停键按下
                                                                 //报警声
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件110 显示状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴故障
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴下故障ZW9！");
                        MyDacai.SetScreen(18);//监控状态详情界面
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ7Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ7Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 10:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNow].Z) && (MyRanseMsg.SYS_GANG[MyHand.HandNow].Z + 50 > MOT[MOTZ].Code))   //在下面
                    {
                        Zwok = 0xFF;
                    }
                    else
                    {
                        Zwok = 1;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**Y轴复位
**************************************************/
void RanseMsg::RestY(void)
{
    switch (Yrst)
    {
        //先查询下Z编码器值
        case 1://设定电机运动速度
            {
                MyDacai.SetTextValue(0, 3, (uint8_t*)"染色Y电机复位...");//
                MOT[MOTY].AskMotStaFlag = 0;
                MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值6064
                Yrst++;
                break;
            }
        case 2:
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    MOT[MOTY].SetMotModeFlag = 0;                         //电机运动模式配置
                    MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);          //6060  位置模式1
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);           //查询6064编码器的值
                }
                break;
            }
        case 3:                                                   //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTY].SetMotModeSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].RunModBac = 0;                           //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);      //查询状态 6061
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 4:                                                //位置模式设置好了就再使能锁机
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].RunModBac == 1)   //位置模式     
                    {
                        MOT[MOTY].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Yrst++;
                    }
                    else
                    {
                        Yrst = 1;
                    }
                }
                else
                {
                    MOT[MOTY].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 5:                                                     //使能锁机完毕  发送0F
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 6://配置电机运动参数
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].SetMotRPulFlag = 0;
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A  0
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 7: //定位命令准备
            {
                if (MOT[MOTY].SetMotRPulSucFlag)
                {
                    // MyData.Y_OCC_SPD = MyData.Y_OCC_SPD > 6000 ? 6000 : MyData.Y_OCC_SPD;    //Z轴带架速度
                    MOT[MOTY].SetMotSpeedFlag = 0;
                    MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A 0 
                }
                break;
            }
        case 8: //定位命令准备
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)
                {
                    MOT[MOTY].SetMotEnFlag = 0;
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 9:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Yrst++;
                    }
                    else
                    {
                        MOT[MOTY].SetMotSpeedSucFlag = 1;
                        Yrst = 8;
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 11: //6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                         // 6041h.bit2 = 0 等待定位开始
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Yrst++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 12:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTY].AskMotStaFlag = 0;
                        MOT[MOTY].PZ10Suc = 2;                               //电机位置到达
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        Yrst++;
                    }
                    else
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Yrst = 11;
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTY].PZ7Suc == 0))  //6041h.bit10 = 1     电机位置到达
                    {
                        Yrst = 0xFF;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机驱动器报警  或者电机释放
                    {
                        RstWarnCount++;
                        if (RstWarnCount < 3)
                        {
                            Yrst = 0xFE;
                            WarnMoto = MOTY;                        //报警电机为Y轴
                            WarnClearStep = 1;
                        }
                        else
                        {
                            //提示Z轴故障
                            Yrst = 0xFE;
                            Ran_Paused = 1;                        //暂停标志
                            WarnMoto = MOTY;                        //报警电机为Y轴
                            MyDacai.SetButtonValue(2, 157, 1);       //染色开始暂停键按下
                                                                     //报警声
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件110 显示状态 
                            MyDacai.AnimationPlayFrame(18, 19, 0);     //Y轴故障
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴复位故障ZR13！");
                            MyDacai.SetScreen(18);//监控状态详情界面					
                        }
                    }
                    else
                    {
                        MOT[MOTY].PZ10Suc = 2;                                //电机到位
                        MOT[MOTY].PZ7Suc = 2;                                 //电机报警
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTY].PZ10Suc = 2;                                //电机到位
                    MOT[MOTY].PZ7Suc = 2;                                 //电机报警
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**X轴复位
**位置模式   绝对位置0
**1-6064h    先查询下编码器的值
**2-6060h = 1 切换到位置模式
**3-6061h = 1 查询是否切换位置模式完成
**4-6040h = 07  先使能锁机
**3-607Ah = 位置 6081h = 速度 写入运动数据
**************************************************/
void RanseMsg::RestX(void)
{
    switch (Xrst)
    {
        //先查询下Z编码器值
        case 1://设定电机运动速度
            {
                MyDacai.SetTextValue(0, 3, (uint8_t*)"染色X电机复位...");//
                MOT[MOTX].AskMotStaFlag = 0;
                MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值6064
                Xrst++;
                break;
            }
        case 2:
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    MOT[MOTX].SetMotModeFlag = 0;                         //电机运动模式配置
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);          //6060  位置模式1
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);           //查询6064编码器的值
                }
                break;
            }
        case 3:                                                   //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                           //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);      //查询状态 6061
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 4:                                                //位置模式设置好了就再使能锁机
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式     
                    {
                        MOT[MOTX].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Xrst++;
                    }
                    else
                    {
                        Xrst = 1;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 5:                                                     //使能锁机完毕  发送0F
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].SetMotEnFlag = 0;                       //直接发送电机状态---电机准备好、接通主回路电、快速停机1无效、驱动运行				
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);         //查询状态字6040   0x0F
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 6://配置电机运动参数
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].SetMotRPulFlag = 0;
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A  0
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 7: //定位命令准备
            {
                if (MOT[MOTX].SetMotRPulSucFlag)
                {
                    // MyData.X_OCC_SPD = MyData.X_OCC_SPD > 6000 ? 6000 : MyData.X_OCC_SPD;    //Z轴带架速度
                    MOT[MOTX].SetMotSpeedFlag = 0;
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A 0 
                }
                break;
            }
        case 8: //定位命令准备
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 9:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 10:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Xrst++;
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        Xrst = 8;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 11: //6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 0 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xrst++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 12:                        //实时查询电机驱动是否准备好状态
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTX].AskMotStaFlag = 0;
                        MOT[MOTX].PZ10Suc = 2;                               //电机位置到达
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);      //查询电机运动状态
                        Xrst++;
                    }
                    else
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Xrst = 11;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 13:                        //实时查询电机驱动是否到达   到位然后就保存参数
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0))  //6041h.bit10 = 1     电机位置到达
                    {
                        Xrst = 0xFF;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //电机驱动器报警  或者电机释放
                    {
                        RstWarnCount++;
                        if (RstWarnCount < 3)
                        {
                            Xrst = 0xFE;
                            WarnMoto = MOTX;                        //报警电机为X轴
                            WarnClearStep = 1;
                        }
                        else
                        {
                            //提示Z轴故障
                            Xrst = 0xFE;
                            Ran_Paused = 1;                        //暂停标志
                            WarnMoto = MOTX;                        //报警电机为X轴
                            MyDacai.SetButtonValue(2, 157, 1);       //染色开始暂停键按下
                                                                     //报警声
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件110 显示状态 
                            MyDacai.AnimationPlayFrame(18, 19, 0);     //X轴故障
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴复位故障ZR13！");
                            MyDacai.SetScreen(18);//监控状态详情界面					
                        }
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;                                //电机到位
                        MOT[MOTX].PZ7Suc = 2;                                 //电机报警
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;                                //电机到位
                    MOT[MOTX].PZ7Suc = 2;                                 //电机报警
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);   //查询状态字6041
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**X、Y、Z轴复位
**************************************************/
void RanseMsg::RestXYZ(uint8_t i)
{
    if (i == 1)     //Z轴复位
    {
        RestZ();
    }
    else if (i == 2)//Y轴复位
    {
        RestY();
    }
    else if (i == 3)//X轴复位
    {
        RestX();
    }
    else if (i == 4)//按 Z -> X -> Y 顺序复位，前一轴完成(0xFF)后才运行下一轴
    {
        RestZ();
        if (Zrst == 0xFF)
        {
            RestX();
            if (Xrst == 0xFF)
            {
                RestY();
            }
        }
        if (Xrst == 0xFF && Yrst == 0xFF && Zrst == 0xFF)   //如果全部复位了，则染色机XYZ复位完成
        {
            MyHand.HandOld = 0;      //初始位置
            XYZMOTOEFlag = 0;
            MyRst.FLG_RST_RALL = 0xFF;
            MyRst.FLG_RST_flag = 0xFF;
            //只有第一次开机才弹出喷胶界面，封片，染色都完成复位才切换界面
            if (!First_boot_flag && (MyRst.FLG_RST_FALL == 0x80))
            {
                First_boot_flag = 1;
				// MyDacai.SetScreen(32);  //切换到进出缸调试界面
               MyDacai.SetScreen(2);  //切换到监控界面
                if (MyData.TPSTARTDLY > 0)//开机喷胶延时大于0
                {
                    delay_ms(500);//等待屏幕稳定
//					MyDacai.SetScreen(19);  //切换到开机第一次喷胶界面
                }
            }
            else if (First_boot_flag == 2 && (MyRst.FLG_RST_FALL == 0x80))     //断电异常
            {
                First_boot_flag = 3;
                MyDacai.SetScreen(20);  //切换到开机异常
            }
        }
    }
}
/**************************************************
**Z轴动作处理  后退上升
**XY后退到抓取位置 Z轴复位
**************************************************/
void RanseMsg::MoveUpDown(void)
{
    switch (UpDown)
    {
        case 1:     //读取X轴编码器的值
            {
                MOT[MOTX].AskMotStaFlag = 0;
                MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                UpDown++;
                break;
            }
        case 2:  //判读X轴的编码器值
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNext].X) && (MyRanseMsg.SYS_GANG[MyHand.HandNext].X + 50 > MOT[MOTX].Code))//偏离缸位左右各50脉冲
                                                                                                                                                         //机械手X轴在放的位置
                    {
                        MOT[MOTX].SetMotModeFlag = 0;
                        MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    //配置运动模式 6060   01 X轴先后退
                        UpDown++;        //继续判断Y轴
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                        UpDown = 14; //不在放的位置的话Z轴可回原点
                    }
                }
                else
                {
                    Rx_Count++;
                    if (Rx_Count > 300)
                    {
                        Rx_Count = 0;
                        UpDown = 1;       //重新查询编码器值
                    }
                }
                break;
            }
        case 3:  //查询位置模式配置是否成功
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    UpDown++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 4://X 轴运动模式配置成功然后配置位置
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式
                    {
                        MyHand.StepXTemp = (MyRanseMsg.SYS_GANG[MyHand.HandNext].X > MyData.X_ZHA_DIS) ? (MyRanseMsg.SYS_GANG[MyHand.HandNext].X - MyData.X_ZHA_DIS) : 0;//目标坐标 X轴先后退到抓取位置
                        MOT[MOTX].SetMotRPulFlag = 0;
                        MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                        UpDown++;
                    }
                    else
                    {
                        MOT[MOTX].AskMotStaFlag = 0;
                        UpDown = 2;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 5:  //配置X轴后退速度抓取速度
            {
                if (MOT[MOTX].SetMotRPulSucFlag)
                {
                    //					MyData.X_ZHA_SPD=MyData.X_ZHA_SPD>500?500:MyData.X_ZHA_SPD;
                    MOT[MOTX].SetMotSpeedFlag = 0;
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                    UpDown++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 6:  //X轴电机定位命令准备
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)    //Y轴速度控制成功     
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    UpDown++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 7: //查询定位命令准备是否成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                       // 6041h.bit6 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    UpDown++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 8: //X轴定位准备命令OK
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   // 6041h.bit6 = 1 定位命令准备
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        UpDown++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
                        UpDown = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误UD8！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        UpDown = 6;
                    }
                }
                else
                {
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit6 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 9: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 0 等待运行
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    UpDown++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 10://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   // 6041h.bit2 = 1 开始运行 发送成功 
                    {
                        SendCount = 0;
                        MOT[MOTX].AskMotStaFlag = 0;
                        MOT[MOTX].PZ2Suc = 2;                              //电机是否还转
                        MOT[MOTX].PZ3Suc = 2;                              //是否故障
                        MOT[MOTX].PZ10Suc = 2;                                //是否到位
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                                                                              //					MOT[MOTX].SetMotEnFlag=0;
                                                                              //					MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
                        UpDown = 12;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
                        UpDown = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误UD10！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警   不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次UD10！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        UpDown = 7;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //		case 11: //X轴运动
        //		{
        //			if(MOT[MOTX].SetMotEnSucFlag)
        //			{
        //				MOT[MOTX].AskMotStaFlag=0;
        //				MOT[MOTX].PZ10Suc=2;                              //电机是否还转
        //				MOT[MOTX].PZ12Suc=2;                              //目标是否生效
        //				MOT[MOTX].PZ15Suc=2;                                //是否到位
        //				MOT[MOTX].ASKMotState(MotState,0x00,StaCod);        //查询电机运动状态
        //				UpDown++;
        //			}
        //			else
        //			{
        //				MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
        //			}
        //            break;
        //		}
        case 12://判断X轴是否到位,此时Z轴可以上升了,配置Z轴运动状态 位置模式   回0
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0)) || (MOT[MOTX].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit7 = 0||6041.bit5 = 1 目标位置到达且无警告，停止 定位完成
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01					
                        UpDown++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
                        UpDown = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误UD12！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;                              //电机是否到位
                        MOT[MOTX].PZ5Suc = 2;                                //是否停止
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTX].PZ5Suc = 2;                                //是否停止
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 13: //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    UpDown++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 14://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式
                    {
                        MyHand.StepZTemp = 0;           //Z轴复位
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  300
                        UpDown++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        UpDown = 13;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 15:  //配置电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    //				MyData.Z_RUN_SPD=MyData.Z_RUN_SPD>500?500:MyData.Z_RUN_SPD;
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                    UpDown++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  
                }
                break;
            }
        case 16: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    UpDown++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 17: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                       // 6041h.bit6 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    UpDown++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 18: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //0F  判断bit2
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        UpDown++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
                        UpDown = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误UD18！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        UpDown = 16;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 0;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 19: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ3Suc = 2;                         // 6041h.bit3 = 2
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    UpDown = 22;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        //		case 20://6040h.bit4 = 0 复位定位触发
        //		{
        //			if(MOT[MOTZ].AskMotStaSucFlag)
        //			{
        //				if(MOT[MOTZ].PZ12Suc==1)   //1F 发送成功
        //				{
        //					MOT[MOTZ].SetMotEnFlag=0;
        //					SendCount=0;
        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //					UpDown++;
        //				}
        //				else if((MOT[MOTZ].PZ3Suc==1)||((MOT[MOTZ].Sta6041M&0x07)==0x00)) //电机报警  释放
        //				{
        //					UpDown_ER=UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
        //					UpDown=0XFE;         //阻转
        //					WarnMoto=MOTZ;//记录故障电机
        //					Ran_Paused = 1;
        //					SoundC=MyFlag.WARNTIME;
        //					WarningFlag=WarningFlag|0x01;
        //					//监控界面2 控件104 显示错误状态 
        //					MyDacai.AnimationPlayFrame(18,19,0);     //Z轴错误
        //					MyDacai.SetTextValue(18,2,(uint8_t*)"Z轴错误UD20！");
        //					MyDacai.SetButtonValue(2,157,1);           //暂停键按下
        //					MyDacai.SetScreen(18);//监控状态详情界面			
        //				}
        //				else
        //				{
        //					SendCount++;
        //					if(SendCount>200)//超过200次报警   不暂停
        //					{
        //						SoundC=MyFlag.WARNTIME;
        //						WarningFlag=WarningFlag|0x01;
        //						//监控界面2 控件104 显示错误状态 
        //						MyDacai.SetTextValue(18,2,(uint8_t*)"发送启动超次UD20！");
        //						MyDacai.SetScreen(18);//监控状态详情界面
        //					}
        //					MOT[MOTZ].SetMotEnFlag=0;
        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,Moto0F);            //电机使能0x6040  0x5F
        //					UpDown=17;
        //				}
        //			}
        //			else
        //			{
        //				MOT[MOTZ].ASKMotState(MotState,0x00,0x01);   //查询状态字6041
        //			}
        //			break;
        //		}
        //		case 21:  //查询状态字6041
        //		{
        //			if(MOT[MOTZ].SetMotEnSucFlag)
        //			{
        //				MOT[MOTZ].AskMotStaFlag=0;
        //				MOT[MOTZ].PZ10Suc=2;                              //电机是否还转
        //				MOT[MOTZ].PZ12Suc=2;                              //目标是否生效
        //				MOT[MOTZ].PZ15Suc=2;                                //是否到位
        //        MOT[MOTZ].ASKMotState(MotState,0x00,StaCod);        //查询电机运动状态
        //        UpDown++;		
        //			}	
        //			else
        //			{
        //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //			}	
        //			break;
        //		}
        case 22://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ3Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        UpDown = 0xFF;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = UpDown;     //记录错误位置，点击继续时从当前前一个位置工作
                        UpDown = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误UD22！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ15Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ15Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**去抓动作处理   绝对位置定位
**Z轴复位位置 XY去抓取位置 Z轴下降 XY前进去抓
**1-6060h = 1切换到位置模式    X轴  Y轴都先设置成功
**2-6061h = 1 等待切换位置模式完成
**3-607Ah = 位置 6081h = 速度 写入运动数据  XY对应写入数据
**4-6040h = 0x0F 定位命令准备   XY轴
**5-6041h.bit12 = 0 定位命令准备
**6-6040h = 0x1F 定位命令触发
**7-6041h.bit12 = 1 等待定位开始
**8-6040h.bit4 = 0 复位定位触发
**9-查询电机状态6041
**10-6041h.bit10 = 1 且 6041h.bit12 = 0或 6041.bit15 = 1 目标位置到达，定位完成
**************************************************/
void RanseMsg::MoveGoto(void)
{
    switch (Goto)
    {
        case 1:     //读取X轴编码器的值
            {
                if ((MyRanseMsg.Move == 0) || (MyRanseMsg.Move == 0xFF))
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                    Goto++;
                }
                break;
            }
        case 2:  //判读X轴的编码器值
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNow].X) && (MyRanseMsg.SYS_GANG[MyHand.HandNow].X + 50 > MOT[MOTX].Code))//偏离缸位左右各50脉冲
                                                                                                                                                       //机械手X轴在当前位置，再查询下Y轴的编码器值
                    {
                        MOT[MOTY].AskMotStaFlag = 0;
                        MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Goto = 0xA0;        //继续判断Y轴
                    }
                    else     //机械手不在当前位置，再重新查询一边
                    {
                        Check_Code++;
                        if (Check_Code > 3)    //问了三次还是没在位置
                        {
                            Check_Code = 0;
                            Goto = 0xA4;
                        }
                        else                 //重新查询一边位置
                        {
                            Goto = 1;
                        }
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 0xA0:         //判断Y轴是否在位置
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNow].Y) && (MyRanseMsg.SYS_GANG[MyHand.HandNow].Y + 50 > MOT[MOTY].Code))
                    //机械手X Y 都在当前位置
                    {
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Goto = 0xA1;     //继续判断Z轴
                    }
                    else            //查询Y轴位置
                    {
                        Check_Code++;
                        if (Check_Code > 3)    //问了三次还是没在位置
                        {
                            Check_Code = 0;
                            Goto = 0xA4;
                        }
                        else                 //重新查询一边位置
                        {
                            MOT[MOTY].AskMotStaFlag = 0;
                            MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        }
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 0xA1:         //判断Z轴是否在位置
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNow].Z) && (MyRanseMsg.SYS_GANG[MyHand.HandNow].Z + 50 > MOT[MOTZ].Code))//不在复位点位置，先复位
                                                                                                                                                       //机械手X Y Z 都在当前位置
                    {
                        //					Zrst = 1;//互斥
                        //					MyRanseMsg.XYZrst=1;  //Z轴复位
                        Goto = 0xF0;
                    }
                    else           //重新查询Z轴3次
                    {
                        Check_Code++;
                        if (Check_Code > 3)    //问了三次还是没在位置
                        {
                            Check_Code = 0;
                            Goto = 0xA4;
                        }
                        else                 //重新查询一边位置
                        {
                            MOT[MOTZ].AskMotStaFlag = 0;
                            MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        }
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        //		case 0xF0://复完位重新查询Z轴编码器值
        //		{
        //			if(Zrst==0xFF)
        //				Goto=0xA0;
        //			break;
        //		}
        case 0xA4:  //先判读一下Z轴是否在复位点
            {
                MOT[MOTZ].AskMotStaFlag = 0;
                MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                Goto = 3;
                break;
            }
        case 3:    //判读Z轴是否在复位点
            {
                if (MOT[MOTZ].AskMotStaSucFlag)    //接收到数据
                {
                    MOT[MOTZ].Rx_SucFlag = 0;
                    if (MOT[MOTZ].Code < 100)     //Z轴编码器小于100，则认为在复位点
                    {
                        Goto = 24;                 //直接XY走位即可
                    }
                    else if (MyHand.HandOld == MyHand.HandNow)  //上次的缸位号和当前的缸位号一致
                    {
                        Goto = 14; //Z轴上升		              	
                    }
                    else                   //Z轴不在复位点那判断一下编码器的值在什么位置
                    {
                        if (MOT[MOTZ].Code > MyData.Z_SPPO)     //如果Z轴编码器的值还大于甩片位置那就应该在下面了		X先后退Z轴在上升
                        {
                            Goto = 0xA5;
                        }
                        else
                        {
                            Goto = 24;
                        }
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 0xA5:  //那就先定位X轴的位置，让他在缸位号位置-去抓取距离。先配置位置模式  01
            {
                MOT[MOTX].SetMotModeFlag = 0;
                MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                Goto = 4;
                break;
            }
        case 4:   //查询电机的配置状态 6061
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 5://X 轴运动模式配置成功然后配置位置
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式
                    {
                        //					MyHand.StepXTemp = (MyRanseMsg.SYS_GANG[MyHand.HandOld].X > MyData.X_ZHA_DIS)?(MyRanseMsg.SYS_GANG[MyHand.HandOld].X - MyData.X_ZHA_DIS+MyData.X_ZQ_GAIN):0;//目标坐标
                        if (MyRanseMsg.SYS_GANG[MyHand.HandOld].X > MyData.X_ZHA_DIS)
                        {
                            MyHand.StepXTemp = MyRanseMsg.SYS_GANG[MyHand.HandOld].X - MyData.X_ZHA_DIS + MyData.X_ZQ_GAIN;
                        }
                        else
                        {
                            MyHand.StepXTemp = 0;
                        }
                        MyHand.StepXTemp = MyRanseMsg.SYS_GANG[MyHand.HandOld].X + MyData.X_ZHA_DIS + MyData.X_ZQ_GAIN;
                        MOT[MOTX].SetMotRPulFlag = 0;
                        MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                        Goto++;
                    }
                    else
                    {
                        Goto = 0xA5;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 6:  //配置X轴速度
            {
                if (MOT[MOTX].SetMotRPulSucFlag)
                {
                    //				MyData.X_ZHA_SPD=MyData.X_ZHA_SPD>500?500:MyData.X_ZHA_SPD;
                    MOT[MOTX].SetMotSpeedFlag = 0;
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 7:  //X轴电机定位命令准备
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)    //Y轴速度控制成功     
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 8: //查询定位命令准备是否成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 2;                       // 6041h.bit2 = 2 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 9: //X轴定位准备命令OK
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)// 6041h.bit2 = 1 驱动准备好了
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Goto++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT9！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        Goto = 7;
                    }
                }
                else
                {
                    MOT[MOTX].PZ2Suc = 2;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 10: //  已经1F了 6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 11://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        //					MOT[MOTX].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
                        Goto++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT11！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次GT11！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x1F
                        Goto = 8;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 12: //X轴运动
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ7Suc = 2;                              //电机是否还转
                    MOT[MOTX].PZ5Suc = 2;                              //目标是否生效
                    MOT[MOTX].PZ10Suc = 2;                                //是否到位
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    Goto++;
                }
                else
                {
                    //				MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
                }
                break;
            }
        case 13://判断X轴是否到位,此时Z轴可以上升了,配置Z轴运动状态 位置模式   回0
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0)) || (MOT[MOTX].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01					
                        Goto++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT13！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTX].PZ15Suc = 2;                                //是否到位
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTX].PZ15Suc = 2;                                //是否到位
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 14: //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Goto++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 15://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式
                    {
                        MyHand.StepZTemp = 0;           //Z轴复位
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  300
                        Goto++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Goto = 14;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 16:  //配置电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    //				MyData.Z_RUN_SPD=MyData.Z_RUN_SPD>6000?6000:MyData.Z_RUN_SPD;
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                    Goto++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  
                }
                break;
            }
        case 17: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Goto++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 18: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ12Suc = 1;                       // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Goto++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 19: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)     //0F了 判断 bit6就可以了
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Goto = 22;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTZ;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误GT19！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Goto = 17;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 1;                       // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //		case 20: //6041h.bit12 = 1 等待定位开始
        //		{
        //			if(MOT[MOTZ].SetMotEnSucFlag)
        //			{
        //				MOT[MOTZ].AskMotStaFlag=0;
        //				MOT[MOTZ].PZ12Suc=0;                         // 6041h.bit12 = 1 等待定位开始
        //				MOT[MOTZ].ASKMotState(MotState,0x00,0x01);   //查询状态字6041
        //				Goto++;
        //			}
        //			else
        //			{
        //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,Moto1F);            //电机使能0x6040  0x1F
        //			}
        //			break;
        //		}
        //		case 21://6040h.bit4 = 0 复位定位触发
        //		{
        //			if(MOT[MOTZ].AskMotStaSucFlag)
        //			{
        //				if(MOT[MOTZ].PZ12Suc==1)   //1F 发送成功
        //				{
        //					MOT[MOTZ].SetMotEnFlag=0;
        //					SendCount=0;
        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //					Goto++;
        //				}
        //				else if((MOT[MOTZ].PZ3Suc==1)||((MOT[MOTZ].Sta6041M&0x07)==0x00)) //电机报警  释放
        //				{
        //					Goto_ER=Goto;     //记录错误位置，点击继续时从当前前一个位置工作
        //					Goto=0XFE;         //阻转
        //					WarnMoto=MOTZ;
        //					Ran_Paused = 1;
        //					SoundC=MyFlag.WARNTIME;
        //					WarningFlag=WarningFlag|0x01;
        //					//监控界面2 控件104 显示错误状态 
        //					MyDacai.AnimationPlayFrame(18,19,0);     //X轴错误
        //					MyDacai.SetTextValue(18,2,(uint8_t*)"Z轴错误GT21！");
        //					MyDacai.SetButtonValue(2,157,1);           //暂停键按下
        //					MyDacai.SetScreen(18);//监控状态详情界面			
        //				}
        //				else
        //				{
        //					SendCount++;
        //					if(SendCount>200)//超过200次报警  但不暂停
        //					{
        //						SoundC=MyFlag.WARNTIME;
        //						WarningFlag=WarningFlag|0x01;
        //						//监控界面2 控件104 显示错误状态 
        //						MyDacai.SetTextValue(18,2,(uint8_t*)"发送启动超次GT21！");
        //						MyDacai.SetScreen(18);//监控状态详情界面
        //					}
        //					MOT[MOTZ].SetMotEnFlag=0;
        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,Moto0F);            //电机使能0x6040  0x0F
        //					Goto=18;
        //				}
        //			}
        //			else
        //			{
        //				MOT[MOTZ].ASKMotState(MotState,0x00,0x01);   //查询状态字6041
        //			}
        //			break;
        //		}
        case 22:  //查询状态字6041
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                    MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                    MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    Goto++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, MOT[MOTZ].Sta6041M & 0xEF);
                }
                break;
            }
        case 23://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        Goto++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTZ;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误GT23！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 24:    //XY去要达到的位置
            {//此步骤执行前要先赋值 HandNext
                MyHand.ZhuaAble = 1;   //抓取走位
                if ((MyHand.HandNow == 13 || MyHand.HandNow == 7 || MyHand.HandNow == 0) && (MyHand.HandOld == 19 || MyHand.HandOld == 20 || MyHand.HandOld == 24 || MyHand.HandOld == 25 || MyHand.HandOld == 26 || MyHand.HandOld == 27))
                {
                    MyRanseMsg.Xytest1 = 1;//开始运动
                    Goto = 0xB0;//下一步 
                }
                else
                {
                    MyRanseMsg.Xytest = 1;//开始运动
                    Goto++;//下一步 
                }
                break;
            }
        case 0xB0:
            {
                if (MyRanseMsg.Xytest1 == 0xFF)//XY到位
                {
                    Goto = 26;//下一步 
                }
                break;
            }
        case 25:  //判断XY是否到位
            {
                if (MyRanseMsg.Xytest == 0xFF)  //XY到位
                {
                    Goto++;
                }
                break;
            }
        case 26: //Z轴下降
            {
                MyRanseMsg.Zwok = 1;
                Goto++;
                break;
            }
        case 27:      //判断Z轴是否到位，设置X轴的运动模式
            {
                if (MyRanseMsg.Zwok == 0xFF)     //Z轴到位
                {
                    MOT[MOTX].SetMotModeFlag = 0;
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                    Goto++;
                }
                break;
            }
        case 28:   //查询X电机的配置状态 6061
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 29://X 轴运动模式配置成功然后配置位置
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式
                    {
                        MyHand.StepXTemp = MyRanseMsg.SYS_GANG[MyHand.HandNow].X;//目标坐标
                        MOT[MOTX].SetMotRPulFlag = 0;
                        MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                        Goto++;
                    }
                    else
                    {
                        Goto = 27;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 30:  //配置X轴速度
            {
                if (MOT[MOTX].SetMotRPulSucFlag)
                {
                    //				MyData.X_ZHA_SPD=MyData.X_ZHA_SPD>6000?6000:MyData.X_ZHA_SPD;
                    MOT[MOTX].SetMotSpeedFlag = 0;
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 31:  //X轴电机定位命令准备
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)    //Y轴速度控制成功     
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_ZHA_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 32: //查询定位命令准备是否成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)       //设置0F
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 2;                       // 6041h.bit6 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 33: //X轴定位准备命令OK
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)       // 6041h.bit2 = 1 准备好了
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Goto++;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT33！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        Goto = 31;
                    }
                }
                else
                {
                    MOT[MOTX].PZ12Suc = 1;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 34: //    1F了   6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Goto++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 35://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTX].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                        MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                        MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                                                                              //					MOT[MOTX].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
                        Goto = 37;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT35！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次GT35！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Goto = 32;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //    case 36: //X轴运动
        //		{
        //			if(MOT[MOTX].SetMotEnSucFlag)
        //			{
        //			
        //				Goto++;
        //			}
        //			else
        //			{
        //				MOT[MOTX].SetMotEN(MotoCTL,0x00,MOT[MOTX].Sta6041M&0xEF); 
        //			}
        //      break;
        //		}
        case 37://判断X轴是否到位，到位了就结束了
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0)) || (MOT[MOTX].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        MyHand.HandOld = MyHand.HandNow;//记录当前位置					
                        Goto = 0xFF;
                    }
                    else if ((MOT[MOTX].PZ3Suc == 1) || ((MOT[MOTX].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        Goto_ER = Goto;     //记录错误位置，点击继续时从当前前一个位置工作
                        Goto = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误GT37！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTX].PZ5Suc = 2;                                //是否到位
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTX].PZ5Suc = 2;                                //是否到位
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**去放动作处理
**Z轴到复位位置带动作 XY到放架子位置 Z轴下降带动作
**************************************************/
#define MOVE_SETTLE_MS  0U          //XY到位后Z轴下降前的稳定等待时间(ms)，防止架子晃动
static uint32_t MoveSettleTick = 0;   //XY到位时刻
void RanseMsg::MoveMove(void)
{
    switch (Move)
    {
        case 1:     //查询Z轴编码器的值
            {
                MOT[MOTZ].AskMotStaFlag = 0;
                MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                Move++;
                break;
            }
        case 2:   //判断Z轴编码器的位置点
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].Code < 100)   //认为在复位点上
                    {
                        Move = 35;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01					
                        Move++;                                     //如果在下面就以沥液速度，开始复位
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 3: //查询Z电机位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 4://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式，此时先判断是否需要沥液
                    {
                        if (MyHand.LiYe)   //沥液4个档位,采用带架子速度   速度慢翻倍  此处先提到沥液位置
                        {
                            //						MyData.Z_LYWAIT=MyData.Z_LYWAIT>5000?4000:MyData.Z_LYWAIT;
                            MOT[MOTZ].SetMotRPulFlag = 0;
                            MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_LYWAIT);    // 运动PUL   607A  
                        }
                        else
                        {
                            MOT[MOTZ].SetMotRPulFlag = 0;
                            MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A     复位到原点
                        }
                        Move++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move = 3;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 5:  //配置Z电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    if (MyHand.LiYe)   //沥液4个档位,采用带架子速度   速度慢翻倍  此处先提到沥液位置
                    {
                        MOT[MOTZ].SetMotSpeedFlag = 0;
                        MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_SLW_SPD / MyHand.LiYe);    // 电机运动速度 6081
                    }
                    else  //不沥液就正常空架速度即可
                    {
                        MOT[MOTZ].SetMotSpeedFlag = 0;
                        MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                    }
                    Move++;
                }
                else
                {
                    if (MyHand.LiYe)   //沥液5个档位,采用带架子速度   速度慢翻倍  此处先提到沥液位置
                    {
                        //					MyData.Z_LYWAIT=MyData.Z_LYWAIT>5000?4000:MyData.Z_LYWAIT;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_LYWAIT);    // 运动PUL   607A  
                    }
                    else
                    {
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A     复位到原点
                    }
                }
                break;
            }
        case 6: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Move++;
                }
                else
                {
                    if (MyHand.LiYe)   //沥液5个档位,采用带架子速度   速度慢翻倍  此处先提到甩片位置
                    {
                        MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_SLW_SPD / MyHand.LiYe);    // 电机运动速度 6081
                    }
                    else  //不沥液就正常空架速度即可
                    {
                        MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                    }
                }
                break;
            }
        case 7: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 8: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)    //0F 判断bit2
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Move++;
                    }
                    else if (MOT[MOTZ].PZ7Suc == 1) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV8！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Move = 6;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 2;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 9: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit2 = 1 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 10://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        //					MOT[MOTZ].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                        MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                        MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                        Move = 12;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV10！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送指令超次MV10！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x5F
                        Move = 7;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //		case 11:  //查询状态字6041
        //		{
        //			if(MOT[MOTZ].SetMotEnSucFlag)
        //			{
        //		
        //				Move++;		
        //			}	
        //			else
        //			{
        //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //			}	
        //			break;
        //		}
        case 12://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        //读取下编码器的值，如果编码器到位了，那就OK
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV12！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                                //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 13:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    //先判断是否有沥液
                    if (MyHand.LiYe)
                    {
                        MyHand.LiYe = 0;
                        Move = 1;
                    }
                    else  //没有沥液就应该在复位点了
                    {
                        //MOT[MOTZ].Code=MOT[MOTZ].Code>50000?0:MOT[MOTZ].Code;
                        if (MOT[MOTZ].Code < 100)   //在上面
                        {
                            if (MyHand.ShuaiYe)   //有甩片  最多甩动5次   先位置模式
                            {
                                MOT[MOTZ].SetMotModeFlag = 0;
                                MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                                Move++;
                            }
                            else
                            {
                                Move = 35;//直接XY运动
                            }
                        }
                        else
                        {
                            Move = 1;
                        }
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 14: //查询Z电机位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 15://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式，绝对位置，去甩片位置
                    {
                        //					MyData.Z_SPPO=MyData.Z_SPPO>6000?6000:MyData.Z_SPPO;
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_SPPO);    // 运动PUL   607A  
                        Move++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move = 14;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 16:  //配置Z电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                    Move++;
                }
                else
                {
                    //				MyData.Z_SPPO=MyData.Z_SPPO>6000?6000:MyData.Z_SPPO;
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_SPPO);    // 运动PUL   607A   
                }
                break;
            }
        case 17: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                }
                break;
            }
        case 18: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 2;                          // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 19: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV19！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Move = 17;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 1;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 20: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 21://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        //					MOT[MOTZ].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                        MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                        MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                        Move = 23;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV21！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次MV21！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Move = 18;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //		case 22:  //查询状态字6041
        //		{
        //			if(MOT[MOTZ].SetMotEnSucFlag)
        //			{
        //			
        //				Move++;		
        //			}	
        //			else
        //			{
        //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //			}	
        //			break;
        //		}
        case 23://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV23！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 24: //查询Z电机位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 25://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式，绝对位置，去甩片位置
                    {
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A  
                        Move++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move = 24;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 26:  //配置Z电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, 0);    // 运动PUL   607A   
                }
                break;
            }
        case 27: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_RUN_SPD);              // 电机运动速度 6081
                }
                break;
            }
        case 28: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 2;                          // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 29: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV29！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Move = 27;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 2;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 30: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 31://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                        MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                        MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                                                                              //					MOT[MOTZ].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 

                        Move = 33;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV31！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次MV31！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Move = 28;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        //		case 32:  //查询状态字6041
        //		{
        //			if(MOT[MOTZ].SetMotEnSucFlag)
        //			{
        //				
        //        Move++;		
        //			}	
        //			else
        //			{
        //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
        //			}	
        //			break;
        //		}
        case 33://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        //读取下编码器的值，如果编码器到位了，那就OK
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV33！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 34:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].Code < 100)   //在上面
                    {
                        MyHand.ShuaiYe--;    //甩片次数减1
                        if (MyHand.ShuaiYe)   //有甩片  最多甩动5次   先位置模式
                        {
                            MOT[MOTZ].SetMotModeFlag = 0;
                            MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                            Move = 14;
                        }
                        else
                        {
                            Move++;           //开始运行XY定位了
                        }
                    }
                    else
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   0
                        Move = 24;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 35: //XY运动去放 
            {
                MyHand.ZhuaAble = 0;//缸位
                if ((MyHand.HandNext == 13 || MyHand.HandNext == 7 || MyHand.HandNext == 0) && (MyHand.HandNow == 19 || MyHand.HandNow == 20 || MyHand.HandNow == 24 || MyHand.HandNow == 25 || MyHand.HandNow == 26 || MyHand.HandNow == 27))
                {
                    MyRanseMsg.Xytest1 = 1;//开始运动
                    Move = 0xA0;//下一步 
                }
                else
                {
                    MyRanseMsg.Xytest = 1;//开始运动
                    Move++;//下一步 
                }
                break;
            }
        case 0xA0:
            {
                if (MyRanseMsg.Xytest1 == 0xFF)//XY到位
                {
                    MoveSettleTick = HAL_GetTick();//记录XY到位时刻
                    Move = 37;//下一步 
                }
                break;
            }
        case 36: //XY到位，Z轴开始放
            {
                if (MyRanseMsg.Xytest == 0xFF)//XY到位
                {
                    MoveSettleTick = HAL_GetTick();//记录XY到位时刻
                    Move++;//下一步
                }
                break;
            }
        case 37:   //XY到位以后要静止一段时间，防止架子晃动厉害
            {
                if ((uint32_t)(HAL_GetTick() - MoveSettleTick) >= MOVE_SETTLE_MS)
                {
                    MyProgRun[MyHand.RunName].nowDelay = MyProgRun[MyHand.RunName].runStep[0].Time;//开始新步骤的倒计时
                                                                                                   //此处加ARS智能染色，第一步前提是智能染色，且打开试剂提醒
                    if ((MyFlag.RanseMODE) && (MyFlag.REAWARN != 0))
                    {
                        if (MyFlag.DayCnt == 2)       //片数提醒
                        {
                            //循环10个位置看看有没有需要智能加时间的缸
                            for (uint8_t i = 0; i < 10; i++)
                            {
                                if ((MyFlag.ARS_GangNum[i] >= 1) && (MyFlag.ARS_GangNum[i] <= 36))     //有缸位号的
                                {
                                    //判断试剂名是否相同
                                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyFlag.ARS_GangNum[i] - 1].Name, (char*)MyRanseMsg.MyGang.GangData[MyHand.HandNext].Name))
                                    {
                                        //判断使用的片数是否大于设定的片数；间隔为0时跳过，防止除0
                                        if ((MyFlag.ARS_GEvery[i] != 0) && (MyRanseMsg.MyGang.GangData[MyHand.HandNext].NowUseP > (MyFlag.ARS_GAfterp[i] * 10)))   //界面设定单位为架，每架10片
                                        {
                                            MyProgRun[MyHand.RunName].nowDelay += ((MyRanseMsg.MyGang.GangData[MyHand.HandNext].NowUseP - (MyFlag.ARS_GAfterp[i] * 10)) / (MyFlag.ARS_GEvery[i] * 10)) * \
                                                          MyFlag.ARS_GTimAdd[i];
                                            MyProgRun[MyHand.RunName].timeAll += ((MyRanseMsg.MyGang.GangData[MyHand.HandNext].NowUseP - (MyFlag.ARS_GAfterp[i] * 10)) / (MyFlag.ARS_GEvery[i] * 10)) * \
                                                          MyFlag.ARS_GTimAdd[i];
                                        }
                                    }
                                }
                            }
                        }
                        else if (MyFlag.DayCnt == 1)    //天数提醒
                        {
                            //循环10个位置看看有没有需要智能加时间的缸
                            for (uint8_t i = 0; i < 10; i++)
                            {
                                if ((MyFlag.ARS_GangNum[i] >= 1) && (MyFlag.ARS_GangNum[i] <= 36))     //有缸位号的
                                {
                                    //判断试剂名是否相同
                                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyFlag.ARS_GangNum[i] - 1].Name, (char*)MyRanseMsg.MyGang.GangData[MyHand.HandNext].Name))
                                    {
                                        //判断使用的天数是否大于设定的天数（按每年360天、每月30天近似，含年份以支持跨年）
                                        int32_t Nowday = (int32_t)D_Year * 360 + D_Month * 30 + D_Day;        //当前天数
                                        int32_t LastDay = (int32_t)MyRanseMsg.MyGang.GangData[MyHand.HandNext].Date[0] * 360 +
                                                          MyRanseMsg.MyGang.GangData[MyHand.HandNext].Date[1] * 30 +
                                                          MyRanseMsg.MyGang.GangData[MyHand.HandNext].Date[2];  //试剂更换的时候的时间
                                        int32_t DaySub = Nowday - LastDay;          //试剂更换时间的差值，时钟异常为负时不加时间
                                        if ((MyFlag.ARS_GEvery[i] != 0) && (DaySub > (int32_t)MyFlag.ARS_GAfterp[i]))
                                        {
                                            MyProgRun[MyHand.RunName].nowDelay += ((DaySub - MyFlag.ARS_GAfterp[i]) / MyFlag.ARS_GEvery[i]) * \
                                                          MyFlag.ARS_GTimAdd[i];
                                            MyProgRun[MyHand.RunName].timeAll += ((DaySub - MyFlag.ARS_GAfterp[i]) / MyFlag.ARS_GEvery[i]) * \
                                                          MyFlag.ARS_GTimAdd[i];
                                        }
                                    }
                                }
                            }
                        }
                    }
                    Move++;//下一步
                }
                break;
            }
        case 38://设定电机运动模式
            {
                MOT[MOTZ].SetMotModeFlag = 0;
                MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                Move++;
                break;
            }
        case 39: //查询位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 40://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式
                    {
                        MyHand.StepZTemp = (MyRanseMsg.SYS_GANG[MyHand.HandNext].Z > 7000) ? 7000 : (MyHand.StepZTemp = MyRanseMsg.SYS_GANG[MyHand.HandNext].Z);        //Z轴下降值;        //Z轴下降值
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  300
                        Move++;
                    }
                    else
                    {
                        Move = 38;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 41:  //配置电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    //				MyData.Z_SLW_SPD=MyData.Z_SLW_SPD>500?500:MyData.Z_SLW_SPD;   //去放得用带架速度
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_JB_SPD);         // 电机运动速度 6081
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyHand.StepZTemp);    // 运动PUL   607A  
                }
                break;
            }
        case 42: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_JB_SPD);    // 电机运动速度 6081
                }
                break;
            }
        case 43: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 2;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 44: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV44！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Move = 42;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 2;                       // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 45: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 0;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 46://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        //					MOT[MOTZ].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV46！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次MV46！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Move = 43;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 47:  //查询状态字6041
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                    MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                    MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    Move++;
                }
                else
                {
                    //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                }
                break;
            }
        case 48://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        //读取下编码器的值，如果编码器到位了，那就OK
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV48！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 49:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].Code + 50 > MyRanseMsg.SYS_GANG[MyHand.HandNext].Z) && (MyRanseMsg.SYS_GANG[MyHand.HandNext].Z + 50 > MOT[MOTZ].Code))   //在下面
                    {
                        //判断是否有搅拌动作，0 1 2 3 4 四个动作
                        if (MyHand.JiaoBan)   //有无搅拌动作，没有就放下结束了，有则连续动作几下,依靠带架子速度来回运动
                        {
                            MyHand.JiaoBan--;
                            MOT[MOTZ].SetMotModeFlag = 0;
                            MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                            Move++;                                 //读取下编码器的值重新开始下降
                        }
                        else
                        {
                            MyHand.HandOld = MyHand.HandNext;//记录当前位置
                            Move = 0xFF;
                        }
                    }
                    else
                    {
                        Move = 38;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        case 50: //查询Z电机位置模式是否切换成功 6061
            {
                if (MOT[MOTZ].SetMotModeSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 51://配置电机运动参数
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].RunModBac == 1)   //位置模式，绝对位置，去搅拌位置
                    {
                        //					MyData.Z_JBPO=MyData.Z_JBPO>5000?4000:MyData.Z_JBPO;
                        MOT[MOTZ].SetMotRPulFlag = 0;
                        MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_JBPO);    // 运动PUL   607A  
                        Move++;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move = 50;
                    }
                }
                else
                {
                    MOT[MOTZ].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTZ].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 52:  //配置Z电机运动速度6081
            {
                if (MOT[MOTZ].SetMotRPulSucFlag)   //位置配置成功
                {
                    MOT[MOTZ].SetMotSpeedFlag = 0;
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_JB_SPD);              // 电机运动速度 6081
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotRPul(RunPUL, 0x00, MyData.Z_JBPO);    // 运动PUL   607A    
                }
                break;
            }
        case 53: //定位命令准备
            {
                if (MOT[MOTZ].SetMotSpeedSucFlag)
                {
                    MOT[MOTZ].SetMotEnFlag = 0;
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotSpeed(RunMaxS, 0x00, MyData.Z_SLW_SPD);              // 电机运动速度 6081
                }
                break;
            }
        case 54: //查询定位命令准备是否成功
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 2;                          // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 55: //定位命令触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)
                    {
                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV55！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].SetMotSpeedSucFlag = 1;
                        Move = 53;
                    }
                }
                else
                {
                    MOT[MOTZ].PZ2Suc = 1;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 56: //6041h.bit12 = 1 等待定位开始
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ2Suc = 2;                         // 6041h.bit12 = 1 等待定位开始
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Move++;
                }
                else
                {
                    MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 57://6040h.bit4 = 0 复位定位触发
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (MOT[MOTZ].PZ2Suc == 1)   //1F 发送成功
                    {
                        //					MOT[MOTZ].SetMotEnFlag=0;
                        SendCount = 0;
                        //					MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV57！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次MV57！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }

                        MOT[MOTZ].SetMotEnFlag = 0;
                        MOT[MOTZ].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Move = 54;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 58:  //查询状态字6041
            {
                if (MOT[MOTZ].SetMotEnSucFlag)
                {
                    MOT[MOTZ].AskMotStaFlag = 0;
                    MOT[MOTZ].PZ10Suc = 2;                              //是否到位
                    MOT[MOTZ].PZ7Suc = 2;                              //是否警报
                    MOT[MOTZ].PZ5Suc = 2;                                //电机是否还转
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    Move++;
                }
                else
                {
                    //				MOT[MOTZ].SetMotEN(MotoCTL,0x00,MOT[MOTZ].Sta6041M&0xEF); 
                }
                break;
            }
        case 59://判断是否到位
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if (((MOT[MOTZ].PZ10Suc == 1) && (MOT[MOTZ].PZ7Suc == 0)) || (MOT[MOTZ].PZ5Suc == 1))  //6041h.bit10 = 1 && 6041h.bit12 = 0||6041.bit15 = 1 目标位置到达，定位完成
                    {
                        //读取下编码器的值，如果编码器到位了，那就OK
                        MOT[MOTZ].AskMotStaFlag = 0;
                        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                        Move++;
                    }
                    else if ((MOT[MOTZ].PZ3Suc == 1) || ((MOT[MOTZ].Sta6041M & 0x07) == 0x00)) //电机报警  释放
                    {
                        UpDown_ER = Move;     //记录错误位置，点击继续时从当前前一个位置工作
                        Move = 0XFE;         //阻转
                        WarnMoto = MOTZ;//记录故障电机
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 19, 0);     //Z轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Z轴错误MV59！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                        MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                        MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTZ].PZ10Suc = 2;                              //电机是否还转
                    MOT[MOTZ].PZ5Suc = 2;                                //是否到位
                    MOT[MOTZ].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 60:
            {
                if (MOT[MOTZ].AskMotStaSucFlag)
                {
                    if ((MOT[MOTZ].Code + 50 > MyData.Z_JBPO) && (MyData.Z_JBPO + 50 > MOT[MOTZ].Code))   //在搅拌位置
                    {
                        Move = 38;
                    }
                    else
                    {
                        MOT[MOTZ].SetMotModeFlag = 0;
                        MOT[MOTZ].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01	
                        Move = 50;
                    }
                }
                else
                {
                    MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);   //查询编码器的值
                }
                break;
            }
        default: break;
    }
}
/**************************************************
**XY定位函数   走绝对位置
*1--设置X轴运动模式             6060   01     位置模式
*2--查询X轴电机配置模式         6061
*3--设置Y轴运动模式             6060   01     位置模式
*穿插配置XY锁轴使能             6040   07     锁轴使能
*4--查询Y轴运动配置模式         6061
*5--配置X轴运动位置             607A 
*6--配置X轴运动速度             6081
*7--配置Y轴运动位置             607A
*8--配置Y轴运动速度             6081
*9--设置X轴运动启动             6040   0F
*10-查询配置状态                6041
*11-设置Y轴运动启动             6040   0F
*12-查询配置状态                6041
**************************************************/
uint8_t X_Code_CNT;              //问两遍X轴编码器
void RanseMsg::TestXY(void)
{
    switch (Xytest)
    {
        case 1:     //设置X轴的位置模式
            {
                if (Zrst == 0xFF || Zrst == 0)
                {
                    MOT[MOTX].SetMotModeFlag = 0;
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                    Xytest++;
                }
                break;
            }
        case 2:   //查询X电机的配置状态 6061
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 3:  //X 轴运动模式配置成功，就再配置Y轴运动模式
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式
                    {
                        MOT[MOTY].SetMotModeFlag = 0;
                        MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                        Xytest++;
                    }
                    else
                    {
                        Xytest = 1;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 4: //查询Y轴的运动模式
            {
                if (MOT[MOTY].SetMotModeSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 0xA0://配置完毕Y电机运动模式    X轴电机使能锁机   6040  07
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].RunModBac == 1)   //位置模式
                    {
                        MOT[MOTX].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Xytest = 0xA1;
                    }
                    else
                    {
                        Xytest = 3;
                    }
                }
                else
                {
                    MOT[MOTY].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 0xA1:    //X轴电机使能完毕后   Y轴电机使能锁机
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTY].SetMotEnFlag = 0;                           //电机状态使能锁机
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                    Xytest = 5;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 5: //判断Y轴的位置模式，
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        MyHand.StepXTemp = (MyRanseMsg.SYS_GANG[MyHand.HandNow].X > MyData.X_ZHA_DIS) ? (MyRanseMsg.SYS_GANG[MyHand.HandNow].X - MyData.X_ZHA_DIS) : 0;   //目标坐标	 
                    }
                    else
                    {
                        MyHand.StepXTemp = MyRanseMsg.SYS_GANG[MyHand.HandNext].X;
                    }
                    MOT[MOTX].SetMotRPulFlag = 0;
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 6:  //发送X轴位置成功后，再发送X轴的运动速度
            {
                if (MOT[MOTX].SetMotRPulSucFlag)   //位置配置成功
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
//                        MyData.X_EMPTY_SPD = MyData.X_EMPTY_SPD > 6000 ? 6000 : MyData.X_EMPTY_SPD;
                        MOT[MOTX].SetMotSpeedFlag = 0;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.X_OCC_SPD = MyData.X_OCC_SPD > 6000 ? 6000 : MyData.X_OCC_SPD;
                        MOT[MOTX].SetMotSpeedFlag = 0;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                    }
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 7: //X轴电机速度配置好了，再配置Y轴的pul
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子
                    {
                        MyHand.StepYTemp = MyRanseMsg.SYS_GANG[MyHand.HandNow].Y;   //目标坐标	 
                    }
                    else
                    {
                        MyHand.StepYTemp = MyRanseMsg.SYS_GANG[MyHand.HandNext].Y;
                    }
                    MOT[MOTY].SetMotRPulFlag = 0;
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, MyHand.StepYTemp);    // 运动PUL   607A    MyHand.StepYTemp
                    Xytest++;
                }
                else
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
//                        MyData.X_EMPTY_SPD = MyData.X_EMPTY_SPD > 6000 ? 6000 : MyData.X_EMPTY_SPD;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.X_OCC_SPD = MyData.X_OCC_SPD > 6000 ? 6000 : MyData.X_OCC_SPD;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                    }
                }
                break;
            }
        case 8://Y轴位置配置成功，然后配置运动速度
            {
                if (MOT[MOTY].SetMotRPulSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        // MyData.Y_EMPTY_SPD = MyData.Y_EMPTY_SPD > 6000 ? 6000 : MyData.Y_EMPTY_SPD;
                        MOT[MOTY].SetMotSpeedFlag = 0;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.Y_OCC_SPD = MyData.Y_OCC_SPD > 6000 ? 6000 : MyData.Y_OCC_SPD;
                        MOT[MOTY].SetMotSpeedFlag = 0;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                    }
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, MyHand.StepYTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 9:  //X轴电机定位命令准备
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)    //Y轴速度控制成功     
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Xytest++;
                }
                else
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        // MyData.Y_EMPTY_SPD = MyData.Y_EMPTY_SPD > 6000 ? 6000 : MyData.Y_EMPTY_SPD;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.Y_OCC_SPD = MyData.Y_OCC_SPD > 6000 ? 6000 : MyData.Y_OCC_SPD;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                    }
                }
                break;
            }
        case 10: //查询定位命令准备是否成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                       // 6041h.bit2 = 0 驱动运行状态
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 11: //X轴定位准备命令OK，接着Y轴定位命令准备
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Xytest++;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY11！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        Xytest = 1;
                    }
                }
                else
                {
                    MOT[MOTX].PZ2Suc = 1;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 12:  //查询Y轴定位命令准备是否成功
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                       // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 13: //成功就启动X轴定位命令
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)
                    {
                        //判断目标缸位，决定是顺序还是并行
                        uint8_t targetGang = MyHand.ZhuaAble ? MyHand.HandNow : MyHand.HandNext;
                        
                        //18、19号缸(缸位17、18)：先Y后X，此处只能触发Y轴，X轴等Y到位后再触发
                        if ((targetGang == 17) || (targetGang == 18))
                        {
                            MOT[MOTY].SetMotEnFlag = 0;
                            MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);        //Y轴先启动 0x6040  0x1F
                            Xytest = 0x61;  //跳转到先Y后X流程
                        }
                        else
                        {
                            MOT[MOTX].SetMotEnFlag = 0;
                            MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);        //电机使能0x6040  0x1F
                            if (targetGang == 0)  //1号缸(转运车)：先X后Y
                            {
                                Xytest++;  //进入case 14
                            }
                            else  //其他缸位并行移动
                            {
                                Xytest = 0x50;
                            }
                        }
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest = 0XFE;         //阻转
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 23, 0);     //Y轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY13！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTY].AskMotStaSucFlag = 1;
                        Xytest = 11;
                    }
                }
                else
                {
                    MOT[MOTY].PZ2Suc = 1;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 14: //6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 1 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 15://6040h.bit2 = 0 X轴定位触发（先走X轴）
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        SendCount = 0;
                        Xytest++;  //进入case 16等待X轴到位
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY15！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警   但不暂停
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY15！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        else
                        {
                            MOT[MOTX].SetMotEnFlag = 0;
                            MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                            Xytest = 10;
                        }
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 16: //等待X轴到位
            {
                MOT[MOTX].AskMotStaFlag = 0;
                MOT[MOTX].PZ10Suc = 2;                              //电机是否还转
                MOT[MOTX].PZ7Suc = 2;                                //是否到位
                MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                Xytest++;
                break;
            }
        case 17: //判断X轴是否到位
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0))  //X轴到位
                    {
                        //X轴到位，开始启动Y轴
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);  //Y轴启动
                        Xytest++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //X轴报警
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 21, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY17！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else  //X轴还在运动，继续查询
                    {
                        MOT[MOTX].PZ10Suc = 2;
                        MOT[MOTX].PZ7Suc = 2;
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;
                    MOT[MOTX].PZ7Suc = 2;
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        case 18: //Y轴启动后等待确认
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);
                }
                break;
            }
        case 19://Y轴定位触发确认
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //Y轴启动成功
                    {
                        SendCount = 0;
                        Xytest++;  //进入case 20等待Y轴到位
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //Y轴报警
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 23, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY19！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY19！");
                            MyDacai.SetScreen(18);
                        }
                        else
                        {
                            MOT[MOTY].SetMotEnFlag = 0;
                            MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);
                            Xytest = 12;
                        }
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                }
                break;
            }
        case 20://等待Y轴到位
            {
                MOT[MOTY].AskMotStaFlag = 0;
                MOT[MOTY].PZ10Suc = 2;                              //电机是否还转
                MOT[MOTY].PZ7Suc = 2;                                //是否到位
                MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                Xytest++;
                break;
            }
        case 21://判断Y轴是否到位
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTY].PZ7Suc == 0))  //Y轴到位，完成
                    {
                        Xytest = 0xFF;  //XY轴都到位，完成
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //Y轴报警
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 23, 0);     //Y轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY21！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面
                    }
                    else  //Y轴还在运动，继续查询
                    {
                        MOT[MOTY].PZ10Suc = 2;
                        MOT[MOTY].PZ7Suc = 2;
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTY].PZ10Suc = 2;
                    MOT[MOTY].PZ7Suc = 2;
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        //============= 并行移动流程（其他缸位）=============
        case 0x50: //X轴已启动，同时启动Y轴（并行）
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);
                }
                break;
            }
        case 0x51: //X轴启动确认，同时启动Y轴
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //X轴启动成功，立即启动Y轴
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);  //Y轴同时启动
                        SendCount = 0;
                        Xytest++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 21, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY51！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY51！");
                            MyDacai.SetScreen(18);
                        }
                        else
                        {
                            MOT[MOTX].SetMotEnFlag = 0;
                            MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);
                            Xytest = 10;
                        }
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);
                }
                break;
            }
        case 0x52: //Y轴启动确认
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);
                }
                break;
            }
        case 0x53: //Y轴启动触发
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)
                    {
                        //XY都启动了，开始查询X轴是否到位
                        MOT[MOTX].AskMotStaFlag = 0;
                        MOT[MOTX].PZ10Suc = 2;
                        MOT[MOTX].PZ7Suc = 2;
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                        Xytest++;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 23, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY53！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY53！");
                            MyDacai.SetScreen(18);
                        }
                        else
                        {
                            MOT[MOTY].SetMotEnFlag = 0;
                            MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);
                            Xytest = 12;
                        }
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                }
                break;
            }
        case 0x54: //判断X轴是否到位（并行模式）
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0))  //X轴到位
                    {
                        //X轴到位，查询Y轴
                        MOT[MOTY].AskMotStaFlag = 0;
                        MOT[MOTY].PZ10Suc = 2;
                        MOT[MOTY].PZ7Suc = 2;
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                        Xytest++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 21, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY54！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;
                        MOT[MOTX].PZ7Suc = 2;
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;
                    MOT[MOTX].PZ7Suc = 2;
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        case 0x55: //判断Y轴是否到位（并行模式）
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTY].PZ7Suc == 0))  //Y轴也到位
                    {
                        Xytest = 0xFF;  //XY都到位，完成
                    }
                    else if (MOT[MOTY].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 23, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY55！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        MOT[MOTY].PZ10Suc = 2;
                        MOT[MOTY].PZ7Suc = 2;
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTY].PZ10Suc = 2;
                    MOT[MOTY].PZ7Suc = 2;
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        //============= 先Y后X移动流程（18、19号缸）=============
        case 0x61: //Y轴启动确认（case 13 已触发Y轴）
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                    Xytest++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);
                }
                break;
            }
        case 0x62: //等待Y轴启动成功
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //Y轴启动成功
                    {
                        SendCount = 0;
                        Xytest++;  //进入等待Y轴到位
                    }
                    else if (MOT[MOTY].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 23, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY62！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY62！");
                            MyDacai.SetScreen(18);
                        }
                        else
                        {
                            MOT[MOTY].SetMotEnFlag = 0;
                            MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);
                            Xytest = 12;
                        }
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);
                }
                break;
            }
        case 0x63: //等待Y轴到位
            {
                MOT[MOTY].AskMotStaFlag = 0;
                MOT[MOTY].PZ10Suc = 2;
                MOT[MOTY].PZ7Suc = 2;
                MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                Xytest++;
                break;
            }
        case 0x64: //判断Y轴是否到位
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTY].PZ7Suc == 0))  //Y轴到位
                    {
                        //Y轴到位，现在启动X轴
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);  //X轴启动
                        Xytest++;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 23, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误XY64！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else  //Y轴还在运动，继续查询
                    {
                        MOT[MOTY].PZ10Suc = 2;
                        MOT[MOTY].PZ7Suc = 2;
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTY].PZ10Suc = 2;
                    MOT[MOTY].PZ7Suc = 2;
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        case 0x65: //X轴启动后等待确认
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);
                    Xytest++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);
                }
                break;
            }
        case 0x66: //X轴定位触发确认
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //X轴启动成功
                    {
                        SendCount = 0;
                        Xytest++;  //进入等待X轴到位
                    }
                    else if (MOT[MOTX].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 21, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY66！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)
                        {
                            SendCount = 0;
                            Xytest = 1;
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次XY66！");
                            MyDacai.SetScreen(18);
                        }
                        else
                        {
                            MOT[MOTX].SetMotEnFlag = 0;
                            MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);
                            Xytest = 10;
                        }
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);
                }
                break;
            }
        case 0x67: //等待X轴到位
            {
                MOT[MOTX].AskMotStaFlag = 0;
                MOT[MOTX].PZ10Suc = 2;
                MOT[MOTX].PZ7Suc = 2;
                MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                Xytest++;
                break;
            }
        case 0x68: //判断X轴是否到位
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0))  //X轴到位，完成
                    {
                        Xytest = 0xFF;  //XY都到位，完成
                    }
                    else if (MOT[MOTX].PZ7Suc == 1)
                    {
                        Xytest = 0XFE;
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        MyDacai.AnimationPlayFrame(18, 21, 0);
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误XY68！");
                        MyDacai.SetButtonValue(2, 157, 1);
                        MyDacai.SetScreen(18);
                    }
                    else  //X轴还在运动，继续查询
                    {
                        MOT[MOTX].PZ10Suc = 2;
                        MOT[MOTX].PZ7Suc = 2;
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;
                    MOT[MOTX].PZ7Suc = 2;
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);
                }
                break;
            }
        default: break;
    }
}

/**************************************************
**XY1定位函数   走绝对位置
**************************************************/
uint8_t X_Code_CNT1;              //问两遍X轴编码器
void RanseMsg::TestXY1(void)
{
    switch (Xytest1)
    {
        case 1:     //设置X轴的位置模式
            {
                MOT[MOTX].SetMotModeFlag = 0;
                MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                Xytest1++;
                break;
            }
        case 2:   //查询电机的配置状态 6061
            {
                if (MOT[MOTX].SetMotModeSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Xytest1 = 0xA0;
                }
                else
                {
                    MOT[MOTX].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 0xA0://X轴电机使能锁机   6040  07
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].RunModBac == 1)   //位置模式
                    {
                        MOT[MOTX].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Xytest1 = 3;
                    }
                    else
                    {
                        Xytest1 = 1;
                    }
                }
                else
                {
                    MOT[MOTX].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTX].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 3:  //X 轴运动模式配置成功，就再配置X轴运动距离
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        MyHand.StepXTemp = (MyRanseMsg.SYS_GANG[MyHand.HandNow].X > MyData.X_ZHA_DIS) ? (MyRanseMsg.SYS_GANG[MyHand.HandNow].X - MyData.X_ZHA_DIS) : 0;   //目标坐标	 
                    }
                    else
                    {
                        MyHand.StepXTemp = MyRanseMsg.SYS_GANG[MyHand.HandNext].X;
                    }
                    MOT[MOTX].SetMotRPulFlag = 0;
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                    Xytest1++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 4:  //发送X轴位置成功后，再发送X轴的运动速度
            {
                if (MOT[MOTX].SetMotRPulSucFlag)   //位置配置成功
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
//                        MyData.X_EMPTY_SPD = MyData.X_EMPTY_SPD > 6000 ? 6000 : MyData.X_EMPTY_SPD;
                        MOT[MOTX].SetMotSpeedFlag = 0;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.X_OCC_SPD = MyData.X_OCC_SPD > 6000 ? 6000 : MyData.X_OCC_SPD;
                        MOT[MOTX].SetMotSpeedFlag = 0;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                    }
                    Xytest1++;
                }
                else
                {
                    MOT[MOTX].SetMotRPul(RunPUL, 0x00, MyHand.StepXTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 5: //X轴电机速度配置好了，配置X轴准备命令
            {
                if (MOT[MOTX].SetMotSpeedSucFlag)
                {
                    MOT[MOTX].SetMotEnFlag = 0;
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Xytest1++;
                }
                else
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
//                        MyData.X_EMPTY_SPD = MyData.X_EMPTY_SPD > 6000 ? 6000 : MyData.X_EMPTY_SPD;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.X_OCC_SPD = MyData.X_OCC_SPD > 6000 ? 6000 : MyData.X_OCC_SPD;
                        MOT[MOTX].SetMotSpeed(RunMaxS, 0x00, MyData.X_OCC_SPD);    // 电机运动速度 6081
                    }
                }
                break;
            }
        case 6: //查询定位命令准备是否成功
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest1++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 7: //X轴定位准备命令OK，接着X轴启动命令
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)
                    {
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Xytest1++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误1XY7！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].SetMotSpeedSucFlag = 1;
                        Xytest1 = 5;
                    }
                }
                else
                {
                    MOT[MOTX].PZ12Suc = 1;                         // 6041h.bit12 = 0 定位命令准备
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 8: //6041h.bit2= 1 等待定位开始
            {
                if (MOT[MOTX].SetMotEnSucFlag)
                {
                    MOT[MOTX].AskMotStaFlag = 0;
                    MOT[MOTX].PZ2Suc = 0;                         // 6041h.bit2 = 1 等待定位开始
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest1++;
                }
                else
                {
                    MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 9://6040h.bit2= 0 复位定位触发
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if (MOT[MOTX].PZ2Suc == 1)   //1F 发送成功
                    {
                        SendCount = 0;
                        Xytest1++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误1XY9！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警  但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次1XY9！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTX].SetMotEnFlag = 0;
                        MOT[MOTX].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Xytest1 = 6;
                    }
                }
                else
                {
                    MOT[MOTX].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 10: //X轴运动OK，查询X轴运动状态
            {
                MOT[MOTX].AskMotStaFlag = 0;
                MOT[MOTX].PZ10Suc = 2;                              //电机目标到达
                MOT[MOTX].PZ7Suc = 2;                                //电机报警
                MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                Xytest1++;
                break;
            }
        case 11://判断X轴是否到位，就再配置Y轴运动模式
            {
                if (MOT[MOTX].AskMotStaSucFlag)
                {
                    if ((MOT[MOTX].PZ10Suc == 1) && (MOT[MOTX].PZ7Suc == 0))  //6041h.bit10 = 1 && 6041h.bit7 = 0
                    {
                        MOT[MOTY].SetMotModeFlag = 0;
                        MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);    //运动模式 6060   01
                        Xytest1++;
                    }
                    else if (MOT[MOTX].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTX;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 21, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"X轴错误1XY11！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTX].PZ10Suc = 2;                              //电机目标到达
                        MOT[MOTX].PZ7Suc = 2;                                //电机报警
                        MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTX].PZ10Suc = 2;                              //电机目标到达
                    MOT[MOTX].PZ7Suc = 2;                                //电机报警
                    MOT[MOTX].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        case 12: //查询Y轴的运动模式
            {
                if (MOT[MOTY].SetMotModeSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                    Xytest1 = 0xB0;
                }
                else
                {
                    MOT[MOTY].SetMotMod(RunMode, 0x00, LocaM);    // 运动模式 6060   01
                }
                break;
            }
        case 0xB0://Y轴电机使能锁机   6040  07
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].RunModBac == 1)   //位置模式
                    {
                        MOT[MOTY].SetMotEnFlag = 0;                           //电机状态使能锁机
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                        Xytest1 = 13;
                    }
                    else
                    {
                        Xytest1 = 11;
                    }
                }
                else
                {
                    MOT[MOTY].RunModBac = 0;                       //运动状态未定义
                    MOT[MOTY].ASKMotState(RunModeB, 0x00, 0x01);   //查询状态
                }
                break;
            }
        case 13: //判断Y轴的位置模式，再配置Y轴运动距离
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子
                    {
                        MyHand.StepYTemp = MyRanseMsg.SYS_GANG[MyHand.HandNow].Y;   //目标坐标	 
                    }
                    else
                    {
                        MyHand.StepYTemp = MyRanseMsg.SYS_GANG[MyHand.HandNext].Y;
                    }
                    MOT[MOTY].SetMotRPulFlag = 0;
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, MyHand.StepYTemp);    // 运动PUL   607A    MyHand.StepYTemp
                    Xytest1++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto7);            //电机使能0x6040  0x07
                }
                break;
            }
        case 14://Y轴位置配置成功，然后配置运动速度
            {
                if (MOT[MOTY].SetMotRPulSucFlag)
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        // MyData.Y_EMPTY_SPD = MyData.Y_EMPTY_SPD > 6000 ? 6000 : MyData.Y_EMPTY_SPD;
                        MOT[MOTY].SetMotSpeedFlag = 0;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.Y_OCC_SPD = MyData.Y_OCC_SPD > 6000 ? 6000 : MyData.Y_OCC_SPD;
                        MOT[MOTY].SetMotSpeedFlag = 0;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                    }
                    Xytest1++;
                }
                else
                {
                    MOT[MOTY].SetMotRPul(RunPUL, 0x00, MyHand.StepYTemp);    // 运动PUL   607A    MyHand.StepXTemp
                }
                break;
            }
        case 15:  //Y轴电机定位命令准备
            {
                if (MOT[MOTY].SetMotSpeedSucFlag)    //Y轴速度控制成功     
                {
                    MOT[MOTY].SetMotEnFlag = 0;
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                    Xytest1++;
                }
                else
                {
                    if (MyHand.ZhuaAble)   //去抓取位,没有架子，所以以X轴空架速度
                    {
                        // MyData.Y_EMPTY_SPD = MyData.Y_EMPTY_SPD > 6000 ? 6000 : MyData.Y_EMPTY_SPD;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_EMPTY_SPD);    // 电机运动速度 6081
                    }
                    else
                    {
                        // MyData.Y_OCC_SPD = MyData.Y_OCC_SPD > 6000 ? 6000 : MyData.Y_OCC_SPD;
                        MOT[MOTY].SetMotSpeed(RunMaxS, 0x00, MyData.Y_OCC_SPD);    // 电机运动速度 6081
                    }
                }
                break;
            }
        case 16:  //查询Y轴定位命令准备是否成功
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 1;                       // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest1++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                }
                break;
            }
        case 17: //成功就启动Y轴定位命令
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)
                    {
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                        Xytest1++;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 23, 0);     //Y轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误1XY17！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTY].SetMotSpeedSucFlag = 1;
                        Xytest1 = 15;
                    }
                }
                else
                {
                    MOT[MOTY].PZ2Suc = 1;                         // 6041h.bit2 = 0 定位命令准备
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 18: //6041h.bit2 = 1 等待定位开始
            {
                if (MOT[MOTY].SetMotEnSucFlag)
                {
                    MOT[MOTY].AskMotStaFlag = 0;
                    MOT[MOTY].PZ2Suc = 0;                         // 6041h.bit2 = 1 等待定位开始
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                    Xytest1++;
                }
                else
                {
                    MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto1F);            //电机使能0x6040  0x1F
                }
                break;
            }
        case 19://6040h.bit2 = 0 复位定位触发
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if (MOT[MOTY].PZ2Suc == 1)   //1F 发送成功
                    {
                        SendCount = 0;
                        Xytest1++;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 23, 0);     //Y轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误1XY19！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        SendCount++;
                        if (SendCount > 200)//超过200次报警       但不暂停
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x01;
                            //监控界面2 控件104 显示错误状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"发送启动超次1XY19！");
                            MyDacai.SetScreen(18);//监控状态详情界面
                        }
                        MOT[MOTY].SetMotEnFlag = 0;
                        MOT[MOTY].SetMotEN(MotoCTL, 0x00, Moto0F);            //电机使能0x6040  0x0F
                        Xytest1 = 16;
                    }
                }
                else
                {
                    MOT[MOTY].ASKMotState(MotState, 0x00, 0x01);   //查询状态字6041
                }
                break;
            }
        case 20:  //查询Y轴电机运动状态字6041
            {
                MOT[MOTY].AskMotStaFlag = 0;
                MOT[MOTY].PZ10Suc = 2;                              //电机目标到达
                MOT[MOTY].PZ7Suc = 2;                              //目标是否故障
                MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态					
                Xytest1++;
                break;
            }
        case 21://判断Y轴是否到位，到位就查询Y轴是否到位
            {
                if (MOT[MOTY].AskMotStaSucFlag)
                {
                    if ((MOT[MOTY].PZ10Suc == 1) && (MOT[MOTY].PZ7Suc == 0))  //6041h.bit10 = 1 && 6041h.bit12 = 0
                    {
                        Xytest1 = 0xFF;
                    }
                    else if (MOT[MOTY].PZ7Suc == 1) //电机报警  释放
                    {
                        Xytest1 = 0XFE;         //阻转
                        WarnMoto = MOTY;
                        Ran_Paused = 1;
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x01;
                        //监控界面2 控件104 显示错误状态 
                        MyDacai.AnimationPlayFrame(18, 23, 0);     //X轴错误
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"Y轴错误1XY21！");
                        MyDacai.SetButtonValue(2, 157, 1);           //暂停键按下
                        MyDacai.SetScreen(18);//监控状态详情界面			
                    }
                    else
                    {
                        MOT[MOTY].PZ10Suc = 2;                              //电机目标到达
                        MOT[MOTY].PZ7Suc = 2;                              //目标是否故障
                        MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                    }
                }
                else
                {
                    MOT[MOTY].PZ10Suc = 2;                              //电机目标到达
                    MOT[MOTY].PZ7Suc = 2;                              //目标是否故障
                    MOT[MOTY].ASKMotState(MotState, 0x00, StaCod);        //查询电机运动状态
                }
                break;
            }
        default: break;
    }
}




/**************************************************
**小车叉子打架子处理
**1、等待小车入有信号
**2、Y轴复位
**3、走位 X Y Z
**4、打架子  Y轴前进距离
**5、Z轴复位然后走到指定位置
**************************************************/
void RanseMsg::CZTest(void)
{
    switch (CZtest)
    {
        case 1:  //直接Z轴复位
            {
                //此处判断是染色机放的还是手放的
                if (!FengOnlyFlag)
                {
                    UpDown = 1;//先后退上升在完成复位动作
                    XYZrst = 1;
                    CZtest++;
                }
                else   //单独封片的额
                {
                    RanseFengJia_Flag = 1;    //放入叉子 Z轴复位
                    CZtest = 0xFF;
                }
                break;
            }
        case 2:
            {
                if (UpDown == 0xFF)
                {
                    //启动封片前检测JIAZI_IN，如果低电平则启动封片，否则删除该染色任务
                    if (!JIAZI_IN)  //架子已放入（低电平）
                    {
                        RanseFengJia_Flag = 1;    //放入叉子 Z轴复位
                        CZtest = 0xFF;
                    }
                    else  //架子未放入，删除该染色任务
                    {
                        //标记删除该染色程序
                        MyProgRun[MyHand.RunName].chexiao = 1;
                        //释放小车位置占用
                        MyZhan[0].Zhan = 0;
                        MyZhan[0].InUse = 0;
                        CarZhan = 0;
                        //清除小车动画帧
                        MyDacai.AnimationPlayFrame(2, 1, 0);
                        Ranse_Count_Num--;  //染色执行计数减少
                        CanWork = 0;  //重置状态
                        CZtest = 0;
                    }
                }
                break;
            }

        //			case 11:  //查询Z轴状态
        //			{
        //				if(UpDown==0xFF)
        //					MyDly.QGDLY=0;
        //					CZtest=0xD0;
        //			 break;
        //		  }
        default: break;
    }
}
/**************************************************
**机械手调度
**每一次只执行分配完成的一组 只有分配完成才执行
**************************************************/
void RanseMsg::HandWork(void)
{
    int32_t SurPlus_P;      //剩余的片数
    switch (CanWork)//已经分配了
    {
        ///////////////////////////普通步骤//////////////////////////////		
        case 1://去抓
            {
                if ((MyRanseMsg.Goto == 0) || (MyRanseMsg.Goto >= 0xF0))
                {
                    if (MyProgRun[MyHand.RunName].nowDelay < 10)  //倒计时结束了
                    {
                        //这里应判断一下缸位是小车吗
                        if (MyHand.HandNext == 0)     //是小车
                        {
                            //						MyRanseMsg.CZtest=1;
                            MyRanseMsg.Goto = 1;
                            MyRanseMsg.Check_Code = 0;
                            FengOnlyFlag = 0;
                            CanWork++;
                        }
                        else
                        {
                            MyRanseMsg.Goto = 1;
                            MyRanseMsg.Check_Code = 0;
                            CanWork++;
                        }
                    }
                }
                break;
            }
        case 2://去放
            {
                if (MyRanseMsg.Goto == 0xFF)//等待完成    //普通的
                {
                    if (MyProgRun[MyHand.RunName].nowDelay < 2)  //倒计时结束了
                    {
                        if ((MyRanseMsg.Move == 0) || (MyRanseMsg.Move == 0xFF))
                        {
                            MyRanseMsg.Move = 1;
                            if (MyHand.HandNow == IN_Gang_Num)     //在进缸位置提前清空
                            {
                                MyZhan[IN_Gang_Num].Zhan = 0;
                                MyZhan[IN_Gang_Num].InUse = 0;
                                MyDacai.AnimationPlayFrame(2, 1 + IN_Gang_Num, 0);            //进缸染色变化	
                                MyDacai.SetTextValue(2, 57 + IN_Gang_Num, (uint8_t*)"  ");
                            }
                            CanWork = 4;
                        }
                    }
                }
                else if (MyRanseMsg.Goto == 0xF0)//等待完成
                {//如果反馈F0说明 机械手正在处理精确的步骤 这时候机械手在下面 需要先后退升起 然后再去抓
                    if ((MyRanseMsg.UpDown == 0) || (MyRanseMsg.UpDown == 0xFF))
                    {
                        MyRanseMsg.UpDown = 1;
                        CanWork++;
                    }
                }
                break;
            }
        case 3://后退升起
            {
                if (MyRanseMsg.UpDown == 0xFF)
                {
                    MyRanseMsg.Goto = 1;
                    MyRanseMsg.Check_Code = 0;
                    CanWork = 2;
                }
                break;
            }
        case 4://后退升起
            {
                if (MyRanseMsg.Move == 0xFF)//等待完成
                {
                    if ((MyRanseMsg.UpDown == 0) || (MyRanseMsg.UpDown == 0xFF))
                    {
                        //这里应判断一下缸位是小车
                        if (MyHand.HandNext == 0)     //是小车
                        {

                            Ranse_Count_Num--;  //染色执行计数
                            CarZhan = 1;
                            MyRanseMsg.CZtest = 1;
                            MyRanseMsg.UpDown = 0xFF;
                            ChaZiErrorFlag = 1;
                            MyZhan[0].Zhan = 1;            //小车位置被占用
                            MyZhan[0].InUse = 1;            //小车位置被占用
                            FengOnlyFlag = 0;
                            MyDacai.AnimationPlayFrame(2, 1, 1);
                        }
                        else
                        {
                            MyRanseMsg.UpDown = 1;
                            if (!FengOnlyFlag && (CZLYTemp == 0))
                            {
                                MyRanseMsg.CZtest = 0xFF;
                            }
                        }
                        CanWork++;
                    }
                }
                break;
            }
        case 5://等待完成
            {
                if ((MyRanseMsg.UpDown == 0xFF) && ((MyRanseMsg.CZtest == 0xFF) || (MyRanseMsg.CZtest == 0xD0)))
                {
                    MyProgRun[MyHand.RunName].ChaoShi = 0;              //超时清零
                    MyProgRun[MyHand.RunName].nowGang = MyHand.HandNext;//记录当前的缸	
                    
                    //如果放到1号缸位(缸位0)，自动暂停该程序
                    if (MyHand.HandNext == 0)
                    {
                        MyProgRun[MyHand.RunName].paused = 1;
                    }

                    if (MyHand.HandNext == 17)     //是出缸
                    {
                        // 没有架子，清空
                        if (JIAZI1_IN)
                        {
                            MyZhan[MyHand.HandNext].Zhan = 0;                    //占用清空
                            MyZhan[MyHand.HandNext].InUse = 0;
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 0);   //背景清空
                            MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)"  ");   //文字清空	
                        }
                    }
                    if (MyHand.HandNext == 18)     //是出缸
                    {
                        // 没有架子，清空
                        if (JIAZI2_IN)
                        {
                            MyZhan[MyHand.HandNext].Zhan = 0;                    //占用清空
                            MyZhan[MyHand.HandNext].InUse = 0;
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 0);   //背景清空
                            MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)"  ");   //文字清空	
                        }
                    }
                    
                    //需要自动加时间待定
                    if (MyHand.HandNow != IN_Gang_Num)
                    {
                        MyZhan[MyHand.HandNow].Zhan = 0;  //上一步的缸释放
                    }
                    Tempk = 0;
                    for (Tempi = 0; Tempi < 5; Tempi++)
                    {
                        if (MyProgRun[MyHand.RunName].runStep[Tempi].Gang == 0xFF)
                        {
                            break;
                        }
                        if (MyProgRun[MyHand.RunName].runStep[Tempi].Gang == MyHand.HandNow)//有重复使用的缸
                        {
                            Tempk = 0xFF;
                            break;
                        }
                    }
                    if (Tempk == 0)    //没有重复使用的
                    {
                        MyZhan[MyHand.HandNow].InUse = 0;//清除内部占用
                        if (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))  //判断是否是流水
                        {//关闭水阀  //二次判断别的水缸是否被占用	
                         //关水阀时先判断是否所有的水缸都没被占用
                            WaterFlag = 0;
                            for (uint8_t i = 0; i < Water_Num; i++)
                            {
                                if (MyZhan[WaterFa[i]].Zhan || MyZhan[WaterFa[i]].InUse)    //如果有占用的
                                {
                                    WaterFlag++;
                                    break;
                                }
                            }
                            if (WaterFlag == 0)   //说明水缸没有架子
                            {
                                SHUIXI_JINSHUI(1);
                                Water_OpenFlag = 0;
                            }
                        }
                        else if (
                                    (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))\

                              || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))\

                              || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))\

                                    || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))\

                                    || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))\

                                    || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
    								 )
					{
                            //关水阀时先判断是否所有的水缸都没被占用
                            WaterFlag = 0;
                            for (uint8_t i = 0; i < Water_Num; i++)
                            {
                                if (MyZhan[WaterFa[i]].Zhan || MyZhan[WaterFa[i]].InUse)    //如果有占用的
                                {
                                    WaterFlag++;
                                    break;
                                }
                            }
                            if (WaterFlag == 0)   //说明水缸没有架子
                            {
                                SHUIXI_JINSHUI(1);
                                Water_OpenFlag = 0;
                            }
                        }
                    }
                    MyZhan[MyHand.HandNext].Zhan = MyZhan[MyHand.HandNext].InUse;//占用当前的缸
                    GangUsenum[MyHand.HandNow]++;      //本次缸位的使用次数加1
                                                       //在这里更新一下监控界面缸占用显示情况
                                                       //先判断缸位是否开启试剂报警
                    if (MyFlag.REAWARN == 1)  //试剂提醒打开     判断本缸是什么状态，是正常状态，还是即将过期状态，还是已经过期状态
                    {
                        //判断是否是 出缸，进缸，叉子，流水，水洗  这些一律不计算次数
                        if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"出缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"进缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"叉子"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"小车"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"转运车"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"烤缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"备用"))
                        {
                        }
                        else
                        {
                            //开启试剂提醒，当前片数自加10（每架10片）
                            if (MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP < MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP)
                            {
                                MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP = MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP + 10;
                                MyProgRun[MyHand.RunName].UseGang[MyHand.HandNow] = 1;             //使用了那些缸那些缸赋值为1
                            }
                            else
                            {
                                MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP = MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                            }
                        }
                        //HandNow的状态
                        SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                        //判断是否是 出缸，进缸，叉子，流水，水洗  这些一律不计算次数
                        if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"出缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"进缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"叉子"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"小车"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"转运车"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"烤缸"))
                        {
                        }
                        else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"备用"))
                        {
                        }
                        else
                        {
                            if (MyHand.HandNow >= 1 && MyHand.HandNow <= 18) MyDacai.SetTextValue(2, 38 + MyHand.HandNow, SurPlus_P);   //剩余片数控件39~56对应2~19号缸，1号缸无此控件(38是19号缸名称)
                        }
                        if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                        {
                            //判断试剂是否大于提醒试剂
                            if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第0帧    不被占用
                            {
                                MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 0);
                            }
                            else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  不被占用
                            {
                                MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 2);
                            }
                            else if (SurPlus_P <= 0)                                    //已经过期  不被占用
                            {
                                MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 4);
                            }
                        }
                        //HandNext的状态
                        SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNext].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNext].NowUseP;
                        //判断试剂是否大于提醒试剂
                        if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第1帧    被占用
                        {
                            // 不是出缸
                            if(MyHand.HandNext == 17 || MyHand.HandNext == 18)
                            {
                                if (MyZhan[MyHand.HandNext].Zhan != 0)
                                    MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 1);
                            }
                            else
                            {
                                MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 1);
                            }
                        }
                        else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 3);
                        }
                        else if (SurPlus_P <= 0)                                    //已经过期  被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 5);
                        }
                    }
                    else
                    {
                        if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 0);
                        }
                        MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 1);
                    }
                    if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                    {
                        MyDacai.SetTextValue(2, 57 + MyHand.HandNow, (uint8_t*)"  ");
                    }

                    // 不是出缸
                    if(MyHand.HandNext == 17 || MyHand.HandNext == 18)
                    {
                        if (MyZhan[MyHand.HandNext].Zhan != 0)
                            MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.Name);
                    }
                    else
                    {
                        MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.Name);
                    }
                    
                    MyProgRun[MyHand.RunName].lastStep = MyProgRun[MyHand.RunName].runStep[0];//记录上一次运行的缓存		
                    MyProgRun[MyHand.RunName].nowStep++;//下一步
                    if (MyProgRun[MyHand.RunName].nowStep >= MyProgRun[MyHand.RunName].allStep)//最后一步了 结束进程
                    {
                        //有出缸 并且不是出缸等待是最后一步是出缸而不是转运车
                        if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNext].Name, (char*)"出缸")) &&
                             (!strcmp((char*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.StepList[MyProgRun[MyHand.RunName].nowStep - 1].Name, (char*)"出缸")))
                        {
                            SoundC = MyFlag.WARNTIME;
                            WarningFlag = WarningFlag | 0x02;
                        }
                        RunProNum = 0;
                        MyProgRun[MyHand.RunName].progNum = 0;//结束
                        MyHisNew.HisData.WRKJNUM++;              //染色架子数自加1
                        TianKong(MyHand.RunName);//后面的前移 保证新建的程序在后面
                                                 //结束完每个任务循环一边，看看是否全部完成，如果完成则复位
                        for (uint8_t i = 0; i < RunALL; i++)
                        {
                            if (MyProgRun[i].progNum)//不为0 说明有程序运行
                            {
                                RunProNum++;
                            }
                        }
                        if (RunProNum == 0)   //没有程序运行了
                        {
                            //开试剂提醒了才写不开不写
                            //将缸位信息重新存储一边到Flash
                            //储存Flash扇区 将缸位试剂信息存到了21扇区
                            if (MyFlag.REAWARN == 1)  //试剂提醒打开 
                            {
                                My_Flash.W25QXX_Write(MyRanseMsg.MyGang.U8Data, 21 * 4096, 800);
                                delay_ms(100);
                            }
                            Modify_flag = 0;          //表示没有程序
                            Power_Pro_Num = 0;
                            //更新试剂缸位信息
                            //						MyRanseMsg.ReadGang_data();
                            MyRanseMsg.Zrst = 1;
                            MyRanseMsg.Yrst = 1;
                            MyRanseMsg.Xrst = 1;
                            MyRanseMsg.XYZrst = 4;
                            MyRst.FLG_RST_flag = 0;
                            My485_uart6.Light(0x03); //没有任务显示蓝色
                        }
                        else
                        {
                            Power_Pro_Num = RunProNum;
                        }
                        //此处循环一下缸位被占用的情况
                        for (uint8_t i = 0; i < GangALL; i++)
                        {
                            if (MyZhan[i].InUse)      //如果缸占用了，循环运行
                            {
                                for (uint8_t j = 0; j < RunProNum; j++)
                                {
                                    if (MyProgRun[j].serial == MyZhan[i].InUse)
                                    {
                                        break;
                                    }
                                    else if ((j + 1) == RunProNum)
                                    {
                                        if ((i != 0) && (strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"出缸")))                  //不是小车且不是出缸
                                        {
                                            MyDacai.AnimationPlayFrame(2, 1 + i, 0);
                                            MyDacai.SetTextValue(2, 57 + i, (uint8_t*)"  ");
                                            MyZhan[i].Zhan = 0;
                                            MyZhan[i].InUse = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    //普通优先的时候如果有故障那就直接复位Z X  Y也复位  再去分配任务
                    if (XYZMOTOEFlag == 1)     //有过故障，那就复位一下
                    {
                        MyRanseMsg.Zrst = 1;
                        MyRanseMsg.Yrst = 1;
                        MyRanseMsg.Xrst = 1;
                        MyRanseMsg.XYZrst = 4;
                        CanWork = 0xA0;
                    }
                    else
                    {
                        CanWork = 0;//机械手执行完毕 继续分配			
                    }
                }
                break;
            }
        case 0xA0:   //等待复位成功
            {
                if (Xrst == 0xFF && Yrst == 0xFF && Zrst == 0xFF)   //如果全部复位了，则染色机XYZ复位完成
                {
                    XYZMOTOEFlag = 0;
                    CanWork = 0;
                }
                break;
            }
        ///////////////////////精确步骤//////////////////////////////	
        //执行精确步骤的时候肯定是已经后退上升了 只需要判断一下当前机械手所在的位置			
        case 11://去抓
            {
                if ((MyRanseMsg.Goto == 0) || (MyRanseMsg.Goto >= 0xF0))
                {
                    if (MyProgRun[MyHand.RunName].nowDelay < MyFlag.PRETIME)//倒计时结束了
                    {
                        //这里应判断一下缸位是小车吗，如果是不后退上升，应该执行小车动作
                        if (MyHand.HandNext == 0)     //是小车先判读是否推片到位
                        {
                            MyRanseMsg.CZtest = 1;
                            MyRanseMsg.Check_Code = 0;
                            FengOnlyFlag = 0;
                            MyRanseMsg.Goto = 1;
                            CanWork++;
                        }
                        else
                        {
                            MyRanseMsg.Goto = 1;
                            CanWork++;
                        }
                    }
                }
                break;
            }
        case 12://去放
            {
                if (MyRanseMsg.Goto >= 0xF0)//等待完成
                {
                    if (MyProgRun[MyHand.RunName].nowDelay < 3)//倒计时结束了
                    {
                        if ((MyRanseMsg.Move == 0) || (MyRanseMsg.Move == 0xFF))
                        {
                            MyRanseMsg.Move = 1;
                            if (MyHand.HandNow == IN_Gang_Num)     //在进缸位置提前清空
                            {
                                MyZhan[IN_Gang_Num].Zhan = 0;
                                MyZhan[IN_Gang_Num].InUse = 0;
                                MyDacai.AnimationPlayFrame(2, 1 + IN_Gang_Num, 0);            //进缸染色变化	
                                MyDacai.SetTextValue(2, 57 + IN_Gang_Num, (uint8_t*)"  ");
                            }
                            //						MyProgRun[MyHand.RunName].nowDelay = MyProgRun[MyHand.RunName].runStep[0].Time;//开始新步骤的倒计时
                            CanWork++;
                        }
                    }
                }
                break;
            }
        case 13://完成
            {
                if (MyRanseMsg.Move == 0xFF)//等待完成
                {
                    if (MyHand.JingQue > 1)//当前步骤是精确的
                    {
                        CanWork = 15;
                    }
                    else//遇到了普通步骤
                    {
                        if ((MyRanseMsg.UpDown == 0) || (MyRanseMsg.UpDown == 0xFF))
                        {
                            //这里应判断一下缸位是小车
                            if (MyHand.HandNext == 0)     //是小车
                            {

                                CarZhan = 1;
                                MyRanseMsg.CZtest = 1;
                                MyRanseMsg.UpDown = 0xFF;
                                ChaZiErrorFlag = 1;
                                MyZhan[0].Zhan = 1;            //叉子位置被占用
                                MyZhan[0].InUse = 1;            //叉子位置自占用
                                FengOnlyFlag = 0;
                                MyDacai.AnimationPlayFrame(2, 1, 1);
                            }
                            else
                            {
                                MyRanseMsg.UpDown = 1;
                                if (!FengOnlyFlag && (CZLYTemp == 0))
                                {
                                    MyRanseMsg.CZtest = 0xFF;
                                }
                            }
                            CanWork++;
                        }
                    }
                }
                break;
            }
        case 14://后退升起
            {
                if ((MyRanseMsg.UpDown == 0xFF) && ((MyRanseMsg.CZtest == 0xFF) || (MyRanseMsg.CZtest == 0xD0)))
                {
                    CanWork++;
                }
                break;
            }
        case 15://完成一步
            {
                MyProgRun[MyHand.RunName].ChaoShi = 0;//超时清零
                MyProgRun[MyHand.RunName].nowGang = MyHand.HandNext;//记录当前的缸		
                
                //如果放到1号缸位(缸位0)，自动暂停该程序
                if (MyHand.HandNext == 0)
                {
                    MyProgRun[MyHand.RunName].paused = 1;
                }
                
                if (MyHand.HandNow != IN_Gang_Num)
                {
                    MyZhan[MyHand.HandNow].Zhan = 0;  //上一步的缸释放
                }
                Tempk = 0;
                for (Tempi = 0; Tempi < 5; Tempi++)
                {
                    if (MyProgRun[MyHand.RunName].runStep[Tempi].Gang == 0xFF)
                    {
                        break;
                    }
                    if (MyProgRun[MyHand.RunName].runStep[Tempi].Gang == MyHand.HandNow)//有重复使用的缸
                    {
                        Tempk = 0xFF;
                        break;
                    }
                }
                if (Tempk == 0)    //没有重复使用的
                {
                    MyZhan[MyHand.HandNow].InUse = 0;//清除内部占用
                    if (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))  //判断是否是流水
                    {//关闭水阀
                     //关水阀时先判断是否所有的水缸都没被占用
                        WaterFlag = 0;
                        for (uint8_t i = 0; i < Water_Num; i++)
                        {
                            if (MyZhan[WaterFa[i]].Zhan || MyZhan[WaterFa[i]].InUse)    //如果有占用的
                            {
                                WaterFlag++;
                                break;
                            }
                        }
                        if (WaterFlag == 0)   //说明水缸没有架子
                        {
                            SHUIXI_JINSHUI(1);
                            Water_OpenFlag = 0;
                        }
                    }
                    else if ((!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))\

                           || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))\

                                 || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))\

                                 || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))\

                                 || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))\

                                 || (!strcmp((char*)MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
    					     )
				{
                        //关水阀时先判断是否所有的水缸都没被占用
                        WaterFlag = 0;
                        for (uint8_t i = 0; i < Water_Num; i++)
                        {
                            if (MyZhan[WaterFa[i]].Zhan || MyZhan[WaterFa[i]].InUse)    //如果有占用的
                            {
                                WaterFlag++;
                                break;
                            }
                        }
                        if (WaterFlag == 0)   //说明水缸没有架子
                        {
                            SHUIXI_JINSHUI(1);
                            Water_OpenFlag = 0;
                        }
                    }
                }
                MyZhan[MyHand.HandNext].Zhan = MyZhan[MyHand.HandNext].InUse;//占用当前的缸
                GangUsenum[MyHand.HandNow]++;      //本次缸位的使用次数加1
                                                   //在这里更新一下监控界面缸占用显示情况
                                                   //先判断缸位是否开启试剂报警
                if (MyFlag.REAWARN == 1)  //试剂提醒打开     判断本缸是什么状态，是正常状态，还是即将过期状态，还是已经过期状态
                {
                    //开启试剂提醒，当前片数自加6
                    //判断是否是 出缸，进缸，叉子，流水，水洗  这些一律不计算次数
                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"出缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"进缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"叉子"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"小车"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"转运车"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"烤缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"备用"))
                    {
                    }
                    else
                    {
                        if (MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP < MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP)
                        {
                            MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP = MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP + 10;   //每架10片
                        }
                        else
                        {
                            MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP = MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                        }
                    }
                    //HandNow的状态
                    SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                    //判断是否是 出缸，进缸，叉子，流水，水洗  这些一律不计算次数
                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"出缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"进缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"流水"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"叉子"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗1"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗2"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗3"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗4"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"水洗5"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"小车"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"转运车"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"烤缸"))
                    {
                    }
                    else if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNow].Name, (char*)"备用"))
                    {
                    }
                    else
                    {
                        if (MyHand.HandNow >= 1 && MyHand.HandNow <= 18) MyDacai.SetTextValue(2, 38 + MyHand.HandNow, SurPlus_P);   //剩余片数控件39~56对应2~19号缸，1号缸无此控件(38是19号缸名称)
                    }
                    if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                    {
                        //判断试剂是否大于提醒试剂
                        if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第0帧    不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 0);
                        }
                        else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 2);
                        }
                        else if (SurPlus_P <= 0)                                    //已经过期  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 4);
                        }
                    }
                    //HandNext的状态
                    SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNext].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNext].NowUseP;
                    //判断试剂是否大于提醒试剂
                    if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第1帧    被占用
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 1);
                    }
                    else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  被占用
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 3);
                    }
                    else if (SurPlus_P <= 0)                                    //已经过期  被占用
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 5);
                    }
                }
                else
                {
                    if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNow, 0);
                    }
                    MyDacai.AnimationPlayFrame(2, 1 + MyHand.HandNext, 1);
                }
                if (MyHand.HandNow != IN_Gang_Num)   //当不是进缸的位置时
                {
                    MyDacai.SetTextValue(2, 57 + MyHand.HandNow, (uint8_t*)"  ");
                }
                // 不是出缸
                if(MyHand.HandNext == 17 || MyHand.HandNext == 18)
                {
                    if (MyZhan[MyHand.HandNext].Zhan != 0)
                        MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.Name);
                }
                else
                {
                    MyDacai.SetTextValue(2, 57 + MyHand.HandNext, (uint8_t*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.Name);
                }
                MyProgRun[MyHand.RunName].lastStep = MyProgRun[MyHand.RunName].runStep[0];//记录上一次运行的缓存		
                MyProgRun[MyHand.RunName].nowStep++;//下一步
                if (MyProgRun[MyHand.RunName].nowStep >= MyProgRun[MyHand.RunName].allStep)//最后一步了 结束进程
                {
                    //有出缸 并且不是出缸等待是最后一步是出缸而不是转运车
                    if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[MyHand.HandNext].Name, (char*)"出缸")) &&
                         (!strcmp((char*)MyRanseMsg.MyProg[MyProgRun[MyHand.RunName].progNum - 1].ProgData.StepList[MyProgRun[MyHand.RunName].nowStep - 1].Name, (char*)"出缸")))
                    {
                        SoundC = MyFlag.WARNTIME;
                        WarningFlag = WarningFlag | 0x02;
                    }
                    RunProNum = 0;
                    MyProgRun[MyHand.RunName].progNum = 0;//结束
                    MyHisNew.HisData.WRKJNUM++;              //染色架子数自加1
                    TianKong(MyHand.RunName);//后面的前移 保证新建的程序在后面

                    //结束完每个任务循环一边，看看是否全部完成，如果完成则复位
                    for (uint8_t i = 0; i < RunALL; i++)
                    {
                        if (MyProgRun[i].progNum)//不为0 说明有程序运行
                        {
                            RunProNum++;
                        }
                    }
                    if (RunProNum == 0)   //没有程序运行了  将每个试剂缸的使用量存储
                    {
                        //将缸位信息重新存储一边到Flash
                        //储存Flash扇区 将缸位试剂信息存到了21扇区
                        if (MyFlag.REAWARN == 1)  //试剂提醒打开 
                        {
                            My_Flash.W25QXX_Write(MyRanseMsg.MyGang.U8Data, 21 * 4096, 550);
                            delay_ms(100);
                        }
                        Modify_flag = 0;          //表示没有程序
                        Power_Pro_Num = 0;
                        //更新试剂缸位信息
                        //					MyRanseMsg.ReadGang_data();
                        delay_ms(100);
                        MyRanseMsg.Zrst = 1;
                        MyRanseMsg.Yrst = 1;
                        MyRanseMsg.Xrst = 1;
                        MyRanseMsg.XYZrst = 4;
                        MyRst.FLG_RST_flag = 0;
                        My485_uart6.Light(0x03); //没有任务显示蓝色
                    }
                    else
                    {
                        Power_Pro_Num = RunProNum;
                    }
                    //此处循环一下缸位被占用的情况
                    for (uint8_t i = 0; i < GangALL; i++)
                    {
                        if (MyZhan[i].InUse)      //如果缸占用了，循环运行
                        {
                            for (uint8_t j = 0; j < RunProNum; j++)
                            {
                                if (MyProgRun[j].serial == MyZhan[i].InUse)
                                {
                                    break;
                                }
                                else if ((j + 1) == RunProNum)
                                {
                                    if ((i != 0) && (strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"出缸")))
                                    {
                                        MyDacai.AnimationPlayFrame(2, 1 + i, 0);
                                        MyDacai.SetTextValue(2, 57 + i, (uint8_t*)"  ");
                                        MyZhan[i].Zhan = 0;
                                        MyZhan[i].InUse = 0;
                                    }
                                }
                            }
                        }
                    }
                }
                CanWork = 0;//机械手执行完毕 继续分配
                break;
            }
        default: break;
    }
}
/**************************************************
**运行分配
**每一次只分配一组 分配完成就不再分配
**************************************************/
void RanseMsg::ProgWork(void)//未被占用 或者 被自己占用
{
    if (!CanWork)//还没分配
    {
        PaiXu();                                 //先排序
        if (JingQue == 0 && YouXian == 0 && PuTong == 0)
        {
            CanWork = 0;
        }
        for (Tempi = 0; Tempi < JingQue; Tempi++)   //循环精确的步数
        {//精确步骤提前10秒判断
            if (MyProgRun[JQList[Tempi]].progNum)//不为0 说明有程序运行精确列表
            {
                if (MyProgRun[JQList[Tempi]].nowDelay < MyFlag.PRETIME && ((MyRanseMsg.Move == 0) || (MyRanseMsg.Move == 0xFF)))    //小于提前开阀时间
                {//开始分配
                    if (MyProgRun[JQList[Tempi]].nowStep == 0)//第一步就是精确的时候
                    {
                        for (Tempj = 0; Tempj < 5; Tempj++)
                        {
                            JingX[Tempj] = 0xFF;
                        }
                        for (Tempk = 0; (Tempk < 5) && ((MyProgRun[JQList[Tempi]].nowStep + Tempk) < MyProgRun[JQList[Tempi]].allStep); Tempk++)
                        {
                            if (MyProg[MyProgRun[JQList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[JQList[Tempi]].nowStep + Tempk].Mode > 1)  //是精确的
                            {
                                JingX[Tempk] = MyProg[MyProgRun[JQList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[JQList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                            }
                            else
                            {
                                JingX[Tempk] = MyProg[MyProgRun[JQList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[JQList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                                break;//遇到不是精确的就结束 最多5步
                            }
                        }
                        for (Tempk = 0; Tempk < 5; Tempk++)
                        {
                            if (JingX[Tempk] != 0xFF)//不为空
                            {//开始分配
                                TempSW = 0xFF;
                                JingX[Tempk] = FindChack(JingX[Tempk], MyProgRun[JQList[Tempi]].serial);
                                if (JingX[Tempk] == 0xFF)
                                {
                                    break;
                                }
                                else
                                {
                                    TempSW = 0;
                                }
                            }
                            else
                            {
                                break;
                            }
                        }
                        if (TempSW == 0)//全部分配成功了
                        {
                            for (Tempk = 0; Tempk < 5; Tempk++)
                            {
                                MyProgRun[JQList[Tempi]].runStep[Tempk].Gang = 0xFF;
                            }
                            for (Tempk = 0; Tempk < 5; Tempk++)
                            {
                                if (JingX[Tempk] != 0xFF)//不为空
                                {
                                    MyProgRun[JQList[Tempi]].runStep[Tempk] = MyProg[MyProgRun[JQList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[JQList[Tempi]].nowStep + Tempk];
                                    MyProgRun[JQList[Tempi]].runStep[Tempk].Gang = JingX[Tempk];//换缸
                                    MyZhan[JingX[Tempk]].InUse = MyProgRun[JQList[Tempi]].serial;//内部占用			
                                    if (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"流水"))
                                    {
                                        SHUIXI_JINSHUI(0);    //开水阀
                                        Water_OpenFlag = 1;
                                    }
                                    else if ((!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗"))\

                                                   || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗1"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗2"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗3"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗4"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗5"))
										       )											
										{
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
    }
    else
    {
        break;
    }
}
MyHand.HandNow = MyProgRun[JQList[Tempi]].nowGang;//从这里拿走
MyHand.HandNext = MyProgRun[JQList[Tempi]].runStep[0].Gang;//放这里去
MyHand.Count = 0;
MyHand.JiaoBan = MyProgRun[JQList[Tempi]].runStep[0].Jiao;
MyHand.ShuaiYe = MyProgRun[JQList[Tempi]].lastStep.SHuai;
MyHand.LiYe = MyProgRun[JQList[Tempi]].lastStep.LiYe;
MyHand.RunName = JQList[Tempi];//哪个进程
                               //								MyHand.JingQue = MyProgRun[JQList[Tempi]].runStep[0].Mode;//是精确的
                               //先判断精确的时间是否大于开阀时间
if (MyProgRun[JQList[Tempi]].runStep[0].Time > MyFlag.PRETIME)     //就没必要在下面等待了
{
    MyHand.JingQue = 0;//是精确的
}
else
{
    MyHand.JingQue = MyProgRun[JQList[Tempi]].runStep[0].Mode;//是精确的
}
CanWork = 11;
return;//分配完成,直接执行
				      }
			     }

                    else //其他步骤   第一步不是精确的
{
    for (Tempj = 0; Tempj < 4; Tempj++)
    {
        MyProgRun[JQList[Tempi]].runStep[Tempj] = MyProgRun[JQList[Tempi]].runStep[Tempj + 1];
    }
    MyProgRun[JQList[Tempi]].runStep[4].Gang = 0xFF;//标记已经完成
    if (MyProgRun[JQList[Tempi]].runStep[0].Gang != 0xFF)//还有需要执行的
    {//已经提前内部占用了
        if (MyZhan[MyProgRun[JQList[Tempi]].runStep[0].Gang].InUse == 0)
        {
            MyZhan[MyProgRun[JQList[Tempi]].runStep[0].Gang].InUse = MyProgRun[JQList[Tempi]].serial;//内部占用
            if (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"流水"))
            {
                SHUIXI_JINSHUI(0);    //开水阀
                Water_OpenFlag = 1;
            }
            else if ((!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗"))\

                                           || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗1"))\

                                                 || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗2"))\

                                                 || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗3"))\

                                                 || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗4"))\

                                                 || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗5")))
									{
                SHUIXI_JINSHUI(0);    //开水阀
                Water_OpenFlag = 1;
            }
        }
        else if ((!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗"))\

                                       || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗1"))\

                                             || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗2"))\

                                             || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗3"))\

                                             || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗4"))\

                                             || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"水洗5"))\

                                       || (!strcmp((char*)MyGang.GangData[MyProgRun[JQList[Tempi]].runStep[0].Gang].Name, (char*)"流水"))\
											 )   //如果占用了也要判断一下水阀的状态  1没开
							{
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
        MyHand.HandNow = MyProgRun[JQList[Tempi]].nowGang;//从这里拿走
        MyHand.HandNext = MyProgRun[JQList[Tempi]].runStep[0].Gang;//放这里去
        MyHand.Count = 0;
        MyHand.JiaoBan = MyProgRun[JQList[Tempi]].runStep[0].Jiao;
        MyHand.ShuaiYe = MyProgRun[JQList[Tempi]].lastStep.SHuai;
        MyHand.LiYe = MyProgRun[JQList[Tempi]].lastStep.LiYe;
        MyHand.RunName = JQList[Tempi];
        //							MyHand.JingQue = MyProgRun[JQList[Tempi]].runStep[0].Mode;//是精确的
        //先判断精确的时间是否大于开阀时间
        if (MyProgRun[JQList[Tempi]].runStep[0].Time > MyFlag.PRETIME)     //就没必要在下面等待了
        {
            MyHand.JingQue = 0;//是精确的
        }
        else
        {
            MyHand.JingQue = MyProgRun[JQList[Tempi]].runStep[0].Mode;//是精确的
        }
        CanWork = 11;
        return;//分配完成,直接执行
    }
}
				}
			}
		}//精确步骤运行前应该是已经连续分配好了 直接去那个缸即可
		for (Tempi = 0; Tempi < YouXian; Tempi++)
{//优先的也提前10秒判断
    if (MyProgRun[YXList[Tempi]].progNum)//不为0 说明有程序运行
    {
        if (MyProgRun[YXList[Tempi]].nowStep < MyProgRun[YXList[Tempi]].allStep)
        {//没有运行完
            if (MyProgRun[YXList[Tempi]].nowDelay < 10)
            {
                if (MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep].Mode > 1)
                {//下一步是精确的
                    for (Tempj = 0; Tempj < 5; Tempj++)   //先清空试剂列表
                    {
                        JingX[Tempj] = 0xFF;
                    }
                    for (Tempk = 0; (Tempk < 5) && ((MyProgRun[YXList[Tempi]].nowStep + Tempk) < MyProgRun[YXList[Tempi]].allStep); Tempk++)
                    {
                        if (MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep + Tempk].Mode > 1)
                        {
                            JingX[Tempk] = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                        }
                        else
                        {
                            JingX[Tempk] = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                            break;//遇到不是精确的就结束 最多5步
                        }
                    }
                    for (Tempk = 0; Tempk < 5; Tempk++)
                    {
                        if (JingX[Tempk] != 0xFF)//不为空
                        {//开始分配
                            TempSW = 0xFF;
                            JingX[Tempk] = FindChack(JingX[Tempk], MyProgRun[YXList[Tempi]].serial);
                            if (JingX[Tempk] == 0xFF)
                            {
                                break;
                            }
                            else
                            {
                                TempSW = 0;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                    if (TempSW == 0)//全部分配成功了
                    {
                        for (Tempk = 0; Tempk < 5; Tempk++)
                        {
                            MyProgRun[YXList[Tempi]].runStep[Tempk].Gang = 0xFF;
                        }
                        for (Tempk = 0; Tempk < 5; Tempk++)
                        {
                            if (JingX[Tempk] != 0xFF)//不为空
                            {
                                MyProgRun[YXList[Tempi]].runStep[Tempk] = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep + Tempk];
                                MyProgRun[YXList[Tempi]].runStep[Tempk].Gang = JingX[Tempk];//换缸
                                MyZhan[JingX[Tempk]].InUse = MyProgRun[YXList[Tempi]].serial;//内部占用
                                if (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"流水"))
                                {
                                    SHUIXI_JINSHUI(0);    //开水阀
                                    Water_OpenFlag = 1;
                                }
                                else if (
                                              (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗"))\

                                                        || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗1"))\

                                                        || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗2"))\

                                                        || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗3"))\
                            || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗4"))\
                            || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗5"))
													 )
										{
    SHUIXI_JINSHUI(0);    //开水阀
    Water_OpenFlag = 1;
}
									}

                                    else
{
    break;
}
								}
								MyHand.HandNow = MyProgRun[YXList[Tempi]].nowGang;//从这里拿走							
MyHand.HandNext = MyProgRun[YXList[Tempi]].runStep[0].Gang;//放这里去
MyHand.Count = 0;
MyHand.JiaoBan = MyProgRun[YXList[Tempi]].runStep[0].Jiao;
MyHand.ShuaiYe = MyProgRun[YXList[Tempi]].lastStep.SHuai;
MyHand.LiYe = MyProgRun[YXList[Tempi]].lastStep.LiYe;
MyHand.RunName = YXList[Tempi];//哪个进程
                               //								MyHand.JingQue = MyProgRun[YXList[Tempi]].runStep[0].Mode;//是精确的
                               //先判断精确的时间是否大于开阀时间
if (MyProgRun[YXList[Tempi]].runStep[0].Time > MyFlag.PRETIME)     //就没必要在下面等待了
{
    MyHand.JingQue = 0;//是精确的
}
else
{
    MyHand.JingQue = MyProgRun[YXList[Tempi]].runStep[0].Mode;//是精确的
}
CanWork = 11;
return;//分配完成,直接执行
							}
						}

                        else //下一步是不精确的
{
    //判断下一步的缸是否空闲
    TempSW = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep].Gang - 1;//当前步骤信息
                                                                                                                       //判断最后一步是否是小车，如果是判断是否在水平位置
    TempSW = FindChack(TempSW, MyProgRun[YXList[Tempi]].serial);
    if (TempSW != 0xFF)
    {
        MyZhan[TempSW].InUse = MyProgRun[YXList[Tempi]].serial;//内部占用
        if (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"流水"))
        {
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
        else if (
                    (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗"))
                        || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗1"))\

                                                || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗2")) \

                                                || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗3")) \

                                                || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗4"))\

                                                || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗5"))
											 )
									{
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
        MyHand.HandNow = MyProgRun[YXList[Tempi]].nowGang;//从这里拿走
                                                          //第一步的话 在创建程序时赋值初始缸位
        MyHand.HandNext = TempSW;//放这里去
        MyHand.Count = 0;
        MyProgRun[YXList[Tempi]].runStep[0] = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep];
        MyProgRun[YXList[Tempi]].runStep[0].Gang = MyProg[MyProgRun[YXList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[YXList[Tempi]].nowStep].Gang - 1;
        MyProgRun[YXList[Tempi]].runStep[1].Gang = 0xFF;
        MyHand.JiaoBan = MyProgRun[YXList[Tempi]].runStep[0].Jiao;
        MyHand.ShuaiYe = MyProgRun[YXList[Tempi]].lastStep.SHuai;
        MyHand.LiYe = MyProgRun[YXList[Tempi]].lastStep.LiYe;
        MyHand.RunName = YXList[Tempi];//记录机械手正在操作的是哪个进程
        MyHand.JingQue = 0;//不是精确的
        CanWork = 1;
        return;//分配完成,直接执行		
    }
}
					 }
				 }
			 }
		 }
		//普通的步骤
		for (Tempi = 0; Tempi < PuTong; Tempi++)
{//普通的提前0秒判断
    if (MyProgRun[PTList[Tempi]].progNum)//不为0 说明有程序运行
    {
        if (MyProgRun[PTList[Tempi]].nowStep < MyProgRun[PTList[Tempi]].allStep)
        {//没有运行完
            if (MyProgRun[PTList[Tempi]].nowDelay < 1)
            {
                if (MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep].Mode > 1)
                {//下一步是精确的
                    for (Tempj = 0; Tempj < 5; Tempj++)
                    {
                        JingX[Tempj] = 0xFF;
                    }
                    for (Tempk = 0; (Tempk < 5) && ((MyProgRun[PTList[Tempi]].nowStep + Tempk) < MyProgRun[PTList[Tempi]].allStep); Tempk++)
                    {
                        if (MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep + Tempk].Mode > 1)
                        {
                            JingX[Tempk] = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                        }
                        else
                        {
                            JingX[Tempk] = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep + Tempk].Gang - 1;//记录缸位
                            break;//遇到不是精确的就结束 最多5步
                        }
                    }
                    for (Tempk = 0; Tempk < 5; Tempk++)
                    {
                        if (JingX[Tempk] != 0xFF)//不为空
                        {//开始分配
                            TempSW = 0xFF;
                            JingX[Tempk] = FindChack(JingX[Tempk], MyProgRun[PTList[Tempi]].serial);
                            if (JingX[Tempk] == 0xFF)
                            {
                                break;
                            }
                            else
                            {
                                TempSW = 0;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                    if (TempSW == 0)//全部分配成功了
                    {
                        for (Tempk = 0; Tempk < 5; Tempk++)
                        {
                            MyProgRun[PTList[Tempi]].runStep[Tempk].Gang = 0xFF;
                        }
                        for (Tempk = 0; Tempk < 5; Tempk++)
                        {
                            if (JingX[Tempk] != 0xFF)//不为空
                            {
                                MyProgRun[PTList[Tempi]].runStep[Tempk] = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep + Tempk];
                                MyProgRun[PTList[Tempi]].runStep[Tempk].Gang = JingX[Tempk];//换缸
                                MyZhan[JingX[Tempk]].InUse = MyProgRun[PTList[Tempi]].serial;//内部占用
                                if (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"流水"))
                                {
                                    SHUIXI_JINSHUI(0);    //开水阀
                                    Water_OpenFlag = 1;
                                }
                                else if (
                                               (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗"))\

                                                   || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗1"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗2"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗3"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗4"))\

                                                         || (!strcmp((char*)MyGang.GangData[JingX[Tempk]].Name, (char*)"水洗5"))\
											     )
										{
    SHUIXI_JINSHUI(0);    //开水阀
    Water_OpenFlag = 1;
}
									}

                                    else
{
    break;
}
								}
								MyHand.HandNow = MyProgRun[PTList[Tempi]].nowGang;//从这里拿走						
MyHand.HandNext = MyProgRun[PTList[Tempi]].runStep[0].Gang;//放这里去
MyHand.Count = 0;
MyHand.JiaoBan = MyProgRun[PTList[Tempi]].runStep[0].Jiao;
MyHand.ShuaiYe = MyProgRun[PTList[Tempi]].lastStep.SHuai;
MyHand.LiYe = MyProgRun[PTList[Tempi]].lastStep.LiYe;
MyHand.RunName = PTList[Tempi];//哪个进程
                               //								MyHand.JingQue = MyProgRun[PTList[Tempi]].runStep[0].Mode;//是精确的
if (MyProgRun[PTList[Tempi]].runStep[0].Time > MyFlag.PRETIME)     //就没必要在下面等待了
{
    MyHand.JingQue = 0;//是精确的
}
else
{
    MyHand.JingQue = MyProgRun[PTList[Tempi]].runStep[0].Mode;//是精确的
}
CanWork = 11;
return;//分配完成,直接执行
							}
						}

                        else  //下一步不精确
{
    TempSW = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep].Gang - 1;//当前步骤信息
                                                                                                                       //判断最后一步是否是小车，如果是判断是否在水平位置
    TempSW = FindChack(TempSW, MyProgRun[PTList[Tempi]].serial);
    if (TempSW != 0xFF)
    {
        MyZhan[TempSW].InUse = MyProgRun[PTList[Tempi]].serial;//内部占用
        if (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"流水"))
        {
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
        else if ((!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗"))\

                                           || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗1"))\

                                                 || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗2"))\

                                                 || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗3"))\

                                                 || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗4"))\

                                                 || (!strcmp((char*)MyGang.GangData[TempSW].Name, (char*)"水洗5"))\
									     )
								{
            SHUIXI_JINSHUI(0);    //开水阀
            Water_OpenFlag = 1;
        }
        MyHand.HandNow = MyProgRun[PTList[Tempi]].nowGang;//从这里拿走
                                                          //第一步的话 在创建程序时赋值初始缸位
        MyHand.HandNext = TempSW;//放这里去   在这里判断是否是叉子位置，如果是判断叉子是否在水平位置，
                                 //没有则认为叉子被占用，分配到出缸
        MyHand.Count = 0;
        MyProgRun[PTList[Tempi]].runStep[0] = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep];
        MyProgRun[PTList[Tempi]].runStep[0].Gang = MyProg[MyProgRun[PTList[Tempi]].progNum - 1].ProgData.StepList[MyProgRun[PTList[Tempi]].nowStep].Gang - 1;
        MyProgRun[PTList[Tempi]].runStep[1].Gang = 0xFF;
        MyHand.JiaoBan = MyProgRun[PTList[Tempi]].runStep[0].Jiao;
        MyHand.ShuaiYe = MyProgRun[PTList[Tempi]].lastStep.SHuai;
        MyHand.LiYe = MyProgRun[PTList[Tempi]].lastStep.LiYe;
        MyHand.RunName = PTList[Tempi];//记录机械手正在操作的是哪个进程
        MyHand.JingQue = 0;//不是精确的
        CanWork = 1;
        return;//分配完成,直接执行
    }
}
					}
				}
			}
		}//普通的步骤
	}
}

/**************************************************
**根据倒计时排序
**找出所有的倒计时结束的程序 根据优先级和超时时间排序
**逐个分配 直到有一个分配成功 执行
**************************************************/
void RanseMsg::PaiXu(void)
{
    int32_t SurPlus_P;      //剩余的片数
    for (PaixuCount = 0; PaixuCount < RunALL; PaixuCount++)
    {
        if (MyProgRun[PaixuCount].chexiao)//本程序需要撤销
        {
            MyProgRun[PaixuCount].chexiao = 0;
            for (Tempi = 0; Tempi < GangALL; Tempi++)
            {
                if (MyZhan[Tempi].InUse == MyProgRun[PaixuCount].serial)//找出所有的自己占用的缸
                {
                    MyZhan[Tempi].InUse = 0;
                    MyZhan[Tempi].Zhan = 0;//
                                           //先判断缸位是否开启试剂报警
                    if (MyFlag.REAWARN == 1)  //试剂提醒打开     判断本缸是什么状态，是正常状态，还是即将过期状态，还是已经过期状态
                    {
                        //HandNow的状态
                        SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                        //判断试剂是否大于提醒试剂
                        if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第0帧    不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 0);
                        }
                        else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 2);
                        }
                        else if (SurPlus_P <= 0)                                    //已经过期  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 4);
                        }
                    }
                    else
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + Tempi, 0);
                    }
                    MyDacai.SetTextValue(2, 57 + Tempi, (uint8_t*)"  ");
                }
                else if (MyZhan[Tempi].Zhan == MyProgRun[PaixuCount].serial)//找出所有的自己占用的缸
                {
                    MyZhan[Tempi].InUse = 0;
                    MyZhan[Tempi].Zhan = 0;//
                                           //先判断缸位是否开启试剂报警
                    if (MyFlag.REAWARN == 1)  //试剂提醒打开     判断本缸是什么状态，是正常状态，还是即将过期状态，还是已经过期状态
                    {
                        //HandNow的状态
                        SurPlus_P = MyRanseMsg.MyGang.GangData[MyHand.HandNow].AllUseP - MyRanseMsg.MyGang.GangData[MyHand.HandNow].NowUseP;
                        //判断试剂是否大于提醒试剂
                        if (SurPlus_P > MyFlag.REANUM)  //播放试剂缸的第0帧    不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 0);
                        }
                        else if (SurPlus_P < MyFlag.REANUM && SurPlus_P > 0)  //即将过期显示缸位的第2帧  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 2);
                        }
                        else if (SurPlus_P <= 0)                                    //已经过期  不被占用
                        {
                            MyDacai.AnimationPlayFrame(2, 1 + Tempi, 4);
                        }
                    }
                    else
                    {
                        MyDacai.AnimationPlayFrame(2, 1 + Tempi, 0);
                    }
                }
            }
            MyProgRun[PaixuCount].progNum = 0;//结束
            TianKong(PaixuCount);             //后面的前移 保证新建的程序在后面	
            RunProNum = 0;
            //结束完每个任务循环一边，看看是否全部完成，如果完成则复位
            for (uint8_t i = 0; i < RunALL; i++)
            {
                if (MyProgRun[i].progNum)//不为0 说明有程序运行
                {
                    RunProNum++;
                }
            }
            if (RunProNum == 0)   //没有程序运行了
            {
                Modify_flag = 0;          //表示没有程序
                Power_Pro_Num = 0;
                MyRanseMsg.Zrst = 1;
                MyRanseMsg.Yrst = 1;
                MyRanseMsg.Xrst = 1;
                MyRanseMsg.XYZrst = 4;
                MyRst.FLG_RST_flag = 0;
            }
            else
            {
                Power_Pro_Num = RunProNum;
            }
        }
    }
    for (PaixuCount = 0; PaixuCount < RunALL; PaixuCount++)
    {
        TempStep[PaixuCount] = MyProgRun[PaixuCount].runStep[0];//填充初始值
    }
    //先找出精确的
    JingQue = 0;//先清空
    for (PaixuCount = 0; PaixuCount < RunALL; PaixuCount++)
    {
        if (MyProgRun[PaixuCount].progNum && !MyProgRun[PaixuCount].paused)   //不为0且未暂停 说明有程序运行
        {
            if (MyProgRun[PaixuCount].runStep[0].Mode > 1)//是精确
            {
                JQList[JingQue++] = PaixuCount;     //记录一下精确的在哪个位置
            }
        }
    }
    //再找优先的
    YouXian = 0;//先清空
    for (PaixuCount = 0; PaixuCount < RunALL; PaixuCount++)
    {
        if (MyProgRun[PaixuCount].progNum && !MyProgRun[PaixuCount].paused)//不为0且未暂停 说明有程序运行
        {
            if (MyProgRun[PaixuCount].runStep[0].Mode == 1)//是优先
            {
                YXList[YouXian++] = PaixuCount;//记录一下优先的在哪个位置
            }
        }
    }
    //最后找普通的
    PuTong = 0;//先清空
    for (PaixuCount = 0; PaixuCount < RunALL; PaixuCount++)
    {
        if (MyProgRun[PaixuCount].progNum && !MyProgRun[PaixuCount].paused)//不为0且未暂停 说明有程序运行
        {
            if (MyProgRun[PaixuCount].runStep[0].Mode == 0)//是普通
            {
                PTList[PuTong++] = PaixuCount;//记录一下普通的在哪个位置
            }
        }
    }
    //分组内排序 根据剩余时间 都为0 根据超时时间
    for (Tempi = 0; Tempi < (JingQue - 1); Tempi++)
    {
        for (Tempj = Tempi + 1; Tempj < JingQue; Tempj++)
        {//从小到大排序
         //此处先判断一下当前的步骤是否小于开阀时间如果小于就不和别人调换了
            if (MyProgRun[JQList[Tempi]].nowDelay > MyFlag.PRETIME)
            {
                if (MyProgRun[JQList[Tempi]].nowDelay > MyProgRun[JQList[Tempj]].nowDelay)
                {
                    TempSW = JQList[Tempi];
                    JQList[Tempi] = JQList[Tempj];
                    JQList[Tempj] = TempSW;
                }
                else if (MyProgRun[JQList[Tempi]].ChaoShi < MyProgRun[JQList[Tempj]].ChaoShi)
                {
                    TempSW = JQList[Tempi];
                    JQList[Tempi] = JQList[Tempj];
                    JQList[Tempj] = TempSW;
                }
            }
        }
    }
    //优先
    for (Tempi = 0; Tempi < (YouXian - 1); Tempi++)
    {
        for (Tempj = 1; Tempj < YouXian; Tempj++)
        {//从小到大排序
            if (MyProgRun[YXList[Tempi]].nowDelay > MyProgRun[YXList[Tempj]].nowDelay)
            {
                TempSW = YXList[Tempi];
                YXList[Tempi] = YXList[Tempj];
                YXList[Tempj] = TempSW;
            }
            else if (MyProgRun[YXList[Tempi]].ChaoShi < MyProgRun[YXList[Tempj]].ChaoShi)
            {
                TempSW = YXList[Tempi];
                YXList[Tempi] = YXList[Tempj];
                YXList[Tempj] = TempSW;
            }
        }
    }
    //普通
    for (Tempi = 0; Tempi < (PuTong - 1); Tempi++)
    {
        for (Tempj = 1; Tempj < PuTong; Tempj++)
        {//从小到大排序
            if (MyProgRun[PTList[Tempi]].nowDelay > MyProgRun[PTList[Tempj]].nowDelay)
            {
                TempSW = PTList[Tempi];
                PTList[Tempi] = PTList[Tempj];
                PTList[Tempj] = TempSW;
            }
            else if (MyProgRun[PTList[Tempi]].ChaoShi < MyProgRun[PTList[Tempj]].ChaoShi)
            {
                TempSW = PTList[Tempi];
                PTList[Tempi] = PTList[Tempj];
                PTList[Tempj] = TempSW;
            }
        }
    }
}
/**************************************************
**寻找匹配的试剂 并且返回一个使用次数最少的位置
**
**************************************************/
uint8_t RanseMsg::FindChack(uint8_t Gang, uint8_t Zhan)
{
    uint8_t A, B, C, T[6];

    for (A = 0; A < 6; A++)
    {
        T[A] = 0xFF;
    }
    B = 0;
    for (A = 0; A < GangALL; A++)
    {
        if (!strcmp((char*)MyGang.GangData[A].Name, (char*)MyGang.GangData[Gang].Name))   //试剂名相同
        {//找到重复试剂的
            if (MyZhan[A].Zhan == 0)//没有被占用
            {
                if (MyZhan[A].InUse == 0)//没有被内部占用 肯定没被占用
                {
                    T[B] = A;//记录新的缸位
                    B++;
                    if (B > 4)
                    {
                        break;
                    }
                }
                else if (MyZhan[A].InUse == Zhan)//自己占用的
                {
                    T[B] = A;//记录新的缸位
                    B++;
                    if (B > 4)
                    {
                        break;
                    }
                }
            }
            else      //被占用，且是自己占用
            {
                if (MyZhan[A].InUse == Zhan)//自己占用的
                {
                    T[B] = A;//记录新的缸位
                    B++;
                    if (B > 4)
                    {
                        break;
                    }
                }
            }
        }
    }
    //循环看看相同试剂名称的哪个缸位用的次数最少
    if (T[0] < GangALL)
    {
        B = GangUsenum[T[0]];      //本次缸位的使用次数加1 MyGang.GangData[T[0]].NowUseP;
        C = T[0];
        for (A = 1; A < 5; A++)
        {
            if (T[A] != 0xFF)
            {
                if (GangUsenum[T[A]] < B)
                {
                    B = GangUsenum[T[A]];
                    C = T[A];
                }
            }
        }
        return C;
    }
    return 0xFF;
}

/**************************************************
**填补空白
**一次完成一架 这样新建的程序总是在列表后面
**************************************************/
void RanseMsg::TianKong(uint8_t Num)
{
    if (Num > (RunALL - 1))
    {
        return;
    }
    for (Tempi = Num; Tempi < (RunALL - 1); Tempi++)
    {
        MyProgRun[Tempi] = MyProgRun[Tempi + 1];
    }
    MyProgRun[RunALL - 1].progNum = 0;//最后一个赋值为空
    for (uint8_t i = 0; i < RunALL; i++)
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

/**************************************************
**运行计时
**
**************************************************/
void RanseMsg::DelayWork(void)
{
    for (DelayCount = 0; DelayCount < RunALL; DelayCount++)
    {
        if (MyProgRun[DelayCount].progNum)//不为0 说明有程序运行
        {
            if (!MyProgRun[DelayCount].paused)//未暂停才计时
            {
                MyProgRun[DelayCount].timeAdd++;//总时间累加
                if (MyProgRun[DelayCount].nowDelay > 0)
                {
                    MyProgRun[DelayCount].nowDelay--;//步骤时间倒计时
                    if (MyProgRun[DelayCount].timeAll)
                    {
                        MyProgRun[DelayCount].timeAll--;//总运行时间倒计时
                    }
                    if (!MyProgRun[DelayCount].nowDelay)
                    {
                        MyProgRun[DelayCount].ChaoShi = 0;
                    }
                }
                else
                {
                    MyProgRun[DelayCount].ChaoShi++;//超时计数
                }
            }
        }
    }
}



/**************************************************
**创建染色程序
**首先判读染色流程和缸位是否匹配
**循环现有的染色程序添加染色步骤
**************************************************/
void RanseMsg::Creat_Ranse(void)
{
    Water_Num = 0;
    if (MyRst.FLG_RST_flag == 0xFF)    //不在复位状态
    {
        if (MyFlag.Auto_Ranse)    //如果是开启自动染色则
        {
            //循环判断是否缸位信息都匹配
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepCount; i++)    //创建程序是不应该光判断是否有对应试剂，同时应该判断一下缸位号的试剂是否是对应相同的
            {
                for (uint8_t j = 0; j < GangALL; j++)  //循环19个缸
                {
                    if (!strcmp((char*)MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepList[i].Name, (char*)MyGang.GangData[j].Name))   //如果有这个试剂缸对应的程序列表的试剂名
                    {
                        Reag_Y[i] = 0x00;
                        //判断缸位是否一致
                        if (MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepList[i].Gang == (j + 1))//缸位号也一样不做处理
                        {

                        }
                        else
                        {
                            MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepList[i].Gang = j + 1;
                        }
                        break;
                    }
                    else
                    {
                        Reag_Y[i] = i + 1;
                    }
                }
            }
            //提示框中提示缺少染色试剂
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepCount; i++)
            {
                if (Reag_Y[i])
                {
                    //监控界面2 控件104 显示状态 
                    MyDacai.AnimationPlayFrame(18, 22, 0);     //缺失试剂
                    MyRanseMsg.SHowReagList(ShowData, (uint8_t*)"缺少试剂", (uint8_t*)MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepList[Reag_Y[i] - 1].Name);
                    MyDacai.SetTextValue(18, 2, (uint8_t*)ShowData);
                    MyDacai.SetScreen(18);//监控二级界面弹出
                    return;          //没有对应的试剂名称直接返回不再继续
                }
                else
                {
                    MyDacai.AnimationPlayFrame(18, 22, 1);     //缺失试剂
                    MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
                }
            }
            //循环19个缸 筛选出水洗或者流水多少个  在哪个位置
            for (uint8_t i = 0; i < 19; i++)
            {
                if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"流水"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗1"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗2")) \

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗3"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗4"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗5"))
    				)
				{
                WaterFa[Water_Num] = i;      //记录水缸在哪个位置
                Water_Num++;               //水缸数自加1
            }
        }
        //循环已经运行的染色流程
        for (uint8_t Cri = 0; Cri < RunALL; Cri++)
        {
            if (MyProgRun[Cri].progNum == 0)    //如果运行程序号为0
            {
                //做一个循环，判断进缸在哪个位置，从进缸开始
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"进缸"))
                    {
                        if (MyZhan[i].Zhan)     //被占用//先判断是否被占用
                        {
                            //监控界面2 控件104 显示状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"进缸被占用！");
                            return;
                        }
                        MyProgRun[Cri].nowGang = i;                     //进缸位置
                        IN_Gang_Num = i;
                        MyDacai.AnimationPlayFrame(2, 1 + i, 1);              //进缸染色变化
                        MyDacai.SetTextValue(2, 57 + i, (uint8_t*)MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.Name);
                        MyRanseMsg.OneDayRunNum++;       //总运行架数++
                        MyProgRun[Cri].serial = MyRanseMsg.OneDayRunNum;//运行的序号
                        MyZhan[i].Zhan = MyProgRun[Cri].serial;           //进缸占用
                        break;
                    }
                    else if (i == 19)     //如果没有进缸则提示警告
                    {
                        //监控界面2 控件104 显示状态 
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"没有进缸！");
                        return;
                    }
                }
                MyProgRun[Cri].progNum = MyFlag.PRONUM; //要运行的程序几（总计20套）
                MyProgRun[Cri].allStep = MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.StepCount;  //总计多少步
                MyProgRun[Cri].nowStep = 0;        //现在步数为0
                MyProgRun[Cri].chexiao = 0;      //撤销为0
                MyProgRun[Cri].paused = 0;       //暂停为0
                MyProgRun[Cri].ChaoShi = 0;      //超时为0
                MyProgRun[Cri].nowDelay = 0;
                MyProgRun[Cri].timeAdd = 0;
                MyProgRun[Cri].timeAll = MyRanseMsg.MyProg[MyFlag.PRONUM - 1].ProgData.TimeAll;   //本程序的总时间
                                                                                                  //赋值laststep
                MyProgRun[Cri].lastStep.LiYe = 0;
                MyProgRun[Cri].lastStep.SHuai = 0;
                //创建完成以后  循环一下看看有几个程序在运行  然后有几个就显示几个撤销
                for (uint8_t i = 0; i < RunALL; i++)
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
                // 将本程序的整个流程缸使用的状态先清0
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    MyProgRun[Cri].UseGang[i] = 0;
                }
                //监控界面2 控件104 显示状态 
                MyDacai.SetTextValue(18, 2, (uint8_t*)"已运行");
                My485_uart6.Light(0x02); //创建任务显示绿色
                JINGANG_DENG(1);                   //Start按键灯灭
                Modify_flag = 1;                //表示有程序创建
                Power_Pro_Num = 1;
                Ranse_Count_Num++;  //染色执行计数
                break;
            }
        }
    }
    else   //如果没有开启自动染色则跳转界面到监控状态详情
    {
        MyDacai.SetScreen(18);  //切换到监控状态详情
    }
}
}
/**************************************************
**手动创建染色程序
**首先判读染色流程和缸位是否匹配
**循环现有的染色程序添加染色步骤
**************************************************/
void RanseMsg::Creat_Ranse(uint8_t  Ran_num)
{
    Water_Num = 0;
    if (MyRst.FLG_RST_flag == 0xFF)
    {
        if (!MyFlag.Auto_Ranse)    //如果是开启手动选择
        {//循环判断是否缸位信息都匹配
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount; i++)
            {
                for (uint8_t j = 0; j < GangALL; j++)  //循环19个缸
                {
                    if (!strcmp((char*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Name, (char*)MyGang.GangData[j].Name))
                    {
                        Reag_Y[i] = 0x00;
                        //判断缸位是否一致
                        if (MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Gang == (j + 1))//缸位号也一样不做处理
                        {

                        }
                        else
                        {
                            MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Gang = j + 1;
                        }
                        break;
                    }
                    else
                    {
                        Reag_Y[i] = i + 1;
                    }
                }
            }
            //提示框中提示缺少染色试剂
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount; i++)
            {
                if (Reag_Y[i])
                {
                    //监控界面2 控件104 显示状态 
                    MyDacai.AnimationPlayFrame(18, 22, 0);     //缺失试剂
                    MyRanseMsg.SHowReagList(ShowData, (uint8_t*)"缺少试剂", (uint8_t*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[Reag_Y[i] - 1].Name);
                    MyDacai.SetTextValue(18, 2, (uint8_t*)ShowData);
                    MyDacai.SetScreen(18);//监控二级界面弹出
                    return;          //没有对应的试剂名称直接返回不再继续
                }
                else
                {
                    MyDacai.AnimationPlayFrame(18, 22, 1);     //缺失试剂
                    MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
                }
            }
            //循环19个缸 筛选出水洗或者流水多少个  在哪个位置
            for (uint8_t i = 0; i < 19; i++)
            {
                if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"流水"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗1"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗2")) \

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗3"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗4"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗5"))
    				)
				{
                WaterFa[Water_Num] = i;      //记录水缸在哪个位置
                Water_Num++;               //水缸数自加1
            }
        }
        //循环已经运行的染色流程
        for (uint8_t Cri = 0; Cri < RunALL; Cri++)
        {
            if (MyProgRun[Cri].progNum == 0)    //如果运行程序号为0
            {
                //做一个循环，判断进缸在哪个位置，从进缸开始
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"进缸"))
                    {
                        //先判断是否被占用
                        if (MyZhan[i].Zhan)     //被占用
                        {
                            //监控界面2 控件104 显示状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"进缸被占用！");
                            return;
                        }
                        MyProgRun[Cri].nowGang = i;                     //进缸位置
                        IN_Gang_Num = i;
                        MyDacai.AnimationPlayFrame(2, 1 + i, 1);              //进缸染色变化
                        MyDacai.SetTextValue(2, 57 + i, (uint8_t*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.Name);
                        MyRanseMsg.OneDayRunNum++;       //总运行架数++
                        MyProgRun[Cri].serial = MyRanseMsg.OneDayRunNum;//运行的序号
                        MyZhan[i].Zhan = MyProgRun[Cri].serial;           //进缸占用
                        break;
                    }
                    else if (i == 19)     //如果没有进缸则提示警告
                    {
                        //监控界面2 控件104 显示状态 
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"没有进缸！");
                        return;
                    }
                }
                MyProgRun[Cri].progNum = Ran_num; //要运行的程序几（总计20套）
                MyProgRun[Cri].allStep = MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount;  //总计多少步
                MyProgRun[Cri].nowStep = 0;        //现在步数为0
                MyProgRun[Cri].chexiao = 0;      //撤销为0
                MyProgRun[Cri].paused = 0;       //暂停为0
                MyProgRun[Cri].ChaoShi = 0;      //超时为0
                MyProgRun[Cri].nowDelay = 0;
                MyProgRun[Cri].timeAdd = 0;
                MyProgRun[Cri].timeAll = MyRanseMsg.MyProg[Ran_num - 1].ProgData.TimeAll;   //本程序的总时间
                MyProgRun[Cri].lastStep.LiYe = 0;
                MyProgRun[Cri].lastStep.SHuai = 0;
                //创建完成以后  循环一下看看有几个程序在运行  然后有几个就显示几个撤销
                for (uint8_t i = 0; i < RunALL; i++)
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
                // 将本程序的整个流程缸使用的状态先清0
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    MyProgRun[Cri].UseGang[i] = 0;
                }
                //监控界面2 控件104 显示状态 
                MyDacai.SetTextValue(18, 2, (uint8_t*)"已运行");
                My485_uart6.Light(0x02); //创建任务显示绿色
                MyDacai.SetScreen(2);  //切换到监控状态详情
                JINGANG_DENG(1);                   //Start按键灯灭
                Modify_flag = 1;                //表示有程序创建
                Power_Pro_Num = 1;
                break;
            }
        }
    }
    else if (Ran_num == 21)
    {
        //循环判断是否缸位信息都匹配
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount; i++)
            {
                for (uint8_t j = 0; j < GangALL; j++)  //循环19个缸
                {
                    if (!strcmp((char*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Name, (char*)MyGang.GangData[j].Name))
                    {
                        Reag_Y[i] = 0x00;
                        //判断缸位是否一致
                        if (MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Gang == (j + 1))//缸位号也一样不做处理
                        {

                        }
                        else
                        {
                            MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[i].Gang = j + 1;
                        }
                        break;
                    }
                    else
                    {
                        Reag_Y[i] = i + 1;
                    }
                }
            }
            //提示框中提示缺少染色试剂
            for (uint8_t i = 0; i < MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount; i++)
            {
                if (Reag_Y[i])
                {
                    //监控界面2 控件104 显示状态 
                    MyDacai.AnimationPlayFrame(18, 22, 0);     //缺失试剂
                    MyRanseMsg.SHowReagList(ShowData, (uint8_t*)"缺少试剂", (uint8_t*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepList[Reag_Y[i] - 1].Name);
                    MyDacai.SetTextValue(18, 2, (uint8_t*)ShowData);
                    MyDacai.SetScreen(18);//监控二级界面弹出
                    return;          //没有对应的试剂名称直接返回不再继续
                }
                else
                {
                    MyDacai.AnimationPlayFrame(18, 22, 1);     //缺失试剂
                    MyDacai.SetTextValue(18, 2, (uint8_t*)"染色信息");
                }
            }
            //循环19个缸 筛选出水洗或者流水多少个  在哪个位置
            for (uint8_t i = 0; i < 19; i++)
            {
                if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"流水"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗1"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗2")) \

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗3"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗4"))\

                    || (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"水洗5"))
    				)
				{
                WaterFa[Water_Num] = i;      //记录水缸在哪个位置
                Water_Num++;               //水缸数自加1
            }
        }
        //循环已经运行的染色流程
        for (uint8_t Cri = 0; Cri < RunALL; Cri++)
        {
            if (MyProgRun[Cri].progNum == 0)    //如果运行程序号为0
            {
                //做一个循环，判断进缸在哪个位置，从进缸开始
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    if (!strcmp((char*)MyRanseMsg.MyGang.GangData[i].Name, (char*)"进缸"))
                    {
                        //先判断是否被占用
                        if (MyZhan[i].Zhan)     //被占用
                        {
                            //监控界面2 控件104 显示状态 
                            MyDacai.SetTextValue(18, 2, (uint8_t*)"进缸被占用！");
                            return;
                        }
                        MyProgRun[Cri].nowGang = i;                     //进缸位置
                        IN_Gang_Num = i;
                        MyDacai.AnimationPlayFrame(2, 1 + i, 1);              //进缸染色变化
                        MyDacai.SetTextValue(2, 57 + i, (uint8_t*)MyRanseMsg.MyProg[Ran_num - 1].ProgData.Name);
                        MyRanseMsg.OneDayRunNum++;       //总运行架数++
                        MyProgRun[Cri].serial = MyRanseMsg.OneDayRunNum;//运行的序号
                        MyZhan[i].Zhan = MyProgRun[Cri].serial;           //进缸占用
                        break;
                    }
                    else if (i == 19)     //如果没有进缸则提示警告
                    {
                        //监控界面2 控件104 显示状态 
                        MyDacai.SetTextValue(18, 2, (uint8_t*)"没有进缸！");
                        return;
                    }
                }
                MyProgRun[Cri].progNum = Ran_num; //要运行的程序几（总计20套）
                MyProgRun[Cri].allStep = MyRanseMsg.MyProg[Ran_num - 1].ProgData.StepCount;  //总计多少步
                MyProgRun[Cri].nowStep = 0;        //现在步数为0
                MyProgRun[Cri].chexiao = 0;      //撤销为0
                MyProgRun[Cri].paused = 0;       //暂停为0
                MyProgRun[Cri].ChaoShi = 0;      //超时为0
                MyProgRun[Cri].nowDelay = 0;
                MyProgRun[Cri].timeAdd = 0;
                MyProgRun[Cri].timeAll = MyRanseMsg.MyProg[Ran_num - 1].ProgData.TimeAll;   //本程序的总时间
                MyProgRun[Cri].lastStep.LiYe = 0;
                MyProgRun[Cri].lastStep.SHuai = 0;
                //创建完成以后  循环一下看看有几个程序在运行  然后有几个就显示几个撤销
                for (uint8_t i = 0; i < RunALL; i++)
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
                // 将本程序的整个流程缸使用的状态先清0
                for (uint8_t i = 0; i < GangALL; i++)
                {
                    MyProgRun[Cri].UseGang[i] = 0;
                }
                //监控界面2 控件104 显示状态 
                MyDacai.SetTextValue(18, 2, (uint8_t*)"已运行");
                My485_uart6.Light(0x02); //创建任务显示绿色
                MyDacai.SetScreen(2);  //切换到监控状态详情
                JINGANG_DENG(1);                   //Start按键灯灭
                Modify_flag = 1;                //表示有程序创建
                Power_Pro_Num = 1;
                break;
            }
        }
    }
    else   //如果没有开启自动染色则跳转界面到监控状态详情
    {
        MyDacai.SetScreen(18);  //切换到监控状态详情
    }
}
}
/****************************************************
*染色界面测试函数  Root2
*X轴复位   Y轴复位   Z轴复位
*水阀  流量阀  快捷键
*X轴编码器   Y轴编码器   Z轴编码器
******************************************************/
void RanseMsg::RanseIN_Test(void)
{
    //首先判断是否在root2界面
    if (Roor1_Flag == 2 && !Modify_flag)
    {
        //查询X轴复位
        MOT[MOTX].AskMotStaFlag = 0;
        MOT[MOTX].ASKMotState(IN_state, 0x00, 0x00);
        delay_ms(200);    //延时10ms判断状态
        if (MOT[MOTX].Rst)
        {
            MyDacai.AnimationPlayFrame(12, 1, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 1, 0);
        }
        //查询Y轴复位
        MOT[MOTY].AskMotStaFlag = 0;
        MOT[MOTY].ASKMotState(IN_state, 0x00, 0x00);
        delay_ms(200);    //延时10ms判断状态
        if (MOT[MOTY].Rst)
        {
            MyDacai.AnimationPlayFrame(12, 2, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 2, 0);
        }
        //查询Z轴复位
        MOT[MOTZ].AskMotStaFlag = 0;
        MOT[MOTZ].ASKMotState(IN_state, 0x00, 0x00);
        delay_ms(200);    //延时10ms判断状态
        if (MOT[MOTZ].Rst)
        {
            MyDacai.AnimationPlayFrame(12, 3, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 3, 0);
        }
        //水阀溢出
        delay_ms(10);    //延时10ms判断状态
        if (!SX_FUZI_IN)
        {
            MyDacai.AnimationPlayFrame(12, 4, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 4, 0);
        }
        //流量阀
        delay_ms(10);    //延时10ms判断状态
        if (!SHUILIU_IN)
        {
            MyDacai.AnimationPlayFrame(12, 5, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 5, 0);
        }
        //快捷键
        delay_ms(10);    //延时10ms判断状态
                         //		if(!KEY_JinGang)                    //判断点胶针是否放上
                         //		{
                         //			MyDacai.AnimationPlayFrame(12,6,1);
                         //		}	
                         //    else
                         //		{
                         //			MyDacai.AnimationPlayFrame(12,6,0);
                         //		}	
                         //x轴编码器 //查询编码器的值
        MOT[MOTX].AskMotStaFlag = 0;
        MOT[MOTX].ASKMotState(CodeVl, 0x00, 0x00);
        MyDacai.SetTextValue(12, 7, MOT[MOTX].Code);
        delay_ms(200);
        //y轴编码器
        MOT[MOTY].AskMotStaFlag = 0;
        MOT[MOTY].ASKMotState(CodeVl, 0x00, 0x00);//查询编码器的值
        MyDacai.SetTextValue(12, 8, MOT[MOTY].Code);
        delay_ms(200);
        //z轴编码器//查询编码器的值
        MOT[MOTZ].AskMotStaFlag = 0;
        MOT[MOTZ].ASKMotState(CodeVl, 0x00, 0x00);
        MyDacai.SetTextValue(12, 9, MOT[MOTZ].Code);
        delay_ms(200);
        //试剂1水阀浮子
        delay_ms(100);    //延时10ms判断状态
        if (!SJ_FUZI_IN)                    //试剂1浮球
        {
            MyDacai.AnimationPlayFrame(12, 29, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 29, 0);
        }
        //试剂2水阀浮子
        delay_ms(100);    //延时10ms判断状态
        if (!JIAGANG_IN)                    //试剂2浮球
        {
            MyDacai.AnimationPlayFrame(12, 30, 1);
        }
        else
        {
            MyDacai.AnimationPlayFrame(12, 30, 0);
        }
    }
}
/****************************************************
*断电继续函数
*断电保存的是每个程序的运行程序号，所在缸位，运行到步骤几
*断电继续时应该判断缸位的精确性，如果是精确的判断下一步然后将其占用
******************************************************/
void RanseMsg::Power_ON_Continue(void)
{
    SHUIXI_JINSHUI(0);    //开水阀
                    //循环查询掉电时存的程序数据
                    //每3次循环
    for (uint8_t i = 0; i < 42; i += 3)
    {
        if ((PD_Data[i] > 0) && (PD_Data[i] < 21))       //有程序编号代表有程序
        {
            MyRanseMsg.OneDayRunNum++;
            MyProgRun[i / 3].serial = i / 3 + 1;           //运行程序号
            MyProgRun[i / 3].progNum = PD_Data[i];     //运行的染色程序号
            MyProgRun[i / 3].allStep = MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.StepCount;    //要运行的总步数
            MyProgRun[i / 3].nowStep = PD_Data[i + 1];   //运行的当前步数
            MyProgRun[i / 3].nowGang = PD_Data[i + 2];    //当前所在缸位
            MyProgRun[i / 3].chexiao = 0;      //撤销为0
            MyProgRun[i / 3].paused = 0;       //暂停为0
            if (!strcmp((char*)MyRanseMsg.MyGang.GangData[MyProgRun[i / 3].nowGang].Name, (char*)"进缸"))
            {
                MyProgRun[i / 3].nowDelay = 1;  //现在倒计时的数据
            }
            else
            {
                MyProgRun[i / 3].nowDelay = MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.StepList[PD_Data[i + 1] - 1].Time;  //现在倒计时的数据
            }
            MyProgRun[i / 3].timeAll = MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.TimeAll;   //本程序的总时间
            MyZhan[MyProgRun[i / 3].nowGang].Zhan = MyProgRun[i / 3].serial;     //本缸位占用
            MyZhan[MyProgRun[i / 3].nowGang].InUse = MyProgRun[i / 3].serial;   //自己的缸位也先自己占用
            MyDacai.AnimationPlayFrame(2, 1 + MyProgRun[i / 3].nowGang, 1);   //显示占用的缸位
            MyDacai.SetTextValue(2, 85 + MyProgRun[i / 3].nowGang, (uint8_t*)MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.Name);
            Power_Pro_Num = 1;
        }
        else
        {
            break;
        }
    }
    //判断有没有精确的步骤
    for (uint8_t i = 0; i < 42; i += 3)
    {
        if ((PD_Data[i] > 0) && (PD_Data[i] < 21))       //有程序编号代表有程序
        {
            if (MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.StepList[PD_Data[i + 1] - 1].Mode == 2) //当前步骤是精确的
            {
                //判断下一步试剂名是什么，寻找下部没有被占用的缸位
                //循环19个缸 筛选位置
                for (uint8_t a = 0; a < 19; a++)
                {
                    if ((!strcmp((char*)MyRanseMsg.MyGang.GangData[a].Name, (char*)MyRanseMsg.MyProg[PD_Data[i] - 1].ProgData.StepList[PD_Data[i + 1]].Name)))
                    {
                        //有相同的试剂名 判断是否被占用
                        if (MyZhan[a].Zhan || MyZhan[a].InUse)   //被占用
                        {
                        }
                        else
                        {
                            MyZhan[a].Zhan = MyProgRun[i / 3].serial;
                            MyZhan[a].InUse = MyProgRun[i / 3].serial;
                            break;
                        }
                    }
                }
            }
        }
    }
    //撤销显示
    for (uint8_t i = 0; i < RunALL; i++)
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
    Modify_flag = 1;
}

/****************************************************************
*网络发送缸位数据
*void Net_GangData(u16 Usernum,u16 EquipNum,u16 FipianNum);               //网络发送缸位数据
*
*****************************************************************/
void RanseMsg::Net_GangData(u16 Usernum, u16 EquipNum, u16 FipianNum)               //网络发送缸位数据
{
    uint16_t Longth = 0;                   //发送的数据长度
    uint8_t NetGang[1000];                 //缸位数据
    uint8_t Num;                         //缸位数据
    NetGang[Longth++] = '{';
    NetGang[Longth++] = '0';
    NetGang[Longth++] = ',';
    //客户编号
    NetGang[Longth++] = 'U';
    NetGang[Longth++] = 's';
    NetGang[Longth++] = 'e';
    NetGang[Longth++] = 'r';
    NetGang[Longth++] = Usernum / 10000 + 0x30;      //万位
    NetGang[Longth++] = Usernum % 10000 / 1000 + 0x30;  //千
    NetGang[Longth++] = Usernum % 1000 / 100 + 0x30;    //百
    NetGang[Longth++] = Usernum % 100 / 10 + 0x30;      //十
    NetGang[Longth++] = Usernum % 10 + 0x30;          //个
    NetGang[Longth++] = ',';
    //设备编号
    NetGang[Longth++] = 'E';
    NetGang[Longth++] = '6';
    NetGang[Longth++] = 'P';
    NetGang[Longth++] = 'L';
    NetGang[Longth++] = 'U';
    NetGang[Longth++] = 'S';
    NetGang[Longth++] = EquipNum / 10000 + 0x30;      //万位
    NetGang[Longth++] = EquipNum % 10000 / 1000 + 0x30;  //千
    NetGang[Longth++] = EquipNum % 1000 / 100 + 0x30;    //百
    NetGang[Longth++] = EquipNum % 100 / 10 + 0x30;      //十
    NetGang[Longth++] = EquipNum % 10 + 0x30;          //个
    NetGang[Longth++] = ',';
    //将缸的所有数据都给数组
    for (uint8_t i = 0; i < 19; i++)
    {
        NetGang[Longth++] = 'G';
        Num = i + 1;
        if (Num < 10)
        {
            NetGang[Longth++] = Num + 0x30;
        }
        else
        {
            NetGang[Longth++] = Num / 10 + 0x30;
            NetGang[Longth++] = Num % 10 + 0x30;
        }
        NetGang[Longth++] = ':';
        for (uint8_t j = 0; j < 12; j++)            //缸的试剂名给数组
        {
            if (MyRanseMsg.MyGang.GangData[i].Name[j] != 0x00)
            {
                NetGang[Longth++] = MyRanseMsg.MyGang.GangData[i].Name[j];
            }
            else
            {
                NetGang[Longth++] = ',';
                break;
            }
        }
    }
    NetGang[Longth++] = 0xB7;
    NetGang[Longth++] = 0xE2;
    NetGang[Longth++] = 0xC6;
    NetGang[Longth++] = 0xAC;
    NetGang[Longth++] = 0xCA;
    NetGang[Longth++] = 0xFD;
    NetGang[Longth++] = 0xC1;
    NetGang[Longth++] = 0xBF;
    NetGang[Longth++] = ':';
    NetGang[Longth++] = FipianNum / 10000 + 0x30;      //万位
    NetGang[Longth++] = FipianNum % 10000 / 1000 + 0x30;  //千
    NetGang[Longth++] = FipianNum % 1000 / 100 + 0x30;    //百
    NetGang[Longth++] = FipianNum % 100 / 10 + 0x30;      //十
    NetGang[Longth++] = FipianNum % 10 + 0x30;          //个
    NetGang[Longth++] = '}';
    RS_485_TX3_ENABLE();
    My485_uart3.Write(NetGang, Longth);
}

/*******************************************************************************
*运行列表
*运行的设备信息   设备编号  运行信息   片数
*void NetRun_Data(u16 Usernum,u16 EquipNum,uint8_t Num,ProgRun_Str *Run,u16 FipianNum);  
********************************************************************************/
void RanseMsg::NetRun_Data(u16 Usernum, u16 EquipNum, uint8_t Num, ProgRun_Str * Run, u16 FipianNum)
{
    uint16_t Longth = 0;                   //发送的数据长度
    uint8_t NetRun[1000];               //缸位数据

    NetRun[Longth++] = '{';
    NetRun[Longth++] = '1';
    NetRun[Longth++] = ',';
    //客户编号
    NetRun[Longth++] = 'U';
    NetRun[Longth++] = 's';
    NetRun[Longth++] = 'e';
    NetRun[Longth++] = 'r';
    NetRun[Longth++] = Usernum / 10000 + 0x30;      //万位
    NetRun[Longth++] = Usernum % 10000 / 1000 + 0x30;  //千
    NetRun[Longth++] = Usernum % 1000 / 100 + 0x30;    //百
    NetRun[Longth++] = Usernum % 100 / 10 + 0x30;      //十
    NetRun[Longth++] = Usernum % 10 + 0x30;          //个
    NetRun[Longth++] = ',';
    //设备编号
    NetRun[Longth++] = 'E';
    NetRun[Longth++] = '6';
    NetRun[Longth++] = 'P';
    NetRun[Longth++] = 'L';
    NetRun[Longth++] = 'U';
    NetRun[Longth++] = 'S';
    NetRun[Longth++] = EquipNum / 10000 + 0x30;      //万位
    NetRun[Longth++] = EquipNum % 10000 / 1000 + 0x30;  //千
    NetRun[Longth++] = EquipNum % 1000 / 100 + 0x30;    //百
    NetRun[Longth++] = EquipNum % 100 / 10 + 0x30;      //十
    NetRun[Longth++] = EquipNum % 10 + 0x30;          //个
    NetRun[Longth++] = ',';
    //架子ID
    NetRun[Longth++] = Num / 10 + 0x30;
    NetRun[Longth++] = Num % 10 + 0x30;
    NetRun[Longth++] = ',';
    //程序名称
    for (uint8_t i = 0; i < 12; i++)
    {
        if (MyProg[Run->progNum - 1].ProgData.Name[i] != 0x00)
        {
            NetRun[Longth++] = MyProg[Run->progNum - 1].ProgData.Name[i];
        }
        else
        {
            NetRun[Longth++] = ',';
            break;
        }
    }
    //站点位置
    NetRun[Longth++] = (Run->nowGang + 1) / 10 + 0x30;
    NetRun[Longth++] = (Run->nowGang + 1) % 10 + 0x30;
    NetRun[Longth++] = ',';
    //步骤时间
    NetRun[Longth++] = (Run->nowDelay / 60) / 10 + 0x30;
    NetRun[Longth++] = (Run->nowDelay / 60) % 10 + 0x30;
    NetRun[Longth++] = ':';
    NetRun[Longth++] = (Run->nowDelay % 60) / 10 + 0x30;
    NetRun[Longth++] = (Run->nowDelay % 60) % 10 + 0x30;
    NetRun[Longth++] = ',';
    //总时间
    NetRun[Longth++] = (Run->timeAll / 60) / 10 + 0x30;
    NetRun[Longth++] = (Run->timeAll / 60) % 10 + 0x30;
    NetRun[Longth++] = ':';
    NetRun[Longth++] = (Run->timeAll % 60) / 10 + 0x30;
    NetRun[Longth++] = (Run->timeAll % 60) % 10 + 0x30;
    NetRun[Longth++] = ',';
    //封片数量
    NetRun[Longth++] = FipianNum / 10000 + 0x30;      //万位
    NetRun[Longth++] = FipianNum % 10000 / 1000 + 0x30;  //千
    NetRun[Longth++] = FipianNum % 1000 / 100 + 0x30;    //百
    NetRun[Longth++] = FipianNum % 100 / 10 + 0x30;      //十
    NetRun[Longth++] = FipianNum % 10 + 0x30;          //个
    NetRun[Longth++] = '}';
    RS_485_TX3_ENABLE();
    My485_uart3.Write(NetRun, Longth);                 //运行信息
}

/***************************************************************
*历史信息
*历史运行的信息   设备号 和历史结构体
*void NetHistory_Data(u16 Usernum,u16 EquipNum,History_Str *His);
****************************************************************/
void RanseMsg::NetHistory_Data(u16 Usernum, u16 EquipNum, History_Str * His)
{
    uint16_t Longth = 0;                   //发送的数据长度
    uint8_t NetHis[1000];               //缸位数据

    NetHis[Longth++] = '{';
    NetHis[Longth++] = '2';
    NetHis[Longth++] = ',';
    //客户编号
    NetHis[Longth++] = 'U';
    NetHis[Longth++] = 's';
    NetHis[Longth++] = 'e';
    NetHis[Longth++] = 'r';
    NetHis[Longth++] = Usernum / 10000 + 0x30;      //万位
    NetHis[Longth++] = Usernum % 10000 / 1000 + 0x30;  //千
    NetHis[Longth++] = Usernum % 1000 / 100 + 0x30;    //百
    NetHis[Longth++] = Usernum % 100 / 10 + 0x30;      //十
    NetHis[Longth++] = Usernum % 10 + 0x30;          //个
    NetHis[Longth++] = ',';
    //设备编号
    NetHis[Longth++] = 'E';
    NetHis[Longth++] = '6';
    NetHis[Longth++] = 'P';
    NetHis[Longth++] = 'L';
    NetHis[Longth++] = 'U';
    NetHis[Longth++] = 'S';
    NetHis[Longth++] = EquipNum / 10000 + 0x30;      //万位
    NetHis[Longth++] = EquipNum % 10000 / 1000 + 0x30;  //千
    NetHis[Longth++] = EquipNum % 1000 / 100 + 0x30;    //百
    NetHis[Longth++] = EquipNum % 100 / 10 + 0x30;      //十
    NetHis[Longth++] = EquipNum % 10 + 0x30;          //个
    NetHis[Longth++] = ',';
    //封片数量
    NetHis[Longth++] = His->WRKNUM / 1000 + 0x30;
    NetHis[Longth++] = His->WRKNUM % 1000 / 100 + 0x30;
    NetHis[Longth++] = His->WRKNUM % 100 / 10 + 0x30;
    NetHis[Longth++] = His->WRKNUM % 10 + 0x30;
    NetHis[Longth++] = ',';
    //染色架数
    NetHis[Longth++] = His->WRKJNUM / 100 + 0x30;
    NetHis[Longth++] = His->WRKJNUM % 100 / 10 + 0x30;
    NetHis[Longth++] = His->WRKJNUM % 10 + 0x30;
    NetHis[Longth++] = ',';
    //制片时间
    NetHis[Longth++] = His->YEAR / 10 + 0x30;
    NetHis[Longth++] = His->YEAR % 10 + 0x30;
    NetHis[Longth++] = '/';
    NetHis[Longth++] = His->MONTH / 10 + 0x30;
    NetHis[Longth++] = His->MONTH % 10 + 0x30;
    NetHis[Longth++] = '/';
    NetHis[Longth++] = His->DATE / 10 + 0x30;
    NetHis[Longth++] = His->DATE % 10 + 0x30;
    NetHis[Longth++] = '}';
    RS_485_TX3_ENABLE();
    My485_uart3.Write(NetHis, Longth);                 //运行信息
}

void RanseMsg::WarningClear(uint8_t motor)//消除报警
{
    switch (WarnClearStep)
    {
        case 1://解除故障
            {
                MOT[motor].SetMotDzFlag = 0;
                MOT[motor].SetMotDZ(DZMSat, 0x01, 0x08);   //2030
                WarnClearStep++;
                break;
            }
        case 2://解除故障
            {
                if (MOT[motor].SetMotDzSucFlag == 1)
                {
                    MOT[motor].SetMotDzFlag = 0;
                    MOT[motor].SetMotDZ(DZMSat, 0x01, 0x01); //2030
                    WarnClearStep++;
                }
                else
                {
                    MOT[motor].SetMotDZ(DZMSat, 0x01, 0x08);
                }
                break;
            }
        case 3:
            {
                if (MOT[motor].SetMotDzSucFlag == 1)//消除后
                {
                    WarnClearStep = 0xFF;
                }
                else
                {
                    MOT[motor].SetMotDZ(DZMSat, 0x01, 0x01);
                }
                break;
            }
        default: break;
    }
    if (WarnClearStep == 0xFF)//解除报警成功
    {
        delay_ms(1000);
        if (UpDown == 0xFE)       //后退上升有错误  消除错误
        {
            if (UpDown_ER < 13)//X轴报故障
                UpDown = 1;
            if (UpDown_ER > 13)//Z轴报故障
                UpDown = 13;
            UpDown_ER = 0xFF;
        }
        else if (Goto == 0xFE)   //去抓有错误  消除错误
        {
            if (Goto_ER < 14)//X轴报故障
                UpDown = 0xA5;
            else if (Goto_ER < 24)//X轴报故障
                Goto = 14;
            else
                Goto = 24;
            Goto_ER = 0xFF;
        }
        else if (MyRanseMsg.Move == 0xFE)  //去放动作错误   消除错误
        {
            if (MyRanseMsg.Move_ER < 13)   //Z轴起来时错误
                MyRanseMsg.Move = 1;
            else if (MyRanseMsg.Move_ER < 24)
                MyRanseMsg.Move = 13;
            else if (MyRanseMsg.Move_ER < 34)
                MyRanseMsg.Move = 23;
            else if (MyRanseMsg.Move_ER < 49)
                MyRanseMsg.Move = 38;
            else
                MyRanseMsg.Move = 49;
            MyRanseMsg.Move_ER = 0xFF;
        }
        else if (Xytest == 0xFE)  //XY走位错误  消除错误
        {
            Xytest = 1;//重新走
        }
        else if (Xytest1 == 0xFE)  //XY走位错误  消除错误
        {
            Xytest1 = 1;//重新走
        }
        else if (Zwok == 0xFE)    //抓取时，Z轴下降错误
        {
            Zwok = 1;   //解除警报重新走
        }
        else if (Zrst == 0xFE)    //Z轴复位时发生的错
        {
            Zrst = 1;           //解除警报重新走
        }
        else if (Yrst == 0xFE)    //Y轴复位时发生的错
        {
            Yrst = 1;           //解除警报重新走
        }
        else if (Xrst == 0xFE)    //X轴复位时发生的错
        {
            Xrst = 1;           //解除警报重新走
        }
        WarnMoto = 0;
        XYZMOTOEFlag = 1;             //XYZ电机故障标志位
        WarnClearStep = 0xFE;
    }
}
