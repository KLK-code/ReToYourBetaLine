#pragma once


// -------------------- service --------------------

/*
* 传入三个参数，文本文件地址，读取的行数，存入的宽字符数组
实现将指定文本文件的指定行读入指定宽字符数组
*/
void loadfile(const wchar_t filename[255], int len, wchar_t* outfile);



/*
    负责人: 现实的延续
    功能: 处传传入存档编号
        保存游戏存档，将存档保存到对应的文件中
   参数: int 处传入参数：存档编号
   返回值: void
*/
bool saveGame(int saveId);
/*
    负责人: 现实的延续
    功能: 处传传入存档编号
        加载游戏存档，将对应的文件中的存档加载好
   参数: int 处传入参数：存档编号
   返回值: void
*/
bool loadSave(int saveId);

/*
    负责人: 现实的延续
    功能:加载游戏
         根据鼠标左键点击位置判断加载到哪个存档
   参数: void
   返回值: void
*/

void loadGame();


// 负责人：凉雨
// 功能：设置系统音量
// 参数：int volume - 音量值(0-100)
// 返回值：void
void setSystemVolume(int volume);

// -------------------- service --------------------

