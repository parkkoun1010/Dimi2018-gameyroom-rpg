#include <stdio.h>
#include <Windows.h>
#include <stdint.h>
#include <wchar.h>
#include <time.h>
#include <stdlib.h>
#include <mmsystem.h>
#pragma warning(disable:4996)
#pragma comment(lib, "winmm.lib")
#define remi "D:\\gameyroom rpg\\gameyroom rpg\\mainbgm.wav"
#define phase1 "D:\\gameyroom rpg\\gameyroom rpg\\phase1.wav"
#define phase2 "D:\\gameyroom rpg\\gameyroom rpg\\phase2.wav"
#define phase3 "D:\\gameyroom rpg\\gameyroom rpg\\phase3.wav"
#define WIDTH  50
#define HEIGHT 26
#define UP 72
#define DOWN 80
#define RIGHT 77
#define LEFT 75
#define SPACE 32
#define ENTER 13
#define ESC 27
#define c_black 0 //검정
#define c_blue 1 //파랑
#define c_green 2 //초록
#define c_cyan 3 //하늘색
#define c_red 4 //빨강
#define c_purple 5  //보라
#define c_yellow 6 //노랑
#define c_white 7 //하양
#define c_gray 8 //회색
#define cc_blue 9 //연한 파랑
#define cc_green 10 //연한 초록
#define cc_cyan 11 //연한 하늘색
#define cc_red 12  //연한 빨강
#define cc_purple 13 //연한 보라
#define cc_yellow 14 //연한 노랑
#define cc_gray 15 //진한 회색

int X_;
int Y_;
int X__;
int Y__;
int scroll_X;
int scroll_Y;
//GDI에 필요한 값들

/*
32비트 랜덤 함수
rand()는 나빠요!
xorshift32+ 같은걸 추천합니다 (매우매우 간단)

unsigned int myRandom() {
return (rand() << 16) ^ rand();
}
*/

uint64_t s[2];

uint64_t myRandom(void) {
	uint64_t x = s[0];
	uint64_t const y = s[1];
	s[0] = y;
	x ^= x << 23; // a
	s[1] = x ^ y ^ (x >> 17) ^ (y >> 26); // b, c
	return s[1] + y;
}

/*
콘솔 윈도우의 HWND 핸들을 가져옵니다.
GetConsoleWindow() 라는 함수가 윈도 10 레드스톤 2 업데이트 에서 생겼지만,
그 이하 버전에서는 직접 가져와야 합니다.
*/

HWND getConsoleWindowHandle() {
	WCHAR oldTitle[2048] = { 0 };
	WCHAR randTitle[2048] = { 0 };

	// 지금의 창 제목을 저장
	GetConsoleTitle(oldTitle, 2048);

	// 랜덤으로 창 제목 생성
	for (int i = 0; i < 2048; i++)
		randTitle[i] = myRandom() % ('Z' - 'A') + 'A';

	// 랜덤으로 생성한 그 이름으로 창 제목 바꾸기
	SetConsoleTitle(randTitle);

	// 윈도우가 관련 변수를 업데이트 할 동안 기다림
	Sleep(300);

	// 그 이름의 창을 찾음
	HWND hWnd = FindWindow(NULL, randTitle);

	// 바꾸기 전의 이름으로 복귀
	SetConsoleTitle(oldTitle);
	return hWnd;
}

//불러올 비트맵 지정
typedef struct {
	HBITMAP sprite;
	float x, y;

} Unit; 

int dpi;
Unit groundUnits[200];

//gdi를 사용하기 위해서 지정해야 할것들 지정
int GetDPI(HWND hWnd) {
	HANDLE user32 = GetModuleHandle(TEXT("user32"));
	FARPROC func = GetProcAddress(user32, "GetDpiForWindow");
	if (func == NULL)
		return 96;
	return ((UINT(__stdcall *)(HWND))func)(hWnd);
}

 // 출력할 이미지들을 어디에다가 그려줄지를 지정하고 그려주는 역할
void paintGroundUnits(HDC hdc, HDC memdc) {
	BITMAP bitmap;



	HDC bitmapDC = CreateCompatibleDC(hdc);

	GetObject(groundUnits[1].sprite, sizeof(bitmap), &bitmap);
	SelectObject(bitmapDC, groundUnits[1].sprite);
	BitBlt(memdc, 0, 0, bitmap.bmWidth, bitmap.bmHeight, bitmapDC, 0, 0, SRCCOPY);

	GetObject(groundUnits[0].sprite, sizeof(bitmap), &bitmap);
	SelectObject(bitmapDC, groundUnits[0].sprite);
	BitBlt(memdc, X_, Y_, bitmap.bmWidth, bitmap.bmHeight, bitmapDC, 0, 0, SRCCOPY);


	DeleteDC(bitmapDC);
}

