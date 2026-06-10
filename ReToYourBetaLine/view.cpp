#include "view.h"
#include "service.h"

#include <random> 
#include <iostream>

using std::cout;
using std::endl;

// 定义需要用到的图片变量名
IMAGE bk;
IMAGE bk2;
IMAGE title1;
IMAGE title2;
IMAGE startgame;
IMAGE continuegame;
IMAGE stuff;
IMAGE T_archive;
IMAGE QAQ1;
IMAGE exitgame;
IMAGE setting;
IMAGE chat;
IMAGE e1;
IMAGE e2;
IMAGE chara_YLN1_main;
IMAGE chara_YLN1_b;
IMAGE chara_SZ_main;
IMAGE chara_SZ_b;
IMAGE chara_ai_main;
IMAGE chara_ai_b;
IMAGE choise;
IMAGE chara_YLN2_main;
IMAGE chara_YLN2_b;
IMAGE exite1;
IMAGE savebuttun;
IMAGE savebuttunb;

//文本缓冲区
wchar_t name_txt[255];
wchar_t chat_txt[255];
//消息
ExMessage chick;
ExMessage click;


//图片与字符输出函数

void drawAlpha(int  picture_x, int picture_y, IMAGE* picture) //x为载入图片的X坐标，y为Y坐标
{

	// 变量初始化
	DWORD* dst = GetImageBuffer();    // GetImageBuffer()函数，用于获取绘图设备的显存指针，EASYX自带
	DWORD* draw = GetImageBuffer();
	DWORD* src = GetImageBuffer(picture); //获取picture的显存指针
	int picture_width = picture->getwidth(); //获取picture的宽度，EASYX自带
	int picture_height = picture->getheight(); //获取picture的高度，EASYX自带
	int graphWidth = getwidth();       //获取绘图区的宽度，EASYX自带
	int graphHeight = getheight();     //获取绘图区的高度，EASYX自带
	int dstX = 0;    //在显存里像素的角标

	// 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
	for (int iy = 0; iy < picture_height; iy++)
	{
		for (int ix = 0; ix < picture_width; ix++)
		{
			int srcX = ix + iy * picture_width; //在显存里像素的角标
			int sa = ((src[srcX] & 0xff000000) >> 24); //0xAArrggbb;AA是透明度
			int sr = ((src[srcX] & 0xff0000) >> 16); //获取RGB里的R
			int sg = ((src[srcX] & 0xff00) >> 8);   //G
			int sb = src[srcX] & 0xff;              //B
			if (ix >= 0 && ix <= graphWidth && iy >= 0 && iy <= graphHeight && dstX <= graphWidth * graphHeight)
			{
				dstX = (ix + picture_x) + (iy + picture_y) * graphWidth; //在显存里像素的角标
				int dr = ((dst[dstX] & 0xff0000) >> 16);
				int dg = ((dst[dstX] & 0xff00) >> 8);
				int db = dst[dstX] & 0xff;
				draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
					| ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
					| (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
			}
		}
	}
}

void puttxt(wchar_t txt[255], struct Type temp, const wchar_t fornt[255])
{
	setbkmode(TRANSPARENT);
	settextcolor(temp.color);
	settextstyle(temp.style, 0, fornt);
	for (int i = 0; i < wcslen(txt); i++)
	{
		outtextxy(temp.x + i * temp.style, temp.y, txt[i]);
		Sleep(50);
		cout << i << endl;
		cout << wcslen(txt) << endl;
	}
}




// ---------------游戏主菜单----------------

void MainMenuMouseEvent() {
	ExMessage msg;       // 鼠标消息
	while (peekmessage(&msg)) {
		if (msg.message == WM_LBUTTONDOWN) {
			if (msg.x >= 280 && msg.x <= 420 && msg.y >= 950 && msg.y <= 1024) mmstate = StartGame;
			else if (msg.x >= 520 && msg.x <= 660 && msg.y >= 950 && msg.y <= 1024) mmstate = ContinueGame;
			else if (msg.x >= 770 && msg.x <= 900 && msg.y >= 950 && msg.y <= 1024) mmstate = Archive;
			else if (msg.x >= 1010 && msg.x <= 1150 && msg.y >= 950 && msg.y <= 1024) mmstate = QAQ;
			else if (msg.x >= 1260 && msg.x <= 1400 && msg.y >= 950 && msg.y <= 1024) mmstate = Stuff;
			else if (msg.x >= 1770 && msg.x <= 1920 && msg.y >= 0 && msg.y <= 78) mmstate = Setting;
			else if (msg.x >= 1024 && msg.x <= 1142 && msg.y >= 1030 && msg.y <= 1068)system("ffmpeg\\bin\\ffplay.exe 1111.mp4");
			else if (msg.x >= 1500 && msg.x <= 1650 && msg.y >= 950 && msg.y <= 1050) mmstate = Exite;
			else continue;
		}
	}
}

void showMenuView() {
	bool gameRunning = true;


	loadimage(&bk, L"image\\bk\\bk.png", lenth, width);
	loadimage(&bk2, L"image\\bk\\happyend.jpg", lenth, width);
	loadimage(&title1, L"image\\bk\\title1.png");
	loadimage(&title2, L"image\\bk\\title2.png");

	loadimage(&startgame, L"image\\txt\\startgame.png");
	loadimage(&continuegame, L"image\\txt\\continuegame.png");
	loadimage(&T_archive, L"image\\txt\\archive.png");
	loadimage(&QAQ1, L"image\\txt\\QAQ.png");
	loadimage(&stuff, L"image\\txt\\stuff.png");
	loadimage(&exitgame, L"image\\txt\\exit.png");
	loadimage(&setting, L"image\\txt\\setting.png");
	initgraph(lenth, width);

	loadandPutmzsm();
	loadMenuView();

	while (gameRunning) {
		DWORD start_time = GetTickCount();

		switch (mmstate) {
		case MainMenu:
			BeginBatchDraw();

			cleardevice();
			putimage(0, 0, &bk);
			drawAlpha(600, 100 - 2 * 25, &title2);
			drawAlpha(500, 200 - 2 * 25, &title1);

			drawAlpha(276, 950, &startgame);
			drawAlpha(521, 950, &continuegame);
			drawAlpha(1256, 950, &stuff);
			drawAlpha(1011, 950, &QAQ1);
			drawAlpha(766, 950, &T_archive);
			drawAlpha(1501, 950, &exitgame);
			drawAlpha(1777, 0, &setting);

			mciSendString(L"play music\\bgm.wav", 0, 0, 0);

			MainMenuMouseEvent();


			FlushBatchDraw();
			EndBatchDraw();
			break;

		case StartGame:
			mciSendString(L"close music\\bgm.wav", 0, 0, 0);

			loadSaveviewState = Smenu;
			start();
			mmstate = MainMenu;
			break;

		case ContinueGame:
			showLoadSaveView();
			break;

		case QAQ:
			showGachaView(&player);
			mmstate = MainMenu;
			break;

		case Archive:
			SaveGameview();
			mmstate = MainMenu;
			break;

		case Stuff:
			showStaffView();
			mmstate = MainMenu;
			break;

		case Setting:
			showSettingView();
			mmstate = MainMenu;
			break;

		case Exite:
			mciSendString(L"close music\\bgm.wav", 0, 0, 0);
			mciSendString(L"play music\\exit.mp3", 0, 0, 0);
			Sleep(1500);
			exit(1);
			break;
		}

		DWORD end_time = GetTickCount();
		DWORD deltat_time = end_time - start_time;
		if (deltat_time < 1000 / 144) {
			Sleep(1000 / 144 - deltat_time);
		}
	}
}

// 免责声明
void loadandPutmzsm() {
	ExMessage temp;

	//加载免责声明
	loadimage(NULL, L"image\\bk\\mz1.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz2.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz3.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz4.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz5.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz6.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz7.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz8.png", lenth, width);
	Sleep(500);
	loadimage(NULL, L"image\\bk\\mz9.png", lenth, width);
	Sleep(500);
	while (1)
	{
		getmessage(&temp, EX_MOUSE);
		if (temp.message == WM_LBUTTONDOWN)
		{
			break;
		}
	}

}

// 加载主界面函数
void loadMenuView() {
	BeginBatchDraw();
	for (int i = 0; i < 25; i++)
	{
		putimage(0, 0, &bk);

		drawAlpha(600, 100 - 2 * i, &title2);
		drawAlpha(500, 200 - 2 * i, &title1);

		drawAlpha(276, 1000 - 2 * i, &startgame);
		drawAlpha(521, 1000 - 2 * i, &continuegame);
		drawAlpha(1256, 1000 - 2 * i, &stuff);
		drawAlpha(1011, 1000 - 2 * i, &QAQ1);
		drawAlpha(766, 1000 - 2 * i, &T_archive);
		drawAlpha(1501, 1000 - 2 * i, &exitgame);
		drawAlpha(1777, 0, &setting);

		FlushBatchDraw();
		Sleep(50);
	}
	EndBatchDraw();
}

// ---------------游戏主菜单----------------



// --------------存档---------------

void SaveViewMouseEvent() {
	ExMessage msg;       // 鼠标消息
	while (peekmessage(&msg)) {
		if (msg.message == WM_LBUTTONDOWN) {
			if (msg.x >= 400 && msg.x <= 802 && msg.y >= 100 && msg.y <= 443) loadSaveviewState = Save1;
			else if (msg.x >= 1000 && msg.x <= 1402 && msg.y >= 100 && msg.y <= 443) loadSaveviewState = Save2;
			else if (msg.x >= 400 && msg.x <= 802 && msg.y >= 600 && msg.y <= 943) loadSaveviewState = Save3;
			else if (msg.x >= 1000 && msg.x <= 1402 && msg.y >= 600 && msg.y <= 943) loadSaveviewState = Save4;
			else if (msg.x >= 1700 && msg.x <= 1843 && msg.y >= 1000 && msg.y <= 1078) loadSaveviewState = returnMmunu;
			else {
				continue;
			}
		}
	}
}


// 加载存档并进入游戏
void showLoadSaveView() {
	IMAGE savebk;
	IMAGE save1;
	IMAGE save2;
	IMAGE save3;
	IMAGE save4;
	IMAGE returnmmemu;

	loadimage(&savebk, L"image2\\存档\\存档背景.jpg");
	loadimage(&save1, L"image2\\存档\\save1.jpg");
	loadimage(&save2, L"image2\\存档\\save2.jpg");
	loadimage(&save3, L"image2\\存档\\save3.jpg");
	loadimage(&save4, L"image2\\存档\\save4.jpg");
	loadimage(&returnmmemu, L"image2\\存档\\退出1.png");

	BeginBatchDraw();
	cleardevice();
	putimage(0, 0, &savebk);
	putimage(400, 100, &save1);
	putimage(1000, 100, &save2);
	putimage(400, 600, &save3);
	putimage(1000, 600, &save4);
	putimage(1700, 1000, &returnmmemu);


	FlushBatchDraw();

	EndBatchDraw();

	SaveViewMouseEvent();

	// --- 处理点击 ---
	switch (loadSaveviewState) {
	case Save1:
		loadSave(1);
		start();
		break;
	case Save2:
		loadSave(2);
		start();
		break;
	case Save3:
		loadSave(3);
		start();
		break;
	case Save4:
		loadSave(4);
		start();
		break;
	case returnMmunu:
		mmstate = MainMenu;
		loadSaveviewState = Smenu;
		break;
	}

}


// 保存存档界面
void SaveGameview() {
	ExMessage msg1;
	IMAGE savebk;
	IMAGE save1;
	IMAGE save2;
	IMAGE save3;
	IMAGE save4;
	IMAGE returnmmemu;

	loadimage(&savebk, L"image2\\存档\\存档背景.jpg");
	loadimage(&save1, L"image2\\存档\\save1.jpg");
	loadimage(&save2, L"image2\\存档\\save2.jpg");
	loadimage(&save3, L"image2\\存档\\save3.jpg");
	loadimage(&save4, L"image2\\存档\\save4.jpg");
	loadimage(&returnmmemu, L"image2\\存档\\退出1.png");

	BeginBatchDraw();

	while (1) {
		while (peekmessage(&msg1)) {
			if (msg1.message == WM_LBUTTONDOWN) {
				if (msg1.x >= 400 && msg1.x <= 802 && msg1.y >= 100 && msg1.y <= 443) {
					currentSave[0] = player;
					currentSave[0].page_cnt -= 1;
					if (player.goods == 1) {
						currentSave[0].goods = 1;
					}
					saveGame(0);
				}
				else if (msg1.x >= 1000 && msg1.x <= 1402 && msg1.y >= 100 && msg1.y <= 443) {
					currentSave[1] = player;
					currentSave[1].page_cnt -= 1;
					if (player.goods == 1) {
						currentSave[0].goods = 1;
					}
					saveGame(1);
				}
				else if (msg1.x >= 400 && msg1.x <= 802 && msg1.y >= 600 && msg1.y <= 943) {
					currentSave[2] = player;
					currentSave[2].page_cnt -= 1;
					if (player.goods == 1) {
						currentSave[0].goods = 1;
					}
					saveGame(2);
				}
				else if (msg1.x >= 1000 && msg1.x <= 1402 && msg1.y >= 600 && msg1.y <= 943) {
					currentSave[3] = player;
					currentSave[3].page_cnt -= 1;
					if (player.goods == 1) {
						currentSave[0].goods = 1;
					}
					saveGame(3);
				}
				else if (msg1.x >= 1700 && msg1.x <= 1843 && msg1.y >= 1000 && msg1.y <= 1078) {
					return;
				}
			}
		}

		cleardevice();
		putimage(0, 0, &savebk);
		putimage(400, 100, &save1);
		putimage(1000, 100, &save2);
		putimage(400, 600, &save3);
		putimage(1000, 600, &save4);
		putimage(1700, 1000, &returnmmemu);

		FlushBatchDraw();

		Sleep(30);
	} // 主循环结束

	EndBatchDraw();

}

// ---------------存档----------------




// --------------制作人员--------------

void showStaffView() {
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	settextstyle(40, 0, L"华康手札体W7-A");

	BeginBatchDraw();

	// 滚动动画循环
	for (int i = 0; i < width + 400; i++)
	{
		// 优化：使用已加载的全局背景图 bk2
		putimage(0, 0, &bk2);

		// --- 绘制滚动字幕 ---
		outtextxy(5, 1080 - i, L"現實の延續");
		outtextxy(5, 1130 - i, L"凉雨");
		outtextxy(5, 1180 - i, L"(๑˙ー˙๑)");
		outtextxy(5, 1230 - i, L"拿破仑崴脚猫");
		outtextxy(5, 1280 - i, L"小林埃瓦雷特·拉兹贝莉");
		outtextxy(5, 1330 - i, L"已经走了好一会儿了");
		outtextxy(5, 1380 - i, L"111");
		// ---------------------

		FlushBatchDraw();

		Sleep(8);

		ExMessage msg;
		if (peekmessage(&msg, EX_MOUSE | EX_KEY)) // 非阻塞地检查消息
		{
			if (msg.message == WM_LBUTTONDOWN || msg.message == WM_KEYDOWN)
			{
				break; // 如果在动画期间点击或按键，提前结束动画
			}
		}
	}
	EndBatchDraw();

	// 清理一下消息队列，防止跳过动画的点击触发下面的返回
	ExMessage temp;
	while (peekmessage(&temp, EX_MOUSE | EX_KEY)) {}

	// 动画播放完毕(或被跳过)后，等待用户 *再次* 点击一次返回主菜单
	while (1)
	{
		getmessage(&temp, EX_MOUSE); // 阻塞式等待消息
		if (temp.message == WM_LBUTTONDOWN)
		{
			break; // 退出循环，函数返回
		}
	}
	// 函数在这里自然结束，返回到 showMenuView 的 switch 循环中
}

// --------------制作人员--------------



// ---------------抽卡-----------------

// 用于生成抽卡随机数
bool gacha() {
	std::random_device rd; // 随机设备生成一个随机种子
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dis(1, 100); // 生成1~100的整数
	int random_int = dis(gen);
	cout << "Random Integer: " << random_int << endl;

	// 1~5为抽中，其余为未抽中。目前抽中概率为5%
	if (random_int <= 5) {
		return true;
	}
	else {
		return false;
	}
}

void showGachaView(struct archive* player) {
	//cout << "goods value: " << player->goods << endl;

	// 抽卡界面背景加载
	IMAGE gachaChara;
	loadimage(&gachaChara, L".\\image\\gacha\\gachaBk.png", 0, 0);

	BeginBatchDraw();
	putimage(0, 0, &gachaChara);

	// 抽卡界面文字提示
	setbkmode(OPAQUE);
	setbkcolor(WHITE);
	settextcolor(BLACK);
	settextstyle(40, 0, _T("微软雅黑"));
	TCHAR gachaChanceText[20];
	swprintf_s(gachaChanceText, 20, _T("当前剩余抽卡次数：%d  "), player->gachaChance);
	outtextxy(1330, 670, gachaChanceText);

	FlushBatchDraw();

	// 抽卡结果图片加载
	IMAGE drawn;
	IMAGE notDrawn;
	loadimage(&drawn, L".\\image\\gacha\\gacha_drawn.jpg", 0, 0);
	loadimage(&notDrawn, L".\\image\\gacha\\gacha_notdrawn.jpg", 0, 0);

	bool showResult = false;
	bool gachaResult = player->goods; // 实际上应该由goods值决定
	if (gachaResult) {
		settextcolor(GREEN);
		outtextxy(1330, 740, _T("你已经抽中隐藏物品了~~~"));
		putimage(1320, 100, &drawn);

		FlushBatchDraw();
	}

	ExMessage msg;
	while (1) {

		getmessage(&msg, EX_MOUSE);
		if (msg.message == WM_LBUTTONDOWN) {
			//cout << "鼠标左键点击" << endl;

			if (msg.x >= 920 && msg.x <= 1180 && msg.y >= 540 && msg.y <= 610) {
				// 获取抽卡机会
				//cout << "输入兑换码" << endl;

				wchar_t input[50];
				bool haveInput; // 记录是否用户有输入兑换码（点取消后为false）
				haveInput = InputBox(input, 50, L"请输入兑换码以获取抽卡机会：\n（获取兑换码请扫描页面二维码） \
                                     \n提示：验证码是有实际意义的一句英语\n如果你看到的是乱码，请尝试解码", NULL, NULL, 0, 0, false);
				while (haveInput) {
					if (wcscmp(input, L"love you") == 0) {
						//cout << "兑换码正确" << endl;

						player->gachaChance += 10;
						settextcolor(BLACK);
						swprintf_s(gachaChanceText, 20, _T("当前剩余抽卡次数：%d  "), player->gachaChance);
						outtextxy(1330, 670, gachaChanceText);

						break;
					}
					else {
						//cout << "兑换码错误" << endl;
						haveInput = InputBox(input, 50, L"兑换码错误！请重新输入", NULL, NULL, 0, 0, false);
					}
				}
				//cout << player->gachaChance << endl;
			}
			else if (player->gachaChance > 0 && msg.x >= 920 && msg.x <= 1180 && msg.y >= 660 && msg.y <= 730) {
				// 单抽
				//cout << "单抽" << endl;

				if (gachaResult == false) {
					// 只有在还没有抽中隐藏物品的情况下才进行抽卡
					if (gacha()) {
						// 将goods数据改为true
						player->goods = true;
						//cout << "抽中了" << endl;
						gachaResult = true;
					}
					player->gachaChance--;

					settextcolor(BLACK);
					swprintf_s(gachaChanceText, 20, _T("当前剩余抽卡次数：%d  "), player->gachaChance);
					outtextxy(1330, 670, gachaChanceText);
				}
				else {
					settextcolor(GREEN);
					outtextxy(1330, 740, _T("你已经抽中隐藏物品了~~~"));
				}

				//cout << "单抽之后还有次数：" << player->gachaChance << endl;
				showResult = true;
			}
			else if (player->gachaChance >= 10 && msg.x >= 920 && msg.x <= 1180 && msg.y >= 780 && msg.y <= 850) {
				// 十连
				//cout << "十连" << endl;

				if (gachaResult == false) {
					// 只有在还没有抽中隐藏物品的情况下才进行抽卡
					for (int i = 0; i < 10; i++) {
						if (gacha()) {
							// 将goods数据改为true
							player->goods = true;
							//cout << "抽中了" << endl;
							gachaResult = true;
						}
					}
					player->gachaChance -= 10;

					settextcolor(BLACK);
					swprintf_s(gachaChanceText, 20, _T("当前剩余抽卡次数：%d  "), player->gachaChance);
					outtextxy(1330, 670, gachaChanceText);
				}
				else {
					settextcolor(GREEN);
					outtextxy(1330, 740, _T("你已经抽中隐藏物品了~~~"));
				}

				//cout << "十抽之后还有次数：" << player->gachaChance << endl;
				showResult = true;
			}
			else if (msg.x >= 920 && msg.x <= 1180 && msg.y >= 900 && msg.y <= 970) {
				// 退出
				//cout << "退出" << endl;
				break;
			}
			if (showResult) {
				if (gachaResult) {
					putimage(1320, 100, &drawn);
				}
				else {
					putimage(1320, 100, &notDrawn);
				}
			}
			//cout << "goods value: " << player->goods << endl;
			FlushBatchDraw();

		}
	}// while循环结束

	EndBatchDraw();
	mmstate = MainMenu; // 返回主菜单
}

// ---------------抽卡-----------------




// ---------------设置-----------------

void showSettingView() {

	// 加载背景图片
	IMAGE bgImg;
	loadimage(&bgImg, _T("image2\\原型图\\设置.png"), 1920, 1080);

	//双闪防闪屏
	BeginBatchDraw();
	// 交互循环
	while (true) {

		if (processSettingInput()) {
			break;
		}
		drawSettingInterface(bgImg);
		FlushBatchDraw();
		Sleep(30);

	}
	EndBatchDraw();

	mmstate = MainMenu;
}

void drawSettingInterface(const IMAGE& bgImg) {
	cleardevice();

	putimage(0, 0, &bgImg);

	setbkmode(OPAQUE);
	setbkcolor(WHITE);

	// 显示设置标题
	settextcolor(RGB(128, 0, 128));
	settextstyle(150, 0, _T("微软雅黑"));
	outtextxy(600, 10, _T("游戏设置"));

	// 显示音量设置
	settextstyle(100, 0, _T("微软雅黑"));
	outtextxy(150, 170, _T("游 戏 音 量 :   "));

	//音量条显示
	setfillcolor(DARKGRAY);
	solidrectangle(600, 190, 1400, 250);
	setfillcolor(GREEN);
	solidrectangle(600, 190, 600 + (gameSettings.volume * 8), 250);

	TCHAR volumeText[20];
	_stprintf_s(volumeText, _T("%d%%"), gameSettings.volume);
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(1450, 180, volumeText);


	// 显示文本速度设置
	settextstyle(100, 0, _T("微软雅黑"));
	outtextxy(150, 330, _T("文本显示速度:"));
	// 文本速度条背景（灰色）
	setfillcolor(DARKGRAY);
	solidrectangle(700, 350, 1200, 410);  // 比音量条短一点
	setfillcolor(BLUE);
	solidrectangle(700, 350, 700 + gameSettings.textSpeed * 100, 410);
	// 在速度条两侧显示"慢"和"快"
	settextcolor(BLACK);
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(650, 340, _T("慢"));
	outtextxy(1220, 340, _T("快"));

	/*TCHAR speedText[20];
	_stprintf_s(speedText, _T("%d/5"), gameSettings.textSpeed);
	outtextxy(430, 180, speedText);*/
	//操作说明
	settextstyle(80, 0, _T("微软雅黑"));
	outtextxy(160, 500, _T("操 作 说 明 ：   "));

	// 显示操作提示
	settextstyle(40, 0, _T("微软雅黑"));
	outtextxy(200, 590, _T("按 +/- 调整音量"));
	outtextxy(200, 650, _T("按 ←/→ 调整文本速度"));
	outtextxy(200, 740, _T("按 ESC 返回"));
}

bool processSettingInput() {
	ExMessage msg;
	while (peekmessage(&msg, EX_KEY)) {            // 只拿键盘
		if (msg.message == WM_KEYDOWN) {
			switch (msg.vkcode) {
			case VK_ESCAPE:
				//ESC
				return true;
			case VK_OEM_PLUS:
				if (gameSettings.volume < 100) {
					setSystemVolume(gameSettings.volume + 5);
				}
				break;

			case VK_OEM_MINUS:
				if (gameSettings.volume > 0) {
					setSystemVolume(gameSettings.volume - 5);
				}
				break;

			case VK_LEFT:
				//<——
				if (gameSettings.textSpeed > 1) {
					--gameSettings.textSpeed;
				}
				break;
			case VK_RIGHT:
				//——>
				if (gameSettings.textSpeed < 5) {
					++gameSettings.textSpeed;
				}
				break;
			}
		}
	}
	return false;
}

// ---------------设置-----------------





// ---------------开始游戏-----------------


// 游戏结束界面
void end(const wchar_t bk[255])
{
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	settextstyle(40, 0, L"华康手札体W7-A");
	BeginBatchDraw();
	for (int i = 0; i < width + 400; i++)
	{
		loadimage(NULL, bk, lenth, width);
		outtextxy(5, 1080 - i, L"現實の延續");
		outtextxy(5, 1130 - i, L"凉雨");
		outtextxy(5, 1180 - i, L"(๑˙ー˙๑)");
		outtextxy(5, 1230 - i, L"拿破仑崴脚猫");
		outtextxy(5, 1280 - i, L"小林埃瓦雷特·拉兹贝莉");
		outtextxy(5, 1330 - i, L"已经走了好一会儿了");
		outtextxy(5, 1380 - i, L"111");
		FlushBatchDraw();
	}
	EndBatchDraw();
	ExMessage temp;
	while (1)
	{
		getmessage(&temp, EX_MOUSE);
		if (temp.message == WM_LBUTTONDOWN)
		{
			exit(1);
		}
	}
}

// 开始游戏
void start()
{

	mciSendString(L"close music\\bgm.wav", 0, 0, 0);
	loadimage(&chat, L"image\\txt\\chat.png");
	loadimage(&e1, L"image\\bk\\e_mian.png", 200, 200);
	loadimage(&e2, L"image\\bk\\e_b.png", 200, 200);
	loadimage(&chara_YLN1_main, L"image\\character\\chara1_main.jpg", 500, 500);
	loadimage(&chara_YLN1_b, L"image\\character\\chara1_b.jpg", 500, 500);
	loadimage(&chara_SZ_main, L"image\\character\\chara2_main.jpg", 500, 700);
	loadimage(&chara_SZ_b, L"image\\character\\chara2_b.jpg", 500, 700);
	loadimage(&chara_ai_main, L"image\\character\\chara3_main.jpg", 500, 700);
	loadimage(&chara_ai_b, L"image\\character\\chara3_b.jpg", 500, 700);
	loadimage(&chara_YLN2_main, L"image\\character\\chara4_main.jpg", 600, 700);
	loadimage(&chara_YLN2_b, L"image\\character\\chara4_b.jpg", 600, 700);
	loadimage(&choise, L"image\\choise\\choise_main.png", 758 * 2, 426 * 2);
	loadimage(&exite1, L"image\\txt\\exit.png");
	loadimage(&savebuttun, L"image\\txt\\archive.png", 143, 78);
	loadimage(&savebuttunb, L"image\\txt\\setting_b.jpg", 143, 78);
	cleardevice();
	putimage(1700, 1000, &exite1);

	Type chat_size;
	Type name_size;

	player.load(0, 0, 1);
	player.goods = 0;

	chat_size.ini_type(BLACK, 40, 5, 950);
	name_size.ini_type(BLACK, 50, 5, 800);

	loadGame();


	cout << "-------------------------------------------00" << player.page_cnt << endl;
	if (player.page_cnt >= 4 && player.page_cnt <= 5)
	{
		goto line1;
	}
	if (player.page_cnt == 6)
	{
		goto line2;
	}
	if (player.page_cnt == 7)
	{
		goto badend;
	}
	if (player.page_cnt >= 8 && player.page_cnt <= 9)
	{
		goto happyend;
	}



	while (1)//页面循环
	{
		player.txt_cnt = 0;
		cnt = 0;
		player.page_cnt++;
		switch (player.page_cnt)
		{
		case 1:
			mciSendString(L"play music\\1.wav", 0, 0, 0);
			loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
			drawAlpha(0, 803, &chat);
			while (1)//页面一对话循环
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					mciSendString(L"close music\\1.wav", 0, 0, 0);
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 1, name_txt);
						loadfile(L"txt//chat_txt.txt", 1, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");

					}
					cnt = player.txt_cnt;
					break;
				case 2:
					mciSendString(L"close music\\bgm.wav", 0, 0, 0);
					mciSendString(L"play music\\1.wav", 0, 0, 0);
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 2, name_txt);
						loadfile(L"txt//chat_txt.txt", 2, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");

					}
					cnt = player.txt_cnt;

					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 3, name_txt);
						loadfile(L"txt//chat_txt.txt", 3, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");

					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 4, name_txt);
						loadfile(L"txt//chat_txt.txt", 4, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");

					}
					cnt = player.txt_cnt;

					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 5, name_txt);
						loadfile(L"txt//chat_txt.txt", 5, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;

					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 6, name_txt);
						loadfile(L"txt//chat_txt.txt", 6, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;

					break;
				}
				if (player.txt_cnt == max[1] + 1)
				{
					break;
				}
			}//页面一对话循环
			break;
		case 2:
			mciSendString(L"close music\\1.wav", 0, 0, 0);
			loadimage(NULL, L"image\\bk\\bk_pass.png", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\2.wav", 0, 0, 0);
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{

						loadfile(L"txt//name_txt.txt", 7, name_txt);
						loadfile(L"txt//chat_txt.txt", 7, chat_txt);
						setbkmode(TRANSPARENT);
						settextcolor(WHITE);
						settextstyle(100, 0, L"华康手札体W7-A");
						for (int i = 0; i < wcslen(name_txt); i++)
						{
							outtextxy(50 + i * 100, 50, name_txt[i]);
							Sleep(50);
							cout << i << endl;
							cout << wcslen(name_txt) << endl;
						}
						for (int i = 0; i < wcslen(chat_txt); i++)
						{
							outtextxy(50 + i * 100, 150, chat_txt[i]);
							Sleep(50);
							cout << i << endl;
							cout << wcslen(chat_txt) << endl;
						}
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						cleardevice();
						loadfile(L"txt//name_txt.txt", 8, name_txt);
						loadfile(L"txt//chat_txt.txt", 8, chat_txt);
						setbkmode(TRANSPARENT);
						settextcolor(WHITE);
						settextstyle(100, 0, L"华康手札体W7-A");
						for (int i = 0; i < wcslen(name_txt); i++)
						{
							outtextxy(50 + i * 100, 50, name_txt[i]);
							Sleep(50);
							cout << i << endl;
							cout << wcslen(name_txt) << endl;
						}
						for (int i = 0; i < wcslen(chat_txt); i++)
						{
							outtextxy(50 + i * 100, 150, chat_txt[i]);
							Sleep(50);
							cout << i << endl;
							cout << wcslen(chat_txt) << endl;
						}
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[2] + 1)
				{
					break;
				}
			}
			break;
		case 3:
			mciSendString(L"play music\\2.wav", 0, 0, 0);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\2.wav", 0, 0, 0);
					stvsate = returnMmunu1;
					loadSaveviewState = Smenu;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 9, name_txt);
						loadfile(L"txt//chat_txt.txt", 9, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 10, name_txt);
						loadfile(L"txt//chat_txt.txt", 10, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 11, name_txt);
						loadfile(L"txt//chat_txt.txt", 11, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 12, name_txt);
						loadfile(L"txt//chat_txt.txt", 12, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 13, name_txt);
						loadfile(L"txt//chat_txt.txt", 13, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 14, name_txt);
						loadfile(L"txt//chat_txt.txt", 14, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 7:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 15, name_txt);
						loadfile(L"txt//chat_txt.txt", 15, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 8:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 16, name_txt);
						loadfile(L"txt//chat_txt.txt", 16, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 9:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 17, name_txt);
						loadfile(L"txt//chat_txt.txt", 17, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 10:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 18, name_txt);
						loadfile(L"txt//chat_txt.txt", 18, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 11:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 19, name_txt);
						loadfile(L"txt//chat_txt.txt", 19, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 12:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 20, name_txt);
						loadfile(L"txt//chat_txt.txt", 20, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 13:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 21, name_txt);
						loadfile(L"txt//chat_txt.txt", 21, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 14:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 22, name_txt);
						loadfile(L"txt//chat_txt.txt", 22, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 15:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 23, name_txt);
						loadfile(L"txt//chat_txt.txt", 23, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 16:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 24, name_txt);
						loadfile(L"txt//chat_txt.txt", 24, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 17:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 25, name_txt);
						loadfile(L"txt//chat_txt.txt", 25, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 18:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classroom_1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 26, name_txt);
						loadfile(L"txt//chat_txt.txt", 26, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[3] + 1)
				{
					break;
				}
			}
			break;
		case 4:
			mciSendString(L"close music\\2.wav", 0, 0, 0);
			mciSendString(L"play music\\3.wav", 0, 0, 0);
			loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\3.wav", 0, 0, 0);
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 27, name_txt);
						loadfile(L"txt//chat_txt.txt", 27, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 28, name_txt);
						loadfile(L"txt//chat_txt.txt", 28, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 29, name_txt);
						loadfile(L"txt//chat_txt.txt", 29, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 30, name_txt);
						loadfile(L"txt//chat_txt.txt", 30, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 31, name_txt);
						loadfile(L"txt//chat_txt.txt", 31, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						drawAlpha(100, 50, &choise);
						drawAlpha(100, 200, &choise);
						outtextxy(780, 434, L"举手");
						outtextxy(740, 584, L"不举手");
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						while (1)
						{
							getmessage(&chick, EX_MOUSE);
							if (chick.message == WM_LBUTTONDOWN)
							{
								cout << chick.x << "||" << chick.y << endl;
								if (chick.x >= 425 && chick.x <= 1288 && chick.y >= 429 && chick.y <= 510)//举手
								{
									goto line1;
								}
								if (chick.x >= 425 && chick.x <= 1288 && chick.y >= 582 && chick.y <= 661)//不举手
								{
									goto line2;
								}
							}


						}
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[4] + 1)
				{
					break;
				}
			}
			break;
		}
	}//页面循环结束

