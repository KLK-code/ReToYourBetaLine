#pragma once
#include <graphics.h>
#include "def.h"
// -------------------- view --------------------

// 图片与字符输出函数

//drewAlpha函数，一般情况不要使用
void drawAlpha(int  picture_x, int picture_y, IMAGE* picture); //x为载入图片的X坐标，y为Y坐标

/*
    负责人: 小林
    功能: puttxt(wchar_t txt[255], struct Type temp, const wchar_t fornt[255]);
    传入三个参数，分别是要输出的文字，文字样式结构体，字体名称
    参数: wchar_t txt[255], struct Type temp, const wchar_t fornt[255]
    返回值: void
*/
void puttxt(wchar_t txt[255], struct Type temp, const wchar_t fornt[255]);


// ---------------游戏主菜单----------------


/*
    负责人: 现实的延续
    功能: 处理主界面的鼠标消息
    while（peekmessage）{
        根据用户使用鼠标左键点击的按钮进行对应处理
           鼠标在不同区域点击左键会切换至不同状态
           MainMenu：    鼠标状态切换为 MainMenu （主菜单界面）
           StartGame    鼠标状态切换为 StartGame （开始游戏）
           ContinueGame 鼠标状态切换为 ContinueGame （继续游戏）
           QAQ          鼠标状态切换为 QAQ(抽卡)
           Archive      鼠标状态切换为 Archive (存档)
           Stuff        鼠标状态切换为 Stuff (制作人员)
           Setting      鼠标状态切换为 Setting (设置)
           Exite        鼠标状态切换为 Exite (退出)
    }
   参数: void
   返回值: void
*/

void MainMenuMouseEvent();

/*
    负责人: 现实的延续
    功能: showMenuView(); 展示选项, 玩家可以在这里选择进入游戏, 进入设置 或退出游戏等等
        while(1){
            1. 展示选项
            2. 用户输入
            3. 根据用户使用鼠标左键点击的按钮进行对应处理
                调用MainMenuMouseEvent();进行判断
                鼠标状态为 MainMenu：没有点击到对应区域，界面保持在主界面
                鼠标状态为 StartGame（界面显示为开始游戏）： 点击开始游戏，调用开始游戏函数start();
                鼠标状态为 ContinueGame（界面显示为继续游戏）： 点击继续游戏，调用showLoadSaveView();
                鼠标状态为 QAQ （界面显示为抽卡）： 点击抽卡，调用void showGachaView(struct archive* player);
                鼠标状态为 Archive（界面显示为存档）：  点击存档，调用void SaveGameview();
                鼠标状态为 Stuff （开始界面显示为制作人员）： 点击制作人员，调用void showStaffView();
                鼠标状态为 Setting（开始界面显示为设置）： 点击设置，调用
                鼠标状态为 Exite （开始界面显示为退出）： 调用exit(0);
        }    
    参数: void
    返回值: void
*/
void showMenuView();


/*
    负责人: 小林
    功能: loadMenuView(); 主界面加载动画
        for (int i = 0; i < 25; i++){
        绘制主界面背景图
        同时更具 i 的变化来改变按钮以及标题的位置
    }
    参数: void
    返回值: void
*/
void loadMenuView();


/*
    负责人: 小林
    功能: loadandPutmzsm(); 免责声明加载动画
        loadimage免责声明图片
        Sleep(500);
        不断加载并输出不同灰度的免责声明的界面形成动画效果
    参数: void
    返回值: void
*/
void loadandPutmzsm();



// ---------------游戏主菜单----------------

//--------------开始游戏---------------
/*
    负责人: 小林
    功能: 开始游戏，鼠标点击屏幕任意非功能按钮位置加载下一个动画
    参数: void
    返回值: void
*/
void start();


/*
    负责人: 小林
    功能: 传入图片地址
         将图片做为制作人员表的背景
         用for循环做为文字滚动的逻辑
    参数: void
    返回值: void
*/
void end(const wchar_t bk[255]);





// --------------存档---------------

/*
    负责人: 现实的延续
    功能: 处理读取存档界面（继续游戏）的鼠标消息
    while（peekmessage）{
        根据用户使用鼠标左键点击的按钮进行对应处理
           鼠标在不同区域点击左键会切换至不同状态
           Save1：
           Save2:
           Save3:
           Save4:
           returnMmunu 
    }
   参数: void
   返回值: void
*/
void SaveViewMouseEvent();

/*
    负责人: 现实的延续
    功能: showLoadSaveView：调用SaveViewMouseEvent();
        根据SaveViewMouseEvent();所提供的鼠标状态来加载对应的存档或退出
   参数: void
   返回值: void
*/
void showLoadSaveView();

/*
    负责人: 现实的延续
    功能: 处理保存存档界面（继续游戏）的鼠标消息
        根据SaveViewMouseEvent();所提供的鼠标状态来加保存对应的存档或退出
   参数: void
   返回值: void
*/
void SaveGameview();

// --------------存档---------------



// ---------制作人员----------

/*
    负责人: 111
    //功能：显示制作人员界面
   参数: void
   返回值: void
*/

void showStaffView();


// ---------制作人员----------




// ---------抽卡---------

/*
    负责人: 已经走了好一会儿了
    //功能：显示抽卡界面，并调用InputBox来用户输入兑换，同时用随机数来判断用户是否抽中
   参数: void
   返回值: void
*/

void showGachaView(struct archive* player);


// ---------抽卡---------


// ---------设置----------

// 负责人：凉雨
// 功能：处理设置界面的键盘输入
// 参数：void
// 返回值：bool - 是否退出设置界面
bool processSettingInput();

// 负责人：凉雨  
// 功能：显示设置界面
// 参数：void
// 返回值：void
void showSettingView();


// 负责人：凉雨
// 功能：绘制设置界面
// 参数：const IMAGE& bgImg - 背景图片
// 返回值：void
void drawSettingInterface(const IMAGE& bgImg);


// ---------设置----------


// -------------------- view --------------------
