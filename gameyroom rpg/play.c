/*
모험을 통해 용사를 성장시켜 더 많은 몬스터를 물리칠 수 있도록 하는 게임. 
전투에서 얻은 골드로 더 좋은 장비를 얻을 수 있다.
mapnum를 출력한 화면의 역할에 따라 숫자를 지정하여 while문안에서 mapnum에 따라 실행되는 명령이 달라지도록 했다.
이미지는 GDI를 사용하여 출력했다.
*/
#include "fun.h"//함수가 있는 헤더파일


int main() {
	clearCursor();//커서를 없앰
	srand(time(0));
	HWND hWnd = getConsoleWindowHandle(); //콘솔 윈도우의 HWND 핸들을 가져옵니다.
	dpi = GetDPI(hWnd);//gdi를 사용하기 위해서 지정해야 할것들 지정
	int a = 1;//배경 출력에 필요한 변수 1로 초기화
	int	n = 10;//몬스터 체력증가량 10
	wchar_t filename[100];
	int gametime = 0;//게임시간 = 0
	int nowgold = 0;//현재 골드 = 0
	int mapnum = 2;//화면번호 = 2
	G.score = 0;//최고 점수 = 0
	PlaySound(TEXT(remi), 0, SND_FILENAME | SND_LOOP | SND_ASYNC);//배경음악 재생
	G.money = 0;//전체 골드 = 0
	M.mcol = 1;//1단계
	char ch, ch2;//키보드 입력을 받기 위한 변수
	int chkn = 1, chkn2 = 1, chkn3 = 1;//명령 실행 여부를 확인 하기 위한 변수
	int count = 0;//게임 시간을 측정하기 위한 변수
	initWeapon(W);//무기 구조체의 값 초기화
	initDef(D);//방어구 구조체의 값 초기화
	H.W_num = 0;//현재 플레이어의 무기 번호 = 0 
	H.D_num = 0;//현재 플레이어의 방어구 번호 = 0
	H.stdhp = D[0].hp;//플레이어의 최대체력 = 0번 방어구의 체력
	H.nowhp = H.stdhp;//플레이어의 현재체력 = 플레이어의 최대체력
	H.atk = W[0].dmg;//플레이어의 공격력 = 0번 무기의 공격력
	resizeConsole(WIDTH, HEIGHT);//콘솔창 크기 변경
	gameyroomflow();//'GAMEYROOM RPG'를 색깔을 바꿔가면 순서대로 출력
	displaystart(); //'GAMEYROOM RPG'를 깜빡이게 하며 키보드 입력을 받으면 종료됨
	system("cls");//화면을 지움
	printHowto();//게임 설명서 출력
	system("cls");//화면을 지움
	printBoundGame();//게임 메인 화면을 출력
	while (1) {
		if (mapnum == 2) {//화면 번호가 2 일때
			gamekey();//어떤 키를 눌렀을 때 어떤 명령이 실행되는지 표시
			displayMoney();//총 골드 출력
			displayWeapon();//현재 플레이어의 무기 이름 출력
			displayDef();//현재 플레이어의 방어구 이름 출력
			displayHP();//현재 플레이어의 최대 체력 출력
			displayAtk();//현재 플레이어의 공격력 출력
			displayGametime(gametime);//게임 시간 출력
			if (chkn3) {
				displayNowgold(nowgold);//현재 게임에서 얻은 골드 출력
				gotoxy(2, 2); printf("HP");
				gotoxy(5, 2); tc(c_red); printf("■■■■■■■■■■ "); tc(c_white);
				printf("%d/%d", H.nowhp, H.stdhp);//체력바와 현재 체력/최대체력 출력
				gotoxy(11, 20); printf("MONSTER");
				gotoxy(3, 22); printf("HP "); tc(c_red); printf("■■■■■ "); tc(c_white);
				printf("100/100");//몬스터의 체력바, 현재 체력/최대체력 출력
				gotoxy(3, 23); printf("ATK: 15");//기본 공격력 출력
				displayPhase(M.mcol);//기본 단계 출력
				chkn3 = 0;//체크3값 = 0;
				gotoxy(3, 24); printf("최고 기록 : %d", G.score);//점수 최고 기록 출력
			}
			
			if (kbhit()) {
				ch = getch();
				if (ch == SPACE) {//스페이스바를 눌렀을 때
					gotoxy(7, 9); printf("                                      ");//gamekey함수로 출력된 메시지를 지움
					mapnum = 8;//화면 번호 8
				}
				else if (ch == ESC)
				{//ESC를 눌렀을 때
					system("cls");//화면 지움
					printSave();//게임 저장 및 불러오기 화면 출력
					mapnum = 3;//화면 번호 3
				}
			}
		}
		if (mapnum == 3) {//화면 번호가 3일때
			backc();//c키를 눌렀을 때 게임화면으로 돌아감을 표시
			while (1) {
				if (kbhit()) {
					ch = getch();
					if (ch == UP) {//위 방향키를 눌렀을때
						printbox();//사각형 테두리 출력
						SaveData();//데이터 저장
						gotoxy(19, 14);
						printf("저장되었습니다.");
						Sleep(1000);
						system("cls");
						printSave();//게임 저장 및 불러오기 화면 출력
						backc();
					}
					else if (ch == DOWN) {//아래 방향키를 눌렀을때
						printbox();//사각형 테두리 출력
						LoadData();//데이터 저장
						gotoxy(19, 14);
						printf(" 불러왔습니다. ");
						Sleep(1000);
						system("cls");
						printSave();//게임 저장 및 불러오기 화면 출력
						backc();//c를 누르면 전 화면으로 감을 출력
					}
					else if (ch == 'c') {//c를 눌렀을 때
						system("cls");
						break;//다음 명령 실행
					}
				}
			}
			H.stdhp = D[H.D_num].hp;//플레이어의 최대체력은 플레이어의 현재 방어구의 체력
			H.nowhp = H.stdhp;//플레이어의 현재체력은 플레이어의 최대체력
			H.atk = W[H.W_num].dmg;//플레이어의 공격력은 플에이어의 현재 무기의 공격력
			printBoundGame();//게임 메인 화면을 출력
			mapnum = 2;//화면 번호 2
			chkn3 = 1;//체크3 값 1
		}
		if (mapnum == 4)
		{//화면 번호가 4일때
			if (chkn) { opencolor(mapnum,H.W_num); displayMoney(); chkn = 0; }
			//chkn=1일때, 구매화면에서 현재 플레이어의 무기를 둘러싼 사각형의 색을 바꾸어 표시하고 총 골드를 출력하며 chkn값을 0으로 함
			if (kbhit())
			{
				ch = getch();
				if (ch >= '1' && ch <= '9')
				{//1부터 9까지 키를 눌렀을때
					if (W[ch - 49].open == 0)//무기를 구매하지 않았다면
					{
						printask();//아이템을 구매하려고 했을 때, 구매의사를 물어보는 메시지 출력
						mapnum = 6;//화면 번호 6
					}
					else
					{
						H.W_num = ch - 49;//플레이어의 무기 번호 = 입력받은 숫자의 아스키코드 값-49 = 숫자 - 1
						H.atk = W[H.W_num].dmg;//플레이어의 공격력 = 플레이어의 현재무기의 공격력
						printwpn();//무기 구매 화면 출력
						displayMoney();//총 골드 출력
						opencolor(mapnum,H.W_num);//구매화면에서 현재 플레이어의 무기를 둘러싼 사각형의 색을 바꾸어 표시
					}
				}
				else if (ch == RIGHT) {
					//오른쪽 방향키를 눌렀을 때
					mapnum = 5;//화면 번호 5
					system("cls");//화면 지움
					chkn = 1;//체크값을 1로 바꿈
					printamr();//방어구 구매 화면 출력
				}
			}
		}
		if (mapnum == 5) {
			if (chkn2) { opencolor(mapnum,H.D_num); displayMoney(); chkn2 = 0; }
			//chkn2=1일때, 구매화면에서 현재 플레이어의 방어구를 둘러싼 사각형의 색을 바꾸어 표시하고 총 골드를 출력하며 chkn값을 0으로 함
			if (kbhit()) {
				ch = getch();
				if (ch >= '1' && ch <= '9')
				{//1부터 9까지 키를 눌렀을때
					if (D[ch - 49].open == 0)
					{
						printask();//아이템을 구매하려고 했을 때, 구매의사를 물어보는 메시지 출력
						mapnum = 7;//화면 번호 7
					}
					else
					{
						H.D_num = ch - 49;//플레이어의 방어구 번호 = 입력받은 숫자의 아스키코드 값-49 = 숫자 - 1
						H.stdhp = D[H.D_num].hp;//플레이어의 체력 = 플레이어의 현재 방어구의 체력
						H.nowhp = H.stdhp;//플레이어의 현재 체력 = 플레이어의 최대 체력
						printamr();//무기 구매 화면 출력
						displayMoney();//총 골드 출력
						opencolor(mapnum,H.D_num);//구매화면에서 현재 플레이어의 방어구를 둘러싼 사각형의 색을 바꾸어 표시
					}
				}
				else if (ch == RIGHT) {
					//오른쪽 방향키를 눌렀을 때
					mapnum = 2;//화면 번호 2
					system("cls");//화면 지움
					chkn2 = 1;//체크2값을 1로 바꿈
					printBoundGame();//게임 메인 화면을 출력
					displayMoney();//총 골드 출력
					chkn3 = 1;//체크3값을 1로 바꿈
				}
			}
		}
		if (mapnum == 6) {
			if (kbhit())
			{
				ch2 = getch();
				if (ch2 == ENTER)
				{//엔터키를 눌렀을 때
					//현재 총 골드가 무기 가격보다 적다면
					if (G.money < W[ch - 49].price)
					{
						printno();//가격에 비해서 현재 가진 골드가 적을 때 "골드가 부족합니다!"를 출력
						printwpn();//무기 구매 화면 출력
						opencolor(mapnum,H.W_num);//구매화면에서 현재 플레이어의 무기를 둘러싼 사각형의 색을 바꾸어 표시
						mapnum = 4;//화면 번호 4
						displayMoney();//총 골드 출력
					}
					//현재 총 골드가 무기 가격보다 많다면
					else if (G.money >= W[ch - 49].price)
					{
						H.W_num = ch - 49;//플레이어의 무기 번호 = 입력받은 숫자의 아스키코드 값-49 = 숫자 - 1
						W[H.W_num].open = 1;//플레이어가 이 무기를 구매함
						H.atk = W[H.W_num].dmg;//플레이어의 공격력 = 플레이어의 무기의 공격력
						G.money = G.money - W[H.W_num].price; //총 골드에서 플레이어가 구매한 무기의 가격만큼 뺀다
						displayMoney();//총 골드 출력
						mapnum = 4;//화면 번호 4
						printwpn();//무기 구매 화면 출력
						displayMoney();//총 골드 출력
						opencolor(mapnum,H.W_num);//구매화면에서 현재 플레이어의 무기를 둘러싼 사각형의 색을 바꾸어 표시
					}
				}
				else if (ch2 == ESC)
				{//ESC를 눌렀을 때
					mapnum = 4;//화면 번호 4
					printwpn();//무기 구매 화면 출력
					chkn = 1;//체크 값은 1
				}
			}
		}
		if (mapnum == 7) {
			if (kbhit())
			{
				ch2 = getch();
				if (ch2 == ENTER)
				{//엔터키를 눌렀을 때
				 //현재 총 골드가 방어구 가격보다 적다면
					if (G.money < D[ch - 49].price)
					{
						printno();//가격에 비해서 현재 가진 골드가 적을 때 "골드가 부족합니다!"를 출력
						printamr();//방어구 구매 화면 출력
						opencolor(mapnum,H.D_num);//구매화면에서 현재 플레이어의 방어구를 둘러싼 사각형의 색을 바꾸어 표시
						mapnum = 5;//화면 번호 5
						displayMoney();//총 골드 출력
					}
					//현재 총 골드가 무기 가격보다 많다면
					else if (G.money >= D[ch - 49].price)
					{
						H.D_num = ch - 49;//플레이어의 방어구 번호 = 입력받은 숫자의 아스키코드 값-49 = 숫자 - 1
						D[H.D_num].open = 1;//플레이어가 이 방어구를 구매함
						H.stdhp = D[H.D_num].hp;//플레이어의 최대 체력 = 플레이어의 방어구의 체력
						H.nowhp = H.stdhp;//플레이어의 현재 체력 = 플레이어의 최대 체력
						G.money = G.money - D[H.D_num].price;//총 골드에서 플레이어가 구매한 방어구의 가격만큼 뺀다
						mapnum = 5;//화면 번호 5
						printamr();//방어구 구매 화면 출력
						displayMoney();//총 골드 출력
						opencolor(mapnum,H.D_num);//구매화면에서 현재 플레이어의 방어구를 둘러싼 사각형의 색을 바꾸어 표시
					}
				}
				else if (ch2 == ESC)
				{//ESC를 눌렀을 때
					mapnum = 5;//화면 번호 5
					printamr();//방어구 구매 화면 출력
					chkn2 = 1;//체크2는 1
				}
			}
		}
		if (mapnum == 8)
		{
			PlaySound(NULL, 0, 0);//bgm정지
			PlaySound(TEXT(phase1), 0, SND_FILENAME | SND_LOOP | SND_ASYNC);//1단계 bgm 재생
			M.mcol = 1;//1단계
			M.mon_num = 1;//M.mon_num번째 몬스터 : 1로 초기화
			M.hp_max = 100;//1단계 몬스터 초기 최대체력 100
			M.hp = M.hp_max;//몬스터의 현재체력 = 최대체력
			M.atk = 15;//1단계 몬스터 공격력 = 15
			int i = 1;
			X__ = 0;
			Y__ = 0;
			X_ = 640;
			Y_ = 250;

			while (1)
			{
				if (H.nowhp == 0) break;
				//플레이어의 체력이 0이 아닌 동안

				X_ = X_ - 30;//X_좌표는 30칸씩 이동
				if (X_ < 195) X_ = 195;//X_좌표가 195이하로 되면 195로 고정
				if (i > 4)
					i = 1;//i가 4보다 크면 1로 초기화(슬라임의 애니매이션을 위한 이미지의 이름 숫자)
				wchar_t filecnt[100];
				if (a > 288)//a가 288보다 크면 1로 초기화(배경을 출력할 이미지의 이름의 숫자)
					a = 1;

				swprintf(filename, 100, L"1_background_%d.bmp", a); // 배경을 출력
				groundUnits[1].sprite = (HBITMAP)LoadImage(NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);//배경을 불러옴
				a++; //배경의 애니매이션을 위함
				swprintf(filecnt, 100, L"%d_slime_%d.bmp", M.mcol, i); // 슬라임 출력
				groundUnits[0].sprite = (HBITMAP)LoadImage(NULL, filecnt, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);//슬라임을 불러옴
				long long oldTime = GetTickCount64(); // 배경과 슬라임을 다시 칠해주는 딜레이 시간
				paint(hWnd); // 
				long long nowTime = GetTickCount64(); // 배경과 슬라임을 다시 칠해주는 딜레이 시간

				if (nowTime - oldTime < 200)
					Sleep(200 - (nowTime - oldTime)); // 배경과 슬라임을 다시 칠해주는 시간을 0.2초로 지정
				i++;//i증가

				displayPhase();//단계출력

				if (count % 5 == 0) {//count가 5의 배수일때
					gametime++;//1초 계산
					displayGametime(gametime);//게임 시간 계산
				}
				if (X_ == 195) {
					//몬스터의 X_좌표가 195까지 왔을 때 전투 시작
					if (count % 5 == 0)
					{
						M.hp -= H.atk;//몬스터의 현재체력은 플레이어의 공격력만큼 감소
						if (M.hp <= 0) M.hp = 0;//체력은 0까지만감소함
						MhpBar(M);//몬스터체력바 표시
					}

					if (count % 7 == 0) {//count4가 7의 배수일때
						H.nowhp -= M.atk;//플레이어의 현재체력은 몬스터의 공격력만큼 감소
						if (H.nowhp <= 0)H.nowhp = 0;//플레이어의 체력은 0까지만 감소
						hpBar(H);//플레이어체력바 표시
					}
				}
				if (M.hp == 0) {//몬스터의 체력이 0이라면
					if (M.mon_num == 21) {
						//21번째 몬스터부터
						PlaySound(NULL, 0, 0);//bgm정지
						PlaySound(TEXT(phase2), 0, SND_FILENAME | SND_LOOP | SND_ASYNC);//2단계 bgm 재생
						M.mcol = 2;//몬스터 종류 2
						M.atk = 100;//몬스터 공격력 100
						M.hp_max = 400;//몬스터 최대 체력 400
						n = 20;//몬스터 체력 증가량 20
					}
					if (M.mon_num == 51) {
						//51번째 몬스터부터
						PlaySound(NULL, 0, 0);//bgm정지
						PlaySound(TEXT(phase3), 0, SND_FILENAME | SND_LOOP | SND_ASYNC);//3단계 bgm 재생
						M.mcol = 3;//몬스터 종류 3
						M.atk = 250;//몬스터 공격력 300
						M.hp_max = 1500; //몬스터 최대 체력 1500
						n = 35; //몬스터 체력 증가량 35
					}
					if (M.mon_num <= 20)
						M.atk += 2;//20번째이하의 몬스터는 공격력 1씩 증가

					if (M.mon_num > 20 && M.mon_num <= 50)
						M.atk += 5;//21번째부터 50번째까지 몬스터는 공격력 2씩 증가

					if (M.mon_num > 50)
						M.atk += 15;//51번째부터 몬스터 공격력 4씩 증가
					gotoxy(8, 23); printf("%d", M.atk);
					X_ = 700;
					M.mon_num++;
					M.hp_max = M.hp_max + n;//몬스터 최대체력 증가
					M.hp = M.hp_max;//몬스터의 현재체력 = 최대체력
					gotoxy(3, 22); printf("HP "); tc(c_red); printf("■■■■■ "); tc(c_white);
					gotoxy(17, 22); printf("          ");//이전의 체력상태출력 표시를 지움
					gotoxy(17, 22); printf("%d/%d", M.hp, M.hp_max);//현재의 체력상태를 출력(현재체력/최대체력)
					nowgold += (15 * (M.mcol * 2 - 1) + rand() % 10 + 1); //몬스터가 주는 돈 = 1~10 까지 랜덤 +10*(단계*2-1)
					displayNowgold(nowgold);//현재 골드 출력
				
				}


				Sleep(10); // 초 측정
				count++;//while문이 몇 번반복되었는지 계산
			}
			system("cls");
			printBoundGame();
			displayWeapon();//현재 플레이어의 무기 이름 출력
			displayDef();//현재 플레이어의 방어구 이름 출력
			displayHP();//현재 플레이어의 최대 체력 출력
			displayAtk();//현재 플레이어의 공격력 출력
			displayGametime(gametime);//게임 시간 출력
			gotoxy(2, 2); printf("HP");
			gotoxy(5, 2); printf("□□□□□□□□□□ ");
			printf("%d/%d", 0, H.stdhp);//체력바와 현재 체력/최대체력 출력
			gotoxy(11, 20); printf("MONSTER");
			gotoxy(3, 22); printf("HP "); tc(c_red); printf("■■■■■ "); tc(c_white);
			MhpBar(M);
			G.money += nowgold;//게임에서 얻은 골드를 총 골드에 더함
			displayMoney();//총 골드 출력

			if (G.score <= M.mon_num){
				G.score = M.mon_num;//최대 점수는 지금까지 죽인 몬스터 수
			}
			printgameover(gametime, nowgold);//게임이 종료 되었을 때, 게임 시간과, 얻은 골드를 출력
			PlaySound(NULL, 0, 0);//bgm정지
			PlaySound(TEXT(remi), 0, SND_FILENAME | SND_LOOP | SND_ASYNC);
			nowgold = 0;//게임에서 얻은 골드 =  0
			gametime = 0;//게임 시간 = 0
			n = 10;//몬스터 체력 증가량 10
			H.nowhp = D[H.D_num].hp;//플레이어의 현재 체력 = 플레이어의 현재 방어구의 체력
			system("cls");//화면을 지움
			mapnum = 4;//화면 번호 4
			printwpn();//무기 구매 화면 출력
		}
	}
	getchar();
}//main