//이미지 출력
void paint(HWND hWnd) {
	HDC hdc = GetDC(hWnd);
	HDC memdc = CreateCompatibleDC(hdc);
	HBITMAP bitmap = CreateCompatibleBitmap(hdc, 640, 480);
	SelectObject(memdc, bitmap);

	paintGroundUnits(hdc, memdc);

	RECT screen;
	GetClientRect(hWnd, &screen);
	screen.top = screen.top * dpi / 96;
	screen.bottom = screen.bottom * dpi / 96;
	screen.left = screen.left * dpi / 96;
	screen.right = screen.right * dpi / 96;





	StretchBlt(hdc, 16, 85, 716, 348, memdc, 0, 0, 640, 480, SRCCOPY);

	DeleteDC(memdc);
	DeleteObject(bitmap);
	ReleaseDC(hWnd, hdc);
}

//커서를 이동하는 함수
void gotoxy(int x, int y)
{
	COORD pos = { x,y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

//콘솔창 크기를 정하는 함수
void resizeConsole(int width, int height)
{
	char chTemp[50];
	sprintf(chTemp, "Mode con cols=%d lines=%d", width, height);
	system(chTemp);
}

//숫자를 받아 색깔을 바꾸는 함수
void tc(int a) {
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), a);
}

//커서를 지우는 함수
void clearCursor() {
	CONSOLE_CURSOR_INFO a = { 0 };
	a.dwSize = 1;
	a.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &a);
}

//'GAMEYROOM RPG'를 색깔을 바꿔가면 순서대로 출력
void gameyroomflow() {
	int i;
	for (i = 0; i < 12; i++) {
		switch (i)
		{
		case 0: gotoxy(19, HEIGHT / 2); tc(c_red); printf("G"); Sleep(100);
		case 1: gotoxy(20, HEIGHT / 2); tc(c_yellow); printf("A"); Sleep(100);
		case 2: gotoxy(21, HEIGHT / 2); tc(c_green); printf("M"); Sleep(100);
		case 3: gotoxy(22, HEIGHT / 2); tc(cc_cyan); printf("E"); Sleep(100);
		case 4: gotoxy(23, HEIGHT / 2); tc(c_cyan); printf("Y"); Sleep(100);
		case 5: gotoxy(24, HEIGHT / 2); tc(cc_blue); printf("R"); Sleep(100);
		case 6: gotoxy(25, HEIGHT / 2); tc(c_blue); printf("O"); Sleep(100);
		case 7: gotoxy(26, HEIGHT / 2); tc(c_purple); printf("O"); Sleep(100);
		case 8: gotoxy(27, HEIGHT / 2); tc(13); printf("M  "); Sleep(100);
		case 9: gotoxy(30, HEIGHT / 2); tc(c_red); printf("R"); Sleep(100);
		case 10: gotoxy(31, HEIGHT / 2); tc(c_green); printf("P"); Sleep(100);
		case 11: gotoxy(32, HEIGHT / 2); tc(c_blue); printf("G");
		}
		break;
	}
}

//'GAMEYROOM RPG'를 각각 다른 색깔로 출력하는 함수 
void gameyroom() {
	int i;
	for (i = 0; i < 12; i++) {
		switch (i)
		{
		case 0: gotoxy(19, HEIGHT / 2); tc(c_red); printf("G");
		case 1: gotoxy(20, HEIGHT / 2); tc(c_yellow); printf("A");
		case 2: gotoxy(21, HEIGHT / 2); tc(c_green); printf("M");
		case 3: gotoxy(22, HEIGHT / 2); tc(cc_cyan); printf("E");
		case 4: gotoxy(23, HEIGHT / 2); tc(c_cyan); printf("Y");
		case 5: gotoxy(24, HEIGHT / 2); tc(cc_blue); printf("R");
		case 6: gotoxy(25, HEIGHT / 2); tc(c_blue); printf("O");
		case 7: gotoxy(26, HEIGHT / 2); tc(c_purple); printf("O");
		case 8: gotoxy(27, HEIGHT / 2); tc(13); printf("M  ");
		case 9: gotoxy(30, HEIGHT / 2); tc(c_red); printf("R");
		case 10: gotoxy(31, HEIGHT / 2); tc(c_green); printf("P");
		case 11: gotoxy(32, HEIGHT / 2); tc(c_blue); printf("G");
		}
	}
}

//'GAMEYROOM RPG'를 깜빡이게 하며 키보드 입력을 받으면 종료됨
void displaystart() {
	while (1) {
		gotoxy(19, HEIGHT / 2);
		gameyroom();
		Sleep(500);
		if (kbhit())
		{
			getch(); tc(c_white); break;
		}
		gotoxy(19, HEIGHT / 2);
		puts("                            ");
		Sleep(500);
	}
}

