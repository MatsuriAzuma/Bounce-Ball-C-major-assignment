#include<stdio.h>
#include<windows.h>
#include<conio.h>//ui的等待
#include<time.h>//创造随机数
int PaddleReadDir();//监听方向键
void PutText(char canvas[][61], int x, int y, const char* text);//ui
int main()
{
	void GotoXY(int x, int y);
	//=======================定义画布=======================
	char canvas[23][61];
	for (int y = 0;y < 23;y++)
	{
		for (int x = 0;x < 60;x++)
		{
			canvas[y][x] = ' ';
		}
	}

	//=======================定义UI=======================
	/*
	for (int x = 0;x < 60;x++)
	{
		canvas[1][x] = '#';
	}
	for (int y = 1;y < 23;y++)
	{
		canvas[y][0] = '#';
		canvas[y][59] = '#';
	}
	*/
	//=======================定义HUD======================
	int score = 0;
	int lives = 3;
	int level = 0;
	int hitTimes = 0;
	char hud[61];
	int win = 0;

	//=======================展示HUD======================
	/*
	sprintf_s(hud, sizeof(hud), "SCORE:%-4d  LIVES:%d    LEVEL:%d", score, lives,level);
	for (int i = 0; hud[i] != '\0' && 1 + i < 59; i++)
	{
		canvas[0][1 + i] = hud[i];
	}


	//=======================展示UI=======================
	for (int y = 0;y < 23;y++)
	{
		canvas[y][60] = '\0';
		printf("%s\n", canvas[y]);
		
	}
	*/


	//=======================小球初始化=======================
	srand((unsigned)time(NULL));//取种子的必备设置
	int xSpeed = (rand() % 2 == 0) ? -1 : 1;
	int ySpeed = -1;

	Sleep(200);
	int test = 1;

	int yRecord = 20;

	//=======================小球随机位置发球=======================
	int xRecord = (rand() % 58 + 1);
	//=======================小球发球位置避免过偏=======================
	if (xRecord < 3)
	{
		xRecord = 3;
	}
	if (xRecord > 56)
	{
		xRecord = 56;
	}

	//=======================挡板初始化=======================
	

	int boardY= yRecord + 1;
	int boardX = xRecord;
	
	//防越界
	if (boardX < 5)
	{
		boardX = 5;
	}
	if (boardX > 56)
	{
		boardX = 56;
	}
	//画板子
	for (int i = -4;i < 3;i++)
	{
		canvas[boardY][boardX + i] = '=';
	}

	//=======================砖块=======================
	int bricks[4][6];          /* 1 = 还在，0 = 已打掉 */
	int bricksLeft = 24;

	for (int r = 0;r < 4;r++)
	{
		for (int c = 0;c < 6;c++)
		{
			bricks[r][c] = 1;
		}
	}

	//=======================主页面=======================
	/* 先清空，把边框和 HUD 盖掉，菜单是干净的一屏 */
	for (int y = 0;y < 23;y++)
	{
		for (int x = 0;x < 60;x++)
		{
			canvas[y][x] = ' ';
		}
	}

	/* 画外框：x 8~51，y 5~13 */
	for (int x = 8; x <= 51; x++)
	{
		canvas[5][x] = '-';
		canvas[13][x] = '-';
	}
	for (int y = 5; y <= 13; y++)
	{
		canvas[y][8] = '|';
		canvas[y][51] = '|';
	}
	canvas[5][8] = '+';
	canvas[5][51] = '+';
	canvas[13][8] = '+';
	canvas[13][51] = '+';

	/* 文字 */
	PutText(canvas, 19, 7, "B O U N C E   B A L L");
	PutText(canvas, 12, 9, "A / D  or Left / Right : move paddle");
	PutText(canvas, 12, 10, "SPACE : start        Q / ESC : quit");
	PutText(canvas, 13, 12, "Catch the ball, don't let it fall!");

	/* 框外的提示 */
	PutText(canvas, 16, 16, ">>> Press SPACE to start <<<");

	/* 输出这一屏 */
	for (int y = 0;y < 23;y++)
	{
		canvas[y][60] = '\0';
		printf("%s\n", canvas[y]);
	}

	/* 等空格 */
	while (!(GetAsyncKeyState(VK_SPACE) & 0x8000))
	{
		if (GetAsyncKeyState('Q') & 0x8000)
		{
			return 0;
		}
		if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
		{
			return 0;
		}
		Sleep(10);
	}
	while (GetAsyncKeyState(VK_SPACE) & 0x8000)
	{
		Sleep(10);
	}

	system("cls");

	//=======================内部进程=======================
	int ballRefresh = 6;
	int ballTick = 0;
	while (test == 1)
	{

		GotoXY(0, 0);
		for (int y = 0;y < 23;y++)
		{
			for (int x = 0;x < 60;x++)
			{
				canvas[y][x] = ' ';
			}
		}
		for (int x = 0;x < 60;x++)
		{
			canvas[1][x] = '#';
		}
		for (int y = 1;y < 23;y++)
		{
			canvas[y][0] = '#';
			canvas[y][59] = '#';
		}
		sprintf_s(hud, sizeof(hud), "SCORE:%-4d  LIVES:%d    LEVEL:%d", score, lives, level);
		for (int i = 0; hud[i] != '\0' && 1 + i < 59; i++)
		{
			canvas[0][1 + i] = hud[i];
		}

		//=======================画砖块=======================
		for (int r = 0;r < 4;r++)
		{
			for (int c = 0;c < 6;c++)
			{
				if (bricks[r][c] == 1)
				{
					for (int i = 0;i < 8;i++)
					{
						canvas[4 + r][1 + c * 10 + i] = '*';
					}
				}
			}
		}

		//=======================挡板位置更新=======================

		for (int i = -4;i < 3;i++)
		{
			canvas[boardY][boardX + i] = ' ';
		}

		boardX += 2 * PaddleReadDir();

		//防板子越界
		if (boardX < 5)
		{
			boardX = 5;
		}
		if (boardX > 56)
		{
			boardX = 56;
		}

		for (int i = -4;i < 3;i++)
		{
			canvas[boardY][boardX + i] = '=';
		}

		ballTick++;
		
		if (ballTick >= ballRefresh)
		{
			//=======================碰到上墙=======================
			if (yRecord + ySpeed == 1)
			{
				ySpeed = -ySpeed;
			}
			//=======================碰到左/右墙=======================
			if (xRecord + xSpeed == 0 || xRecord + xSpeed == 59)
			{
				xSpeed = -xSpeed;
			}








			//=======================碰到挡板=======================
			if (yRecord + ySpeed > 0 && yRecord + ySpeed < 23 && xRecord + xSpeed < 60 && xRecord + xSpeed>0 && canvas[yRecord + ySpeed][xRecord + xSpeed] == '=')
			{
				ySpeed = -ySpeed;
				if (PaddleReadDir() * xSpeed < 0)
				{
					xSpeed = -xSpeed;
				}
				score++;
				hitTimes++;
			}

			//=======================碰到砖块=======================
			if (yRecord + ySpeed > 0 && yRecord + ySpeed < 23 && xRecord + xSpeed < 60 && xRecord + xSpeed > 0 && canvas[yRecord + ySpeed][xRecord + xSpeed] == '*')
			{
				int c = (xRecord + xSpeed - 1) / 10;
				int r = (yRecord + ySpeed) - 4;

				if (r >= 0 && r < 4 && c >= 0 && c < 6)
				{
					bricks[r][c] = 0;
					bricksLeft--;
				}

				/* 从侧面撞反 xSpeed，从上下撞反 ySpeed */
				if (canvas[yRecord][xRecord + xSpeed] == '*')
				{
					xSpeed = -xSpeed;
				}
				else
				{
					ySpeed = -ySpeed;
				}

				score += 10;
			}

			//=======================正常飞=======================
			//canvas[yRecord][xRecord] = ' ';
			canvas[yRecord + ySpeed][xRecord + xSpeed] = 'O';
			yRecord = yRecord + ySpeed;
			xRecord = xRecord + xSpeed;

			//=======================通关=======================
			if (bricksLeft == 0)
			{
				lives = 0;          /* 直接进结算框 */
				win = 1;            /* 让框里显示 YOU WIN */
			}

			//=======================漏球=======================
			if (yRecord >= 22)
			{
				lives--;
			}
			if(lives <= 0 || yRecord >= 22)
			{

				if (lives > 0)
				{
					//还有命：重新发球
					xRecord = (rand() % 58 + 1);
					if (xRecord < 3)
					{
						xRecord = 3;
					}
					if (xRecord > 56)
					{
						xRecord = 56;
					}

					yRecord = boardY - 1;
					xSpeed = (rand() % 2 == 0) ? -1 : 1;
					ySpeed = -1;
					ballTick = 0;
				}
				else
				{
					//=======================画结算框=======================
					/* 先把这块区域清空，盖住球和挡板 */
					for (int y = 6; y <= 14; y++)
					{
						for (int x = 13; x <= 46; x++)
						{
							canvas[y][x] = ' ';
						}
					}

					/* 上下两条边 */
					for (int x = 13; x <= 46; x++)
					{
						canvas[6][x] = '-';
						canvas[14][x] = '-';
					}
					/* 左右两条边 */
					for (int y = 6; y <= 14; y++)
					{
						canvas[y][13] = '|';
						canvas[y][46] = '|';
					}
					/* 四个角 */
					canvas[6][13] = '+';
					canvas[6][46] = '+';
					canvas[14][13] = '+';
					canvas[14][46] = '+';

					/* 文字 */
					PutText(canvas, 24, 8, win ? "YOU WIN! " : "GAME OVER");

					sprintf_s(hud, sizeof(hud), "SCORE: %d", score);
					PutText(canvas, 23, 10, hud);

					PutText(canvas, 17, 12, "SPACE restart    Q quit");

					/* 输出这一帧 */
					for (int y = 0;y < 23;y++)
					{
						canvas[y][60] = '\0';
						printf("%s\n", canvas[y]);
					}

					/*=======================================================*/
					
					//=======================等待按键=======================
					while (1)
					{
						if (GetAsyncKeyState(VK_SPACE) & 0x8000)
						{
							break;
						}
						if (GetAsyncKeyState('Q') & 0x8000)
						{
							return 0;
						}
						Sleep(10);
					}
					while (GetAsyncKeyState(VK_SPACE) & 0x8000)
					{
						Sleep(10);
					}

					system("cls");

					//=======================整局重置=======================
					score = 0;
					lives = 3;
					level = 1;
					hitTimes = 0;
					win = 0;
					ballRefresh = 6;
					ballTick = 0;
					bricksLeft = 24;

					for (int r = 0;r < 4;r++)
					{
						for (int c = 0;c < 6;c++)
						{
							bricks[r][c] = 1;
						}
					}

					xRecord = (rand() % 58 + 1);
					if (xRecord < 3)
					{
						xRecord = 3;
					}
					if (xRecord > 56)
					{
						xRecord = 56;
					}

					yRecord = boardY - 1;
					xSpeed = (rand() % 2 == 0) ? -1 : 1;
					ySpeed = -1;
				}
			}

			


			ballRefresh = 6 - hitTimes / 2;
			if (ballRefresh < 2)
			{
				ballRefresh = 2;
			}
			level = 7 - ballRefresh;
			ballTick = 0;
		}


		

		
		canvas[yRecord][xRecord] = 'O';


		for (int y = 0;y < 23;y++)
		{
			canvas[y][60] = '\0';
			printf("%s\n", canvas[y]);

		}

		Sleep(16);//在这一帧内：
	}


	return 0;
}

void GotoXY(int x, int y)
{
	COORD pos;

	pos.X = (SHORT)x;      /* 列 */
	pos.Y = (SHORT)y;      /* 行 */
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

int PaddleReadDir()
{
	int left = ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000)) ? 1 : 0;
	int right = ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000)) ? 1 : 0;

	return right - left;
}//-1左+1右

void PutText(char canvas[][61], int x, int y, const char* text)
{
	int i = 0;
	while (text[i] != '\0' && x + i < 59)
	{
		canvas[y][x + i] = text[i];
		i++;
	}
}