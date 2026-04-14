#include<graphics.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 5
int Map[N];
int MapX, MapY, total = 0;

void initblack() {
	for (int i = 0; i < N - 1; i++) {
		Map[i] = rand() % N;
	}
}
void window() {
	setlinecolor(BLACK);
	setfillcolor(WHITE);
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {
			fillrectangle(j * 100, i * 120, j * 100 + 100, i * 120 + 120);
		}
	}
}
void drawblack() {
	BeginBatchDraw();
	setbkcolor(WHITE);
	cleardevice();
	window();
	setfillcolor(BLACK);
	for (int i = 0; i < N - 1; i++) {
		fillrectangle(Map[i] * 100, i * 120, Map[i] * 100 + 100, i * 120 + 120);
	}
	EndBatchDraw();
}
bool mouseclick() {
	if (!MouseHit()) return true;
	MOUSEMSG msg;
	msg = GetMouseMsg();
	switch (msg.uMsg) {
	case WM_LBUTTONDOWN:
		MapY = msg.y / 120;
		MapX = msg.x / 100;
		if (Map[MapY] == MapX) {
			for (int i = 3; i > 0; i--) {
				Map[i] = Map[i - 1];
			}
			Map[0] = rand() % N;
			total += 10;
			printf("点到黑块加10分\n");
			return true;
		}
		else {
			printf("失败,总分为%d\n", total);
			return false;
		}
	}
	return true;
}

int main() {
	srand((unsigned int)time(NULL));
	initgraph(500, 480);
	initblack();
	while (520) {
		drawblack();
		if (mouseclick()) {
		}
		else {
			char str[128];
			sprintf_s(str, "总分:%d", total);
			MessageBox(GetHWnd(), str, "Game Over", MB_OK);
			exit(0);
		}
	}
	getchar();
	return 0;
}