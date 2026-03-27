#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 3
#define COL 3

//游戏开始菜单
void menu()
{
	printf("\n******************\n");
	printf("****1.进入游戏****\n");
	printf("****2.退出游戏****\n");
	printf("******************\n");
}

//模式选择菜单
void mode()
{
	printf("\n******************************************\n");
	printf("1.要打就来！（PVP）\n");
	printf("2.我要打败杂鱼AI(PVE简单模式)\n");
	printf("3.我要打败三子棋领域高手！（PVE困难模式）\n");
	printf("******************************************\n");
}

//初始化棋盘
void initboard(char board[ROW][COL])
{
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			board[i][j] = ' ';
		}
	}
}

//打印棋盘
void printboard(char board[ROW][COL])
{
	printf("\n");
	printf("    ");//使打印出来的横纵坐标轴上的数对齐
	for (int j = 1; j <= COL; j++)
	{
		printf("%d   ", j);//打印纵坐标轴上的数
	}
	printf("\n");
	for (int i = 0; i < ROW; i++)
	{
		printf("%d  ", i + 1);//打印横坐标轴上的数
		for (int j = 0; j < COL; j++)
		{
			printf(" %c ", board[i][j]);//打印每个棋盘位置上的符号，初始为空格，下棋后为棋子的符号
			if (j < COL - 1)
				printf("|");
		}
		printf("\n");
		if (i < ROW - 1)
		{
			printf("   ");
			for (int j = 0; j < COL; j++)
			{
				printf("---");
				if (j < COL - 1)
					printf("|");
			}
			printf("\n");
		}
	}
	printf("\n");
}

//玩家下棋
void playermove(char board[ROW][COL])
{
	int x = 0;//玩家落子的横坐标
	int y = 0;//玩家落子的纵坐标
	while (1)
	{
		printf("请输入您要落子的行列坐标：");
		scanf("%d%d", &x, &y);
		if (x < 1 || x>3 || y < 1 || y>3)
		{
			printf("您输入的坐标不在棋盘上喵，请重新输入喵！`(*>﹏<*)′\n");
			continue;
		}//若玩家输入的坐标不在棋盘上，则重新输入
		if (board[x - 1][y - 1] != ' ')
		{
			printf("您输入的坐标上已经有棋子了喵，请重新输入喵！`(*>﹏<*)′\n");
			continue;
		}//若玩家输入的坐标上已经有其他棋子，则重新输入
		board[x - 1][y - 1] = '*';//玩家的落子为*
		break;
	}
}

//2号玩家下棋
void playermove_2(char board[ROW][COL])
{
	int x = 0;//玩家落子的横坐标
	int y = 0;//玩家落子的纵坐标
	while (1)
	{
		printf("请输入2号玩家要落子的横纵坐标：");
		scanf("%d%d", &x, &y);
		if (x < 1 || x>3 || y < 1 || y>3)
		{
			printf("您输入的坐标不在棋盘上喵，请重新输入喵！`(*>﹏<*)′\n");
			continue;
		}//若玩家输入的坐标不在棋盘上，则重新输入
		if (board[x - 1][y - 1] != ' ')
		{
			printf("您输入的坐标上已经有棋子了喵，请重新输入喵！`(*>﹏<*)′\n");
			continue;
		}//若玩家输入的坐标上已经有其他棋子，则重新输入
		board[x - 1][y - 1] = '#';//2号玩家的落子为#
		break;
	}
}

//电脑下棋
void computermove(char board[ROW][COL])
{
	int x = -1;
	int y = -1;
	while (1)
	{
		x = rand() % ROW;
		y = rand() % COL;
		if (board[x][y] == ' ')
		{
			board[x][y] = '#';
			printf("电脑下棋:(%d,%d)\n", x + 1, y + 1);
			break;
		}
	}
}

//判断输赢（优化版）
int Checkwin(char board[ROW][COL])
{
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			//判断是否有连续的*
			if (board[i][j] == '*')
			{
				int count = 0;
				for (int n = 0; n < 3; n++)//横向
				{
					if (board[i][j + n] == '*' && (j + n) < COL && (j + n) >= 0)
						count++;
					else
						break;
				}
				if (count == 3)
					return '*';

				count = 0;
				for (int n = 0; n < 3; n++)//纵向
				{
					if (board[i + n][j] == '*' && (i + n) >= 0 && (i + n) < ROW)
						count++;
					else
						break;
				}
				if (count == 3)
					return '*';

				count = 0;
				for (int n = 0; n < 3; n++)//左上到右下
				{
					if (board[i + n][j + n] == '*' && (i + n) >= 0 && (i + n) < ROW && (j + n) >= 0 && (j + n) < COL)
						count++;
					else
						break;
				}
				if (count == 3)
					return '*';

				count = 0;
				for (int n = 0; n < 3; n++)//左下到右上
				{
					if (board[i + n][j - n] == '*' && (i + n) >= 0 && (i + n) < ROW && (j - n) >= 0 && (j - n) < COL)
						count++;
					else
						break;
				}
				if (count == 3)
					return '*';
			}

			//判断是否有连续的#
			if (board[i][j] == '#')
			{
				int count = 0;
				for (int n = 0; n < 3; n++)//横向
				{
					if (board[i][j + n] == '#' && (j + n) < COL && (j + n) >= 0)
						count++;
					else
						break;
				}
				if (count == 3)
					return '#';

				count = 0;
				for (int n = 0; n < 3; n++)//纵向
				{
					if (board[i + n][j] == '#' && (i + n) >= 0 && (i + n) < ROW)
						count++;
					else
						break;
				}
				if (count == 3)
					return '#';

				count = 0;
				for (int n = 0; n < 3; n++)//左上到右下
				{
					if (board[i + n][j + n] == '#' && (i + n) >= 0 && (i + n) < ROW && (j + n) >= 0 && (j + n) < COL)
						count++;
					else
						break;
				}
				if (count == 3)
					return '#';

				count = 0;
				for (int n = 0; n < 3; n++)//左下到右上
				{
					if (board[i + n][j - n] == '#' && (i + n) >= 0 && (i + n) < ROW && (j - n) >= 0 && (j - n) < COL)
						count++;
					else
						break;
				}
				if (count == 3)
					return '#';
			}
		}
	}

	//是否下满棋盘，满了则平局
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			if (board[i][j] == ' ')
				return 0;
		}
	}
	return 1;//平局返回1
}

