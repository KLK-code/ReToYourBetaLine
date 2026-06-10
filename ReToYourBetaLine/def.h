#pragma once

// -------------------- 数据设计 --------------------

/*
* 窗口的长宽
* lenth 输出的背景图（窗口）的长度
* width 输出的背景图（窗口）的宽度
* 喵娘提示：const 变量默认是内部链接，放在头文件里是安全的喵！
*/
const double lenth = 1920;
const double width = 1080;


//存储字体样式的结构体(颜色的16进制代码，字体大小，字体的x坐标，字体的y坐标)
struct Type
{
    int color;  // 字体颜色
    int style;  // 字体样式
    int x;  // 字体的x坐标
    int y;  // 字体的y坐标

    /*
    负责人: 小林
    功能: ini_type: 加载字体样式
    参数: void
    返回值: void
    */
    void ini_type(int the_color, int the_style, int the_x, int the_y)
    {
        color = the_color;
        style = the_style;
        x = the_x;
        y = the_y;
    }
};

/*
*
* 声明主界面鼠标状态枚举
* 此枚举会在主界面showMenuView中调用
* MMenuMSate:主界面的鼠标状态
* MainMenu 主菜单，即当前鼠标状态下界面会处在在主菜单下
* StartGame 开始新游戏，即当前鼠标状态下界面会跳转到开始新游戏的界面里
* ContinueGame 继续游戏 同理，会跳转到继续游戏的界面里
* QAQ 抽卡
* Archive 保存存档界面
* Stuff 制作人员信息
* Setting 设置界面
* Exite 退出
*
*/
typedef enum {
    MainMenu, //主菜单 
    StartGame, // 开始游戏
    ContinueGame, // 继续游戏 
    QAQ, // 抽卡 
    Archive,  // 保存存档界面
    Stuff, // 制作人员
    Setting, // 设置界面
    Exite // 退出
}MMenuMState;


// -------------存档---------------

//存档结构体
struct archive {
    int page_cnt; // 当前页面进度
    int txt_cnt; // 当前文本进度
    int gachaChance; // 当前抽卡机会数
    bool goods; // 当前道具是否持有
    void load(int page, int txt, bool good)
    {
        page_cnt = page;
        txt_cnt = txt;
        goods = good;
    }
};

// 声明加载存档界面鼠标状态枚举
// 逻辑与上面的枚举一致
// 在继续游戏界面（加载存档界面中使用）
typedef enum {
    Smenu, // 保持在读取（保存）存档的界面
    Save1, // 存档1
    Save2, // 存档2
    Save3, // 存档3
    Save4, // 存档4
    returnMmunu // 返回主菜单
}LSVState;

// 声明保存存档面鼠标状态枚举
typedef enum {
    STView,
    returnMmunu1 // 返回主菜单
}STVState;

// 游戏设置结构体
struct GameSettings {
    int volume;                    // 音量 (0-100)
    int textSpeed;                 // 文本显示速度 (1-5)
};

// ---------------------------------------------------------
//  全局变量声明区域 (extern)
//  主人，这里只是告诉编译器这些变量在别的地方定义了，
//  不要在这里分配内存哦，否则会打架的喵！
// ---------------------------------------------------------

extern struct GameSettings gameSettings;
extern struct archive player;
extern struct archive currentSave[4];
extern MMenuMState mmstate;
extern LSVState loadSaveviewState;
extern STVState stvsate;
extern int page_cnt;	//当前页面进度
extern int txt_cnt;	    //当前文本进度
extern int goods;		//当前道具持有
extern int max[15];     //第下标页有几句话
extern int cnt;

// 有没有问题
// 没有问题