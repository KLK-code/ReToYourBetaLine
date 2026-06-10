#include "def.h"

// ---------------------------------------------------------
//  全局变量定义区域
//  主人，真正的变量实体和初始化都在这里进行喵！
//  这个文件会被编译成 .obj，保证全局只有这一份实体。
// ---------------------------------------------------------

// 初始化游戏设置，默认音量50，文本速度3（假设的默认值，主人可以按需修改喵）
struct GameSettings gameSettings = { 50, 3 };

struct archive player;
struct archive currentSave[4];

// 初始化状态
MMenuMState mmstate = MainMenu;
LSVState loadSaveviewState = Smenu;
STVState stvsate = STView;

// 初始化计数器
int page_cnt = 0;
int txt_cnt = 0;
int goods = 0;

// 初始化数组
// 注意：数组的大小在定义时会自动匹配，或者显式写出 [15] 都可以
int max[15] = { 0, 6, 2, 18, 6, 11, 3, 13, 5, 3, 12 };

int cnt = 0;