#include "service.h"
#include "def.h"
#include <iostream>
#include <fstream>
#include <graphics.h>
#include <conio.h>
#include <string>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")



using std::cout;
using std::endl;
using std::string;
using std::to_string;
using std::ifstream;
using std::ofstream;
using std::ios;


// 根据读取到的存档信息，加载到对应的对话界面
void loadfile(const wchar_t filename[255], int len, wchar_t* outfile)
{
    ifstream infile(filename);
    string temp;
    int cnt = 0;
    for (int i = 0; i < len; i++)
    {
        getline(infile, temp);
    }
    for (auto c : temp)
    {
        if (c >= 32 && c <= 176)
        {
            cnt += 2;
        }
        else
        {
            cnt++;
        }
    }
    const char* cstr = temp.c_str();
    MultiByteToWideChar(0, 0, cstr, temp.size(), outfile, 255);
    outfile[cnt / 2] = L'\0';
}

bool saveGame(int saveId) {
    string filename = "game" + to_string(saveId) + ".dat";
    ofstream file(filename, ios::out | ios::binary);
    if (!file) return false;
    file.write((char*)&currentSave[saveId], sizeof(archive));
    file.close();
    return 1;
}

bool loadSave(int saveId) {
    string filename = "game" + to_string(saveId) + ".dat";
    ifstream file(filename, ios::in | ios::binary);
    if (!file) {
        cout << "error" << endl;
        return 0;
    }
    file.read((char*)&currentSave[saveId], sizeof(archive));
    file.close();
    return 1;
}

void loadGame() {
    // 判断当前是存档几并加载存档
    switch (loadSaveviewState) {
    case Save1:
        loadSave(0);
        player = currentSave[0];
        loadSaveviewState = Smenu;
        break;
    case Save2:
        loadSave(1);
        player = currentSave[1];
        loadSaveviewState = Smenu;
        break;
    case Save3:
        loadSave(2);
        player = currentSave[2];
        loadSaveviewState = Smenu;
        break;
    case Save4:
        loadSave(3);
        player = currentSave[3];
        loadSaveviewState = Smenu;
        break;
    default:
        break;
    }
}

void setSystemVolume(int volume) {
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 100) {
        volume = 100;
    }
    gameSettings.volume = volume;
    //设置系统主题音量
    DWORD dwVolume = (volume * 65535) / 100;
    waveOutSetVolume(0, dwVolume | (dwVolume << 16));
    //调节时播放测试音效
    PlaySound(_T("SystemAsterisk"), NULL, SND_ALIAS | SND_ASYNC);
}