//무기 구조체 선언
typedef struct Weapon_Status {
	int dmg; //공격력
	int price; //가격
	int open; //무기를 구매했는지 체크하는 값
	char weapon_name[20]; //무기 이름
}Weapon;
Weapon W[9]; //무기에 대하여 9칸짜리 배열 선언

//무기 구조체 값 초기화(무기이름,공격력,가격,구매여부)
void initWeapon(Weapon *W) {
	strcpy(W[0].weapon_name, "철검");
	strcpy(W[1].weapon_name, "바람검");
	strcpy(W[2].weapon_name, "정령검");
	strcpy(W[3].weapon_name, "바다가시");
	strcpy(W[4].weapon_name, "아쿠아문");
	strcpy(W[5].weapon_name, "블레이드");
	strcpy(W[6].weapon_name, "슬레이어");
	strcpy(W[7].weapon_name, "레이지소드");
	strcpy(W[8].weapon_name, "라이트소드");
	W[0].dmg = 15;  W[0].price = 0; W[0].open = 1;
	W[1].dmg = 40;  W[1].price = 300; W[1].open = 0;
	W[2].dmg = 70;  W[2].price = 500; W[2].open = 0;
	W[3].dmg = 100;  W[3].price = 750; W[3].open = 0;
	W[4].dmg = 140;  W[4].price = 1000; W[4].open = 0;
	W[5].dmg = 190;  W[5].price = 1400; W[5].open = 0;
	W[6].dmg = 240;  W[6].price = 1800; W[6].open = 0;
	W[7].dmg = 290;  W[7].price = 2500; W[7].open = 0;
	W[8].dmg = 1010;  W[8].price = 10100; W[8].open = 0;
}

//방어구 구조체 선언
typedef struct Defender_Status
{
	char def_name[20]; //방어구 이름
	int hp; //체력
	int price; //가격
	int open; //구매여부를 확인하기 위한 값
}Def;
Def D[9]; //방어구에 대하여 9칸짜리 배열 선언

//방어구 구조체 값 초기화(방어구 이름, 체력, 가격, 구매여부)
void initDef(Def *D) {
	strcpy(D[0].def_name, "나무방패");
	strcpy(D[1].def_name, "철방패");
	strcpy(D[2].def_name, "정령방패");
	strcpy(D[3].def_name, "바다구슬");
	strcpy(D[4].def_name, "아쿠아쉴드");
	strcpy(D[5].def_name, "배리어");
	strcpy(D[6].def_name, "포스쉴드");
	strcpy(D[7].def_name, "레이지쉴드");
	strcpy(D[8].def_name, "라이트쉴드");
	D[0].hp = 150;  D[0].price = 0; D[0].open = 1;
	D[1].hp = 300;  D[1].price = 100; D[1].open = 0;
	D[2].hp = 500;  D[2].price = 450; D[2].open = 0;
	D[3].hp = 750;  D[3].price = 700; D[3].open = 0;
	D[4].hp = 1000;  D[4].price = 950; D[4].open = 0;
	D[5].hp = 1500;  D[5].price = 1300; D[5].open = 0;
	D[6].hp = 2100;  D[6].price = 1700; D[6].open = 0;
	D[7].hp = 2800;  D[7].price = 2300; D[7].open = 0;
	D[8].hp = 13250;  D[8].price = 10325; D[8].open = 0;
}

//영웅 구조체 선언
typedef struct Hero_Status
{
	int atk; //공격력
	int nowhp; //현재 체력
	int stdhp; //최대 체력
	int W_num; //무기 번호
	int D_num; //방어구 번호
}Hero;
Hero H; //영웅 선언

//게임정보 구조체 선언
typedef struct Game_Status {
	int money;//총 골드
	int score; //점수
}Game;
Game G; //게임 정보 선언

//몬스터 구조체 선언
typedef struct Mob_Status {
	int hp_max;  //몬스터의 원래 체력
	int hp; //체력
	int atk; //공격력
	int gold; //죽으면 플레이어에게 주는 골드
	int mon_num; //몬스터가 죽은 수
	int mcol;//mcol번째 종류의 몬스터
}Mob;
Mob M; //몬스터 선언