//minimax算法
int minimax(char board[ROW][COL], int isMax, int alpha, int beta)
{
	if (Checkwin(board) == '#')
		return 10;
	if (Checkwin(board) == '*')
		return -10;
	if (Checkwin(board) == 1)
		return 0;

	if (isMax)
	{
		int score = INT_MIN;
		for (int i = 0; i < ROW; i++)
		{
			for (int j = 0; j < COL; j++)
			{
				if (board[i][j] == ' ')
				{
					board[i][j] = '#';
					score = (score > minimax(board, 0, alpha, beta) ? score : minimax(board, 0, alpha, beta));
					board[i][j] = ' ';
					alpha = (alpha > score) ? alpha : score;
					if (alpha >= beta)
						break;
				}
			}
		}
		return score;
	}

	else
	{
		int score = INT_MAX;
		for (int i = 0; i < ROW; i++)
		{
			for (int j = 0; j < COL; j++)
			{
				if (board[i][j] == ' ')
				{
					board[i][j] = '*';
					score = (score < minimax(board, 1, alpha, beta) ? score : minimax(board, 1, alpha, beta));
					board[i][j] = ' ';
					beta = (beta < score) ? beta : score;
					if (beta <= alpha)
						break;
				}
			}
		}
		return score;
	}
}

void AImove(char board[ROW][COL])
{
	int score = INT_MIN;
	int maxscore = INT_MIN;
	int row = -1;
	int col = -1;
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			if (board[i][j] == ' ')
			{
				board[i][j] = '#';
				score = minimax(board, 0, INT_MIN, INT_MAX);
				board[i][j] = ' ';
				if (maxscore < score)
				{
					maxscore = score;
					row = i;
					col = j;
				}
			}
		}
	}
	board[row][col] = '#';
}

//判断输赢
int Iswin(char board[ROW][COL])
{
	//横向3连
	for (int i = 0; i < ROW; i++)
	{
		if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][1] != ' ')
		{
			return board[i][1];
		}
	}

	//纵向3连
	for (int j = 0; j < COL; j++)
	{
		if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[1][j] != ' ')
		{
			return board[1][j];
		}
	}

	//斜向3连
	if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[1][1] != ' ')
		return board[1][1];
	if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[1][1] != ' ')
		return board[1][1];

	//是否下满棋盘，满了则平局
	for (int i = 0; i < ROW; i++)
	{
		for (int j = 0; j < COL; j++)
		{
			if (board[i][j] == ' ')
				return 0;
		}
	}
	return 1;//平局返回1
}



//PVP模式
void PVP()
{
	char board[ROW][COL];
	initboard(board);
	int ret = -1;
	while (1)
	{
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		playermove(board);
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		playermove_2(board);
	}
	switch (ret)
	{
	case 1:
		printf("噔噔！平局啦！\n");
		break;
	case '*':
		printf("哇哇！玩家1赢了！\n");
		break;
	case '#':
		printf("哎呀！玩家2赢了！\n");
		break;
	}
}

//PVE简单模式
void PVE_easy()
{
	char board[ROW][COL];

	int ret = -1;
	initboard(board);
	while (1)
	{
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		playermove(board);
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		computermove(board);
	}
	switch (ret)
	{
	case 1:
		printf("噔噔！平局啦！\n");
		break;
	case '*':
		printf("哇哇！你赢了！\n");
		break;
	case '#':
		printf("哎呀！电脑赢了！\n");
		break;
	}
}

//PVE困难模式
void PVE_hard()
{
	char board[ROW][COL];
	int ret = -1;
	initboard(board);
	while (1)
	{
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		playermove(board);
		printboard(board);
		ret = Checkwin(board);
		if (ret != 0)
			break;
		AImove(board);
	}
	switch (ret)
	{
	case 1:
		printf("噔噔！平局啦！\n");
		break;
	case '*':
		printf("哇哇！你赢了！\n");
		break;
	case '#':
		printf("哎呀！电脑赢了！\n");
		break;
	}
}

//主函数
int main()
{
	int input = 0;//玩家输入数字来选择开始或退出
	int input_1 = 0;//玩家输入数字来选择游戏模式
	srand(time(NULL));
	do
	{
		menu();
		printf("请输入1或2进行选择：");
		scanf("%d", &input);
		switch (input)
		{
		case 1://选择游戏模式
			mode();
			printf("请输入1、2或3选择游戏模式：");
			scanf("%d", &input_1);
			switch (input_1)
			{
			case 1://选1则进入PVP模式
				PVP();
				break;
			case 2://选2则进入PVP简单模式
				PVE_easy();
				break;
			case 3://选3则进入PVP困难模式
				PVE_hard();
				break;
			default:
				printf("输入错误喵，请重新输入喵！`(* > ﹏ < *)′\n");
				break;
			}
			break;
		case 2://输入2则直接退出游戏
			break;
		default://输入其他数字则报错
			printf("输入错误喵，请重新输入喵！`(*>﹏<*)′\n");
			break;
		}
	} while (input != 2);

	return 0;
}