line1:
	mciSendString(L"close music\\2.wav", 0, 0, 0);
	mciSendString(L"play music\\3.wav", 0, 0, 0);
	while (1)
	{
		player.page_cnt++;
		player.txt_cnt = 0;
		cnt = 0;
		switch (player.page_cnt)
		{
		case 5:
			mciSendString(L"close music\\3.wav", 0, 0, 0);
			mciSendString(L"play music\\bgm.wav", 0, 0, 0);
			loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\bgm.wav", 0, 0, 0);
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 73, name_txt);
						loadfile(L"txt//chat_txt.txt", 73, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 74, name_txt);
						loadfile(L"txt//chat_txt.txt", 74, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 75, name_txt);
						loadfile(L"txt//chat_txt.txt", 75, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 76, name_txt);
						loadfile(L"txt//chat_txt.txt", 76, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 77, name_txt);
						loadfile(L"txt//chat_txt.txt", 77, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 78, name_txt);
						loadfile(L"txt//chat_txt.txt", 78, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 7:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 79, name_txt);
						loadfile(L"txt//chat_txt.txt", 79, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 8:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 80, name_txt);
						loadfile(L"txt//chat_txt.txt", 80, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 9:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 81, name_txt);
						loadfile(L"txt//chat_txt.txt", 81, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 10:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 82, name_txt);
						loadfile(L"txt//chat_txt.txt", 82, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 11:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_end1.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 83, name_txt);
						loadfile(L"txt//chat_txt.txt", 83, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[5] + 1)
				{
					break;
				}
			}
			break;
		case 6:
			mciSendString(L"close music\\3.wav", 0, 0, 0);
			mciSendString(L"play music\\bgm.wav", 0, 0, 0);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\bgm.wav", 0, 0, 0);
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();
				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\end1.png", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 84, name_txt);
						loadfile(L"txt//chat_txt.txt", 84, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\end1.png", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 85, name_txt);
						loadfile(L"txt//chat_txt.txt", 85, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\end1.png", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 86, name_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}



				if (player.txt_cnt == max[6] + 1)
				{
					break;
				}
			}
			end(L"image\\bk\\end1.png");
			break;
		}

	}
line2:
	mciSendString(L"close music\\2.wav", 0, 0, 0);
	mciSendString(L"play music\\3.wav", 0, 0, 0);
	while (1)
	{
		player.page_cnt = 6;
		player.page_cnt++;
		player.txt_cnt = 0;
		cnt = 0;
		switch (player.page_cnt)
		{
		case 7:
			loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					mciSendString(L"close music\\3.wav", 0, 0, 0);
					mciSendString(L"play music\\bgm.wav", 0, 0, 0);
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {
					SaveGameview();
				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 36, name_txt);
						loadfile(L"txt//chat_txt.txt", 36, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 37, name_txt);
						loadfile(L"txt//chat_txt.txt", 37, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_ai_b, NOTSRCERASE);
						putimage(1420, 500, &chara_ai_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 38, name_txt);
						loadfile(L"txt//chat_txt.txt", 38, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 39, name_txt);
						loadfile(L"txt//chat_txt.txt", 39, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 40, name_txt);
						loadfile(L"txt//chat_txt.txt", 40, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 41, name_txt);
						loadfile(L"txt//chat_txt.txt", 41, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 7:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 42, name_txt);
						loadfile(L"txt//chat_txt.txt", 42, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 8:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 43, name_txt);
						loadfile(L"txt//chat_txt.txt", 43, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 9:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 44, name_txt);
						loadfile(L"txt//chat_txt.txt", 44, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 10:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 45, name_txt);
						loadfile(L"txt//chat_txt.txt", 45, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 11:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 46, name_txt);
						loadfile(L"txt//chat_txt.txt", 46, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 12:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 47, name_txt);
						loadfile(L"txt//chat_txt.txt", 47, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 13:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						drawAlpha(100, 50, &choise);
						drawAlpha(100, 200, &choise);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						if (player.goods == 0)
						{
							outtextxy(680, 434, L"￥&&#@+——（87%……4854*&%￥￥#");
							outtextxy(740, 584, L"没有");
							while (1)
							{
								getmessage(&chick, EX_MOUSE);
								if (chick.message == WM_LBUTTONDOWN)
								{
									cout << chick.x << "||" << chick.y << endl;
									if (chick.x >= 425 && chick.x <= 1288 && chick.y >= 582 && chick.y <= 661)//没有
									{
										goto badend;
									}
								}


							}
						}
						if (player.goods == 1)
						{
							outtextxy(780, 434, L"我有");
							outtextxy(740, 584, L"没有");
							while (1)
							{
								getmessage(&chick, EX_MOUSE);
								if (chick.message == WM_LBUTTONDOWN)
								{
									cout << chick.x << "||" << chick.y << endl;
									if (chick.x >= 425 && chick.x <= 1288 && chick.y >= 429 && chick.y <= 510)//有
									{
										goto happyend;
									}
									if (chick.x >= 425 && chick.x <= 1288 && chick.y >= 582 && chick.y <= 661)//没有
									{
										goto badend;
									}
								}


							}
						}

					}
					cnt = player.txt_cnt;
					break;
				}
			}
			break;
		}
	}