//게임 설명서 출력
void printHowto() {
	//화면 출력
	int x, y;
	int bound[26][25] = {
	{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,6 }
	};
	for (x = 0; x < 26; x++)
	{
		for (y = 0; y < 25; y++)
		{
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
	}
	//설명 글
	gotoxy(WIDTH / 2 - 4, 2); tc(c_red); printf("게"); tc(c_green); printf("임 "); tc(c_cyan); printf("방"); tc(c_purple); printf("법"); tc(c_white);
	tc(c_white);
	tc(c_red); gotoxy(10, 7); printf("★"); gotoxy(38, 7);  printf("★"); gotoxy(12, 7); tc(c_white); printf("당신의 용사를 성장시키세요");
	tc(c_yellow);  gotoxy(10, 9); printf("★"); gotoxy(38, 9);  printf("★"); tc(c_white); gotoxy(12, 9); printf("   모험을 통해 돈을 모아  ");
	tc(c_cyan); gotoxy(10, 11); printf("★"); gotoxy(38, 11); printf("★"); tc(c_white); gotoxy(12, 11); printf("더 좋은 장비를 구매하세요!");
	tc(c_blue); gotoxy(10, 13); printf("★"); gotoxy(38, 13); printf("★"); tc(c_white); gotoxy(12, 13);printf(" 시간이 지날수록 강해지는 ");
	tc(c_purple); gotoxy(10, 15); printf("★"); gotoxy(38, 15); printf("★"); tc(c_white); gotoxy(12, 15);printf("  몬스터를 상대해보세요!  ");
	//'시작하려면 아무키나 누르세요'를 깜빡거리게 하기
	while (1) {
		gotoxy(11, 20);
		puts("시작하려면 아무키나 누르세요");
		Sleep(500);
		if (kbhit())
		{
			getch(); break;
		}
		gotoxy(11, 20);
		puts("                            ");
		Sleep(500);
	}
}

//게임 메인 화면을 출력
void printBoundGame() {
	int x, y;
	int bound[26][25] = {
		{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 7,1,1,1,1,1,1,1,1,1,1,1,1,1,9,1,1,1,1,1,1,1,1,1,8 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 7,1,1,1,1,1,1,1,1,1,1,1,1,1,8,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,10,1,1,1,1,1,1,1,1,1,6 }
	};
	for (x = 0; x < 26; x++)
	{
		for (y = 0; y < 25; y++)
		{
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else if (bound[x][y] == 7) printf("├ ");
			else if (bound[x][y] == 8) printf("┤ ");
			else if (bound[x][y] == 9) printf("┬ ");
			else if (bound[x][y] == 10) printf("┴ ");
			else printf("  ");
		}
	}
}

//게임 저장 및 불러오기 화면 출력
void printSave() {
	int x, y;
	int bound[26][25] = {
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,3,1,1,1,1,1,1,1,1,1,1,1,4,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,5,1,1,1,1,1,1,1,1,1,1,1,6,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,3,1,1,1,1,1,1,1,1,1,1,1,4,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,5,1,1,1,1,1,1,1,1,1,1,1,6,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },
	{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 }
	};
	for (x = 0; x < 26; x++)
	{
		for (y = 0; y < 25; y++)
		{
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else if (bound[x][y] == 7) printf("├ ");
			else if (bound[x][y] == 8) printf("┤ ");
			else printf("  ");
		}
	}
	gotoxy(18, 9); printf("▲  저  장  ▲");
	gotoxy(18, 16); printf("▼ 불러 오기 ▼");
}

