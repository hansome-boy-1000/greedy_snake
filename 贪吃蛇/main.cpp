#include<stdio.h>
#include<stdlib.h>
#include<easyx.h>
#include<time.h>
#include<stdbool.h>
#include <tchar.h>

//定义宏参数
#define width 600
#define high 600
#define block 20

//关于蛇的结构体
typedef struct a {
	int x;
	int y;
	struct a* next;
}snake;

//关于食物的结构体
struct Food {
	int x;
	int y;
}food;

//初始化数据
snake* head = NULL;
snake* tail=NULL;
int score = 0;

//函数声明
void init_snake(int x, int y, int lenth);//初始化蛇
void add_snake(int x, int y);//添头
void remove_snake();//去尾
snake* get_head();//得头
snake* get_tail();//得尾
void free_space();//空间释放
void greate_food();//生成食物

//主函数
int main() {
	//生成窗口
	initgraph(width, high);
	srand((unsigned)time(NULL));

	//定义蛇得初始坐标
	int x = 40;
	int y = 40;

	//初始化蛇
	init_snake(width / 2, high / 2, 3);

	//生成食物
	greate_food();
	int dx = block;
	int dy = 0;

	while (1) {
		//操作键盘
		if (GetAsyncKeyState(VK_UP) && 0x8000) { dx = 0;dy = -block; }
		if (GetAsyncKeyState(VK_DOWN) && 0x8000) { dx = 0;dy = block; }
		if (GetAsyncKeyState(VK_LEFT) && 0x8000) { dx = -block;dy =0; }
		if (GetAsyncKeyState(VK_RIGHT) && 0x8000) { dx = block;dy = 0; }
		//更新坐标
		snake* oldhead = get_head();
		int nx = oldhead->x + dx;
		int ny = oldhead->y + dy;
		
		if (score==5) {
			settextstyle(50, 0, _T("微软雅黑"));
			settextcolor(RED);
			outtextxy(high / 2 - 80, width / 2 - 25, _T("PASS GAME"));
			FlushBatchDraw();
			Sleep(2000);
			break;
		}

		bool eat = ((food.x==nx)&&(food.y==ny));

		//蛇的移动与增长
		add_snake(nx,ny);
		if (!eat) {
			remove_snake();
		}
		else {
			greate_food();
			score++;
		}

		//边界设置
		if (nx > width-block || ny > high-block || nx < 0 || ny < 0) { 
			settextstyle(50,0,_T("微软雅黑"));
			settextcolor(RED);
			outtextxy(high / 2-80, width / 2-25,_T("GAME OVER"));
			FlushBatchDraw();
			Sleep(2000);
			break;
		}

		//渲染背景
		cleardevice();
		setbkcolor(WHITE);
		
		//生成蛇
		setfillcolor(GREEN);
		snake* cur = get_head();
		while(cur){
			fillrectangle(cur->x, cur->y, cur->x + block, cur->y + block);
			cur = cur->next;
		}

		//生成食物
		setfillcolor(RED);
		fillrectangle(food.x, food.y, food.x + block, food.y + block);

		//记录得分
		settextcolor(BLACK);
		settextstyle(30, 0, _T("微软雅黑"));
		setbkmode(TRANSPARENT);//字幕透明化
		wchar_t scoreText[30];//定义一个数组
		_stprintf_s(scoreText, 30, _T("score:%d"), score);//格式化字符数组
		outtextxy(width-150,10,scoreText);//在指定位置打印

		Sleep(100);
	}
	free_space();
	closegraph();
	return 0;
}

void init_snake(int x, int y, int lenth) {
	free_space();
	int i;
	for (i = 0;i < lenth;i++) {
		snake* p =(snake*) malloc(sizeof(snake));
		p->x = x-block;
		p->y = y;
		p->next = NULL;
		if (head == NULL) head = tail=p;
		else {
			p->next = head;
			head = p;
		}
	}

}

void add_snake(int x,int y) {
	snake* p = (snake*)malloc(sizeof(snake));
	p->x = x ;
	p->y = y;
	p->next = head;
	head = p;
	if (tail == NULL) {
		tail = p;
	}
}

void remove_snake() {
	if ((head ==NULL) || (tail == NULL)) return;
	if (head == tail) {
		free(head);
		head = tail = NULL;
		return;
	}
	snake* cur = head;
	while (cur->next != tail) {
			cur = cur->next;
		}
		free(tail);
		tail = cur;
		tail->next = NULL;
	}

snake* get_head() {
	return head;
}

snake* get_tail() {
	return tail;
}

void free_space() {
	snake* cur = head;
	while (cur) {
		snake* p = cur->next;
		free(cur);
		cur = p;
	}
	head = tail = NULL;
}

void greate_food() {
	int mx = width / block;
	int my = high / block;
		food.x = (rand()% mx)*block;
		food.y = (rand()% my)*block;
	
}