badend:
	mciSendString(L"close music\\3.wav", 0, 0, 0);
	mciSendString(L"play music\\bad.wav", 0, 0, 0);
	while (1)
	{
		player.page_cnt++;
		player.txt_cnt = 0;
		cnt = 0;
		switch (player.page_cnt)
		{
		case 8:
			loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					mciSendString(L"close music\\bad.wav", 0, 0, 0);
					mciSendString(L"play music\\bgm.wav", 0, 0, 0);
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 53, name_txt);
						loadfile(L"txt//chat_txt.txt", 53, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 54, name_txt);
						loadfile(L"txt//chat_txt.txt", 54, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;

				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 55, name_txt);
						loadfile(L"txt//chat_txt.txt", 55, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 56, name_txt);
						loadfile(L"txt//chat_txt.txt", 56, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\badend.jpg", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 57, name_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}

				if (player.txt_cnt == max[8] + 1)
				{
					break;
				}
			}
			end(L"image\\bk\\badend.jpg");
			break;
		}
	}

happyend:
	mciSendString(L"close music\\3.wav", 0, 0, 0);
	mciSendString(L"play music\\happyend.wav", 0, 0, 0);
	player.page_cnt = 8;
	while (1)
	{
		player.page_cnt++;
		player.txt_cnt = 0;
		cnt = 0;
		switch (player.page_cnt)
		{
		case 9:
			loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					mciSendString(L"close music\\happyend.wav", 0, 0, 0);
					mciSendString(L"play music\\bgm.wav", 0, 0, 0);
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 58, name_txt);
						loadfile(L"txt//chat_txt.txt", 58, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 59, name_txt);
						loadfile(L"txt//chat_txt.txt", 59, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\bk_classrorm_2.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN1_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN1_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 60, name_txt);
						loadfile(L"txt//chat_txt.txt", 60, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[9] + 1)
				{
					break;
				}
			}
			break;
		case 10:
			loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
			mciSendString(L"close music\\3.wav", 0, 0, 0);
			mciSendString(L"play music\\happyend.wav", 0, 0, 0);
			while (1)
			{
				getmessage(&click, EX_MOUSE);
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1350 && click.x <= 1493 && click.y >= 1000 && click.y <= 1078)) {
					mciSendString(L"close music\\happyend.wav", 0, 0, 0);
					loadSaveviewState = Smenu;
					stvsate = returnMmunu1;
					mmstate = MainMenu;
					return;
				}
				if ((click.message == WM_LBUTTONDOWN) && (click.x >= 1150 && click.x <= 1293 && click.y >= 1000 && click.y <= 1078)) {

					SaveGameview();

					break;
				}
				if (click.message == WM_LBUTTONDOWN)
				{
					cout << click.x << "||" << click.y << endl;
					player.txt_cnt++;
				}
				switch (player.txt_cnt)
				{
				case 1:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 61, name_txt);
						loadfile(L"txt//chat_txt.txt", 61, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 2:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 62, name_txt);
						loadfile(L"txt//chat_txt.txt", 62, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 3:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 63, name_txt);
						loadfile(L"txt//chat_txt.txt", 63, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 4:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 64, name_txt);
						loadfile(L"txt//chat_txt.txt", 64, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 5:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_YLN2_b, NOTSRCERASE);
						putimage(1420, 500, &chara_YLN2_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 65, name_txt);
						loadfile(L"txt//chat_txt.txt", 65, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 6:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 66, name_txt);
						loadfile(L"txt//chat_txt.txt", 66, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 7:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 67, name_txt);
						loadfile(L"txt//chat_txt.txt", 67, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 8:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 68, name_txt);
						loadfile(L"txt//chat_txt.txt", 68, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 9:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 69, name_txt);
						loadfile(L"txt//chat_txt.txt", 69, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 10:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 70, name_txt);
						loadfile(L"txt//chat_txt.txt", 70, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 11:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						drawAlpha(0, 803, &chat);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						BeginBatchDraw();
						putimage(1420, 500, &chara_SZ_b, NOTSRCERASE);
						putimage(1420, 500, &chara_SZ_main, SRCINVERT);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 71, name_txt);
						loadfile(L"txt//chat_txt.txt", 71, chat_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
						puttxt(chat_txt, chat_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				case 12:
					if (cnt == player.txt_cnt - 1)
					{
						BeginBatchDraw();
						cleardevice();
						loadimage(NULL, L"image\\bk\\happyend.jpg", lenth, width);
						putimage(1350, 1000, &exite1);
						putimage(1150, 1000, &savebuttun, SRCAND);
						putimage(1150, 1000, &savebuttun, SRCPAINT);
						FlushBatchDraw();
						EndBatchDraw();
						loadfile(L"txt//name_txt.txt", 72, name_txt);
						puttxt(name_txt, name_size, L"华康手札体W7-A");
					}
					cnt = player.txt_cnt;
					break;
				}
				if (player.txt_cnt == max[10] + 1)
				{
					break;
				}
			}
			end(L"image\\bk\\happyend.jpg");
			break;
		}
	}
}




// ---------------开始游戏-----------------