//무기 구매 화면 출력
void printwpn() {
	//화면 출력
	gotoxy(0, 0);
	int x, y;
	int bound[26][25] = {
	{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,6 }
	};
	for (x = 0; x < 26; x++)
	{
		for (y = 0; y < 25; y++)
		{
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
	}
	gotoxy(WIDTH / 2 - 2, 2); printf("무기");
	gotoxy(8, 3); printf("무기번호 : 구매 / -> : 다음페이지");//어떤 키를 눌렀을 때 무엇이 실행되는지 표시
	//각 무기의 이름과, 번호, 공격력, 가격 출력
	gotoxy(7, 6); printf("%s", W[0].weapon_name); gotoxy(7, 5); printf("[1]"); gotoxy(5, 8); printf("ATK +%d", W[0].dmg); gotoxy(5, 9); printf("%4dgold", W[0].price);
	gotoxy(22, 6); printf("%s", W[1].weapon_name); gotoxy(23, 5); printf("[2]"); gotoxy(21, 8); printf("ATK +%d", W[1].dmg); gotoxy(21, 9); printf("%4dgold", W[1].price);
	gotoxy(38, 6); printf("%s", W[2].weapon_name); gotoxy(39, 5); printf("[3]"); gotoxy(37, 8); printf("ATK +%d", W[2].dmg); gotoxy(37, 9); printf("%4dgold", W[2].price);
	gotoxy(5, 13); printf("%s", W[3].weapon_name); gotoxy(7, 12); printf("[4]"); gotoxy(5, 15); printf("ATK +%d", W[3].dmg); gotoxy(5, 16); printf("%4dgold", W[3].price);
	gotoxy(21, 13); printf("%s", W[4].weapon_name); gotoxy(23, 12); printf("[5]"); gotoxy(21, 15);  printf("ATK +%d", W[4].dmg); gotoxy(21, 16); printf("%4dgold", W[4].price);
	gotoxy(37, 13); printf("%s", W[5].weapon_name); gotoxy(39, 12); printf("[6]"); gotoxy(37, 15); printf("ATK +%d", W[5].dmg); gotoxy(37, 16); printf("%4dgold", W[5].price);
	gotoxy(5, 20); printf("%s", W[6].weapon_name); gotoxy(7, 19); printf("[7]"); gotoxy(5, 22); printf("ATK +%d", W[6].dmg); gotoxy(5, 23); printf("%4dgold", W[6].price);
	gotoxy(20, 20); printf("%s", W[7].weapon_name); gotoxy(23, 19); printf("[8]"); gotoxy(21, 22);  printf("ATK +%d", W[7].dmg); gotoxy(21, 23); printf("%4dgold", W[7].price);
	gotoxy(36, 20); printf("%s", W[8].weapon_name); gotoxy(39, 19); printf("[9]"); gotoxy(37, 22);  printf("ATK +%d", W[8].dmg); gotoxy(37, 23); printf("%4dgold", W[8].price);
}

//방어구 구매 화면 출력
void printamr() {
	//화면 출력
	gotoxy(0, 0);
	int x, y;
	int bound[26][25] = {
	{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 2,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,0,3,1,1,1,1,1,4,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,0,2,0,0,0,0,0,2,2 },
	{ 2,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,0,5,1,1,1,1,1,6,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,6 }
	};
	for (x = 0; x < 26; x++)
	{
		for (y = 0; y < 25; y++)
		{
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
	}
	gotoxy(WIDTH / 2 - 3, 2); printf("방어구");
	gotoxy(8, 3); printf("장비번호 : 구매 / -> : 다음페이지");
	//방어구 이름, 방어구 번호, 체력, 가격 출력
	gotoxy(5, 6); printf("%s", D[0].def_name); gotoxy(7, 5); printf("[1]"); gotoxy(5, 8); printf(" HP +%d", D[0].hp); gotoxy(5, 9); printf("%4dgold", D[0].price);
	gotoxy(22, 6); printf("%s", D[1].def_name); gotoxy(23, 5); printf("[2]"); gotoxy(21, 8); printf(" HP +%d", D[1].hp); gotoxy(21, 9); printf("%4dgold", D[1].price);
	gotoxy(37, 6); printf("%s", D[2].def_name); gotoxy(39, 5); printf("[3]"); gotoxy(37, 8); printf(" HP +%d", D[2].hp); gotoxy(37, 9); printf("%4dgold", D[2].price);
	gotoxy(5, 13); printf("%s", D[3].def_name); gotoxy(7, 12); printf("[4]"); gotoxy(5, 15); printf(" HP +%d", D[3].hp); gotoxy(5, 16); printf("%4dgold", D[3].price);
	gotoxy(20, 13); printf("%s", D[4].def_name); gotoxy(23, 12); printf("[5]"); gotoxy(21, 15);  printf(" HP +%d", D[4].hp); gotoxy(21, 16); printf("%4dgold", D[4].price);
	gotoxy(38, 13); printf("%s", D[5].def_name); gotoxy(39, 12); printf("[6]"); gotoxy(37, 15); printf(" HP +%d", D[5].hp); gotoxy(37, 16); printf("%4dgold", D[5].price);
	gotoxy(5, 20); printf("%s", D[6].def_name); gotoxy(7, 19); printf("[7]"); gotoxy(5, 22); printf(" HP +%d", D[6].hp); gotoxy(5, 23); printf("%4dgold", D[6].price);
	gotoxy(20, 20); printf("%s", D[7].def_name); gotoxy(23, 19); printf("[8]"); gotoxy(21, 22);  printf(" HP +%d", D[7].hp); gotoxy(21, 23); printf("%4dgold", D[7].price);
	gotoxy(36, 20); printf("%s", D[8].def_name); gotoxy(39, 19); printf("[9]"); gotoxy(35, 22);  printf(" HP +%d", D[8].hp); gotoxy(37, 23); printf("%4dgold", D[8].price);
}

//총 골드 출력
void displayMoney()
{
	gotoxy(38, 2);
	tc(c_yellow); printf("%d", G.money); tc(c_white); printf(" gold");
}

//현재 플레이어의 무기 이름 출력
void displayWeapon()
{
	gotoxy(30, 17); printf("Weapon: ");
	tc(cc_green); printf("%s", W[H.W_num].weapon_name); tc(c_white);
}

//현재 플레이어의 방어구 이름 출력
void displayDef()
{
	gotoxy(30, 19); printf("Armor: ");
	tc(9); printf("%s", D[H.D_num].def_name); tc(c_white);
}

//현재 플레이어의 공격력 출력
void displayAtk() {
	gotoxy(30, 21); printf("ATK: ");
	tc(12); printf("%d", H.atk); tc(c_white);
}

//현재 단계 출력
void displayPhase() {
	gotoxy(15, 23); printf("Phase: ");
	printf("%d", M.mcol);
}

//현재 플레이어의 최대 체력 출력
void displayHP() {
	gotoxy(30, 23); printf("HP: ");
	tc(11); printf("%d", H.stdhp); tc(c_white);
}

//가격에 비해서 현재 가진 골드가 적을 때 "골드가 부족합니다!"를 출력
void printno() {
	gotoxy(17, 14); printf("골드가 부족합니다!");
	gotoxy(15, 15); printf("                     ");
	Sleep(500);
}

//구매화면에서 현재 플레이어의 무기나 방어구를 둘러싼 사각형의 색을 바꾸어 표시
void opencolor(int mapnum,int n) {
	tc(c_blue);//색 변환
			   //사각형 출력
	int x, y, bound[7][7] = {
		{ 3,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,2 },
	{ 5,1,1,1,1,1,6 }
	};
	gotoxy(2 + 16 * (n % 3), 4 + 7 * (n / 3));
	for (x = 0; x < 7; x++) {
		for (y = 0; y < 7; y++) {
			if (bound[x][y] == 1) printf("──");
			else if (bound[x][y] == 2) printf("│ ");
			else if (bound[x][y] == 3) printf("┌ ");
			else if (bound[x][y] == 4) printf("┐ ");
			else if (bound[x][y] == 5) printf("└ ");
			else if (bound[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
		gotoxy(2 + 16 * (n % 3), 5 + x + 7 * (n / 3));
	}
	tc(c_white);
	//사각형을 출력하면 그자리에 있던 것들이 가려지므로 현재 플레이어의 무기 이름 또는 방어구 이름과, 번호, 공격력 또는 체력, 가격을 다시 출력한다.
	//무기
	if (mapnum%2 == 0) {
		switch (n) {
		case 0:gotoxy(7, 6); printf("%s", W[0].weapon_name); gotoxy(7, 5); printf("[1]"); gotoxy(5, 8); printf("ATK +%d", W[0].dmg); gotoxy(5, 9); printf("%4dgold", W[0].price);
		case 1:gotoxy(22, 6); printf("%s", W[1].weapon_name); gotoxy(23, 5); printf("[2]"); gotoxy(21, 8); printf("ATK +%d", W[1].dmg); gotoxy(21, 9); printf("%4dgold", W[1].price);
		case 2:gotoxy(38, 6); printf("%s", W[2].weapon_name); gotoxy(39, 5); printf("[3]"); gotoxy(37, 8); printf("ATK +%d", W[2].dmg); gotoxy(37, 9); printf("%4dgold", W[2].price);
		case 3:gotoxy(5, 13); printf("%s", W[3].weapon_name); gotoxy(7, 12); printf("[4]"); gotoxy(5, 15); printf("ATK +%d", W[3].dmg); gotoxy(5, 16); printf("%4dgold", W[3].price);
		case 4:gotoxy(21, 13); printf("%s", W[4].weapon_name); gotoxy(23, 12); printf("[5]"); gotoxy(21, 15);  printf("ATK +%d", W[4].dmg); gotoxy(21, 16); printf("%4dgold", W[4].price);
		case 5:gotoxy(37, 13); printf("%s", W[5].weapon_name); gotoxy(39, 12); printf("[6]"); gotoxy(37, 15); printf("ATK +%d", W[5].dmg); gotoxy(37, 16); printf("%4dgold", W[5].price);
		case 6:gotoxy(5, 20); printf("%s", W[6].weapon_name); gotoxy(7, 19); printf("[7]"); gotoxy(5, 22); printf("ATK +%d", W[6].dmg); gotoxy(5, 23); printf("%4dgold", W[6].price);
		case 7:gotoxy(20, 20); printf("%s", W[7].weapon_name); gotoxy(23, 19); printf("[8]"); gotoxy(21, 22);  printf("ATK +%d", W[7].dmg); gotoxy(21, 23); printf("%4dgold", W[7].price);
		case 8:gotoxy(36, 20); printf("%s", W[8].weapon_name); gotoxy(39, 19); printf("[9]"); gotoxy(37, 22);  printf("ATK +%d", W[8].dmg); gotoxy(37, 23); printf("%4dgold", W[8].price);
		}
	}
	//방어구
	else {
		switch (n) {
		case 0:gotoxy(5, 6); printf("%s", D[0].def_name); gotoxy(7, 5); printf("[1]"); gotoxy(5, 8); printf(" HP +%d", D[0].hp); gotoxy(5, 9); printf("%4dgold", D[0].price);
		case 1:gotoxy(22, 6); printf("%s", D[1].def_name); gotoxy(23, 5); printf("[2]"); gotoxy(21, 8); printf(" HP +%d", D[1].hp); gotoxy(21, 9); printf("%4dgold", D[1].price);
		case 2:gotoxy(37, 6); printf("%s", D[2].def_name); gotoxy(39, 5); printf("[3]"); gotoxy(37, 8); printf(" HP +%d", D[2].hp); gotoxy(37, 9); printf("%4dgold", D[2].price);
		case 3:gotoxy(5, 13); printf("%s", D[3].def_name); gotoxy(7, 12); printf("[4]"); gotoxy(5, 15); printf(" HP +%d", D[3].hp); gotoxy(5, 16); printf("%4dgold", D[3].price);
		case 4:gotoxy(20, 13); printf("%s", D[4].def_name); gotoxy(23, 12); printf("[5]"); gotoxy(21, 15);  printf(" HP +%d", D[4].hp); gotoxy(21, 16); printf("%4dgold", D[4].price);
		case 5:gotoxy(38, 13); printf("%s", D[5].def_name); gotoxy(39, 12); printf("[6]"); gotoxy(37, 15); printf(" HP +%d", D[5].hp); gotoxy(37, 16); printf("%4dgold", D[5].price);
		case 6:gotoxy(5, 20); printf("%s", D[6].def_name); gotoxy(7, 19); printf("[7]"); gotoxy(5, 22); printf(" HP +%d", D[6].hp); gotoxy(5, 23); printf("%4dgold", D[6].price);
		case 7:gotoxy(20, 20); printf("%s", D[7].def_name); gotoxy(23, 19); printf("[8]"); gotoxy(21, 22);  printf(" HP +%d", D[7].hp); gotoxy(21, 23); printf("%4dgold", D[7].price);
		case 8:gotoxy(36, 20); printf("%s", D[8].def_name); gotoxy(39, 19); printf("[9]"); gotoxy(35, 22);  printf(" HP +%d", D[8].hp); gotoxy(37, 23); printf("%4dgold", D[8].price);
		}
	}
}

//체력바 출력
void hpBar(Hero H) {
	int i,j;
	gotoxy(26, 2); printf("            ");//이전의 체력상태출력 표시를 지움
	gotoxy(26, 2); printf("%d/%d", H.nowhp, H.stdhp);//현재의 체력상태를 출력(현재체력/최대체력)
	for (i = 0; i < 10 - H.nowhp * 10 / H.stdhp; i++)
	{
		for (j = 0; j < i; j++)
		{
			gotoxy(25 - (i * 2), 2); printf("□");//체력이 10%씩 감소할 때마다 빈 사각형을 출력
		}
	}
}

//몬스터체력바 출력
void MhpBar(Mob M) {
	int i,j;
	gotoxy(17, 22); printf("          ");//이전의 체력상태출력 표시를 지움
	gotoxy(17, 22); printf("%d/%d", M.hp, M.hp_max);//현재의 체력상태를 출력(현재체력/최대체력)
	for (i = 0; i < 5 - M.hp * 5 / M.hp_max; i++)
	{
		for (j = 0; j < i; j++)
		{
			gotoxy(14 - (j * 2), 22); printf("□");//체력이 20%씩 감소할 때마다 빈 사각형을 출력
		}
	}
}

//게임 시간 출력
void displayGametime(int gametime) {
	gotoxy(2, 17); printf("Time: ");
	tc(c_cyan);//색 변환
	gotoxy(8, 17); printf("%02d:%02d", gametime / 60, gametime % 60);//분,초 단위로 출력
	tc(c_white);//색 변환
}

//현재 게임에서 얻은 골드 출력
void displayNowgold(int nowgold) {
	gotoxy(14, 17); printf("Gold: ");
	gotoxy(20, 17); printf("      ");//이전의 골드 값을 지움
	tc(c_yellow); gotoxy(20, 17); printf("%d", nowgold);//노란색으로 현재의 골드 값을 출력
	tc(c_white);//색 변환 (흰색)
}

//게임이 종료 되었을 때, 게임 시간과, 얻은 골드를 출력
void printgameover(int gametime, int nowgold) {
	//화면 출력
	int x, y;
	char ch;
	int a[11][16] =
	{
		{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,6 }
	};
	gotoxy(9, 9);
	for (x = 0; x < 11; x++)
	{
		for (y = 0; y < 16; y++)
		{
			if (a[x][y] == 1) printf("──");
			else if (a[x][y] == 2) printf("│ ");
			else if (a[x][y] == 3) printf("┌ ");
			else if (a[x][y] == 4) printf("┐ ");
			else if (a[x][y] == 5) printf("└ ");
			else if (a[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
		gotoxy(9, 10 + x);
	}
	gotoxy(17, 11);  printf("!!! Game Over !!!"); 
	gotoxy(19, 13); printf("Time : ");
	tc(c_cyan); gotoxy(26, 13); printf("%02d : %02d", gametime / 60, gametime % 60);//시간 출력
	tc(c_white); gotoxy(19, 15); printf("Gold : ");
	tc(c_yellow); gotoxy(26, 15); printf("%d", nowgold);//골드 출력
	tc(c_white);
	//엔터키를 누르면 다음 화면으로 넘어감을 표시
	while (1) {
		gotoxy(20, 17); printf("Press Enter");
		Sleep(500);
		if (kbhit())
		{
			ch = getch();
			if (ch == ENTER) break;
		}
		gotoxy(20, 17); printf("           ");
		Sleep(500);
	}
}

//게임 저장
void SaveData() {
	FILE *SWeaponData = fopen("WeaponDataBase.txt", "w");//무기 데이터를 저장할 파일
	FILE *SDefData = fopen("DefDataBase.txt", "w");//방어구 데이터를 저장할 파일
	FILE *SGoldHeroData = fopen("GoldHeroDataBase.txt", "w");//총 골드와 영웅의 현재 무기, 방어구를 저장할 파일
	for (int i = 0; i < 9; i++) fprintf(SWeaponData, "%d\n", W[i].open);//무기 데이터 저장
	for (int i = 0; i < 9; i++) fprintf(SDefData, "%d\n", D[i].open);//방어구 데이터 저장
	for (int i = 0; i < 4; i++)
	{
		if (i == 0) fprintf(SGoldHeroData, "%d\n", G.money);//총 골드 저장
		if (i == 1) fprintf(SGoldHeroData, "%d\n", H.W_num);//현재 무기 저장
		if (i == 2) fprintf(SGoldHeroData, "%d\n", H.D_num);//현재 방어구 저장
		if (i == 3) fprintf(SGoldHeroData, "%d\n", G.score);//최고 기록 저장
	}
	fclose(SWeaponData);
	fclose(SDefData);
	fclose(SGoldHeroData);
	//파일 닫음
}

//게임 불러오기
void LoadData() {
	FILE *LWeaponData = fopen("WeaponDataBase.txt", "r");//무기 데이터를 저장한 파일
	FILE *LDefData = fopen("DefDataBase.txt", "r");//방어구 데이터를 저장한 파일
	FILE *LGoldHeroData = fopen("GoldHeroDataBase.txt", "r");//총 골드와 영웅의 현재 무기, 방어구를 저장한 파일
	int LWPD[9];//무기 데이터를 불러올 배열
	int LDFD[9];//방어구 데이터를 불러올 배열
	int LGHD[4];//총 골드와 플레이어의 무기, 방어구 데이터를 불러올 배열
	for (int i = 0; i < 9; i++) fscanf(LWeaponData, "%d", &LWPD[i]);//배열에 무기 데이터 입력
	for (int i = 0; i < 9; i++) fscanf(LDefData, "%d", &LDFD[i]);//배열에 방어구 데이터 입력
	for (int i = 0; i < 4; i++) fscanf(LGoldHeroData, "%d", &LGHD[i]);//배열에 총 골드와 플레이어의 무기, 방어구 데이터 입력
	for (int i = 0; i < 9; i++) W[i].open = LWPD[i];
	for (int i = 0; i < 9; i++) D[i].open = LDFD[i]; 
		
	G.money = LGHD[0];
	H.W_num = LGHD[1];
	H.D_num = LGHD[2];
	G.score = LGHD[3];
	//배열에 있는 값을 각각 원래 구조체의 값에 입력
	fclose(LWeaponData);
	fclose(LDefData);
	fclose(LGoldHeroData);
	//파일 닫음
}

//콘솔창에 메시지를 출력할 때 테두리로 사용할 사각형 출력
void printbox() {
	int x, y;
	int ask[11][16] =
	{
		{ 3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,4 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2 },
	{ 5,1,1,1,1,1,1,1,1,1,1,1,1,1,1,6 }
	};
	gotoxy(9, 9);
	for (x = 0; x < 11; x++)
	{
		for (y = 0; y < 16; y++)
		{
			if (ask[x][y] == 1) printf("──");
			else if (ask[x][y] == 2) printf("│ ");
			else if (ask[x][y] == 3) printf("┌ ");
			else if (ask[x][y] == 4) printf("┐ ");
			else if (ask[x][y] == 5) printf("└ ");
			else if (ask[x][y] == 6) printf("┘ ");
			else printf("  ");
		}
		gotoxy(9, 10 + x);
	}
}

//아이템을 구매하려고 했을 때, 구매의사를 물어보는 메시지 출력
void printask() {
	printbox();
	gotoxy(17, 14); printf("구매하시겠습니까?");
	gotoxy(15, 15); printf("예(Enter)/아니오(Esc)");
}

//c키를 눌렀을 때 게임화면으로 돌아감을 표시
void backc() {
	gotoxy(8, 23); printf("'c'를 누르면 게임화면으로 돌아갑니다.");
}

//어떤 키를 눌렀을 때 어떤 명령이 실행되는지 표시
void gamekey() {
	gotoxy(7, 9); printf("SPACE : 전투시작 / ESC : 저장&불러오기");
}
