#include <iostream>
#include <ctime>
#include <vector>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <fstream>
using namespace std;

struct location {
	int x, y;
};

class tools {
private:
	location food;
	vector <location> snake;
	bool run;
	char direction;
	const int width = 20;
	const int height = 20;
	HANDLE s = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO ci;

public:
	tools() {
		direction = ' ';
		snake.push_back({ width / 2,height / 2 });
		run = true;
		generate_food();
	}

	void generate_food() {
		location a = food;
		food.x = rand() % width;
		food.y = rand() % height;
		for (int i = 0; i < snake.size(); ++i) {
			if (snake[i].x == food.x && snake[i].y == food.y) {
				food = a;
				generate_food();
			}
		}
	}

	void draw() {
		printf("\x1b[H");
		GetConsoleCursorInfo(s, &ci);
		ci.bVisible = 0;
		SetConsoleCursorInfo(s, &ci);
		for (int i = 0; i < width + 2; ++i) {
			cout << '#';
		}
		cout << endl;

		for (int i = 0; i < height; ++i) {
			for (int j = 0; j < width; ++j) {
				if (j == 0) cout << '#';

				if (j == snake[0].x && i == snake[0].y) {
					SetConsoleTextAttribute(s, 0x0A);
					cout << '@';
					SetConsoleTextAttribute(s, 0x0F);
				}
				else if (j == food.x && i == food.y) {
					SetConsoleTextAttribute(s, 0x0C);
					cout << 'F';
					SetConsoleTextAttribute(s, 0x0F);
				}
				else {
					bool print = false;
					for (int k = 0; k < snake.size(); ++k) {
						if (j == snake[k].x && i == snake[k].y) {
							SetConsoleTextAttribute(s, 0x0A);
							cout << 'o';
							SetConsoleTextAttribute(s, 0x0F);
							print = true;
						}
					}
					if (!print) {
						cout << ' ';
					}
				}

				if (j == width - 1) cout << '#' << endl;
			}
		}

		for (int i = 0; i < width + 2; ++i) {
			cout << '#';
		}
		cout << endl << "Score: " << snake.size() - 1;
	}

	void input() {
		if (_kbhit()) {
			switch (_getch()) {
			case 'w':
				if (direction != 'd') direction = 'u';
				break;
			case 'a':
				if (direction != 'r') direction = 'l';
				break;
			case 's':
				if (direction != 'u') direction = 'd';
				break;
			case 'd':
				if (direction != 'l') direction = 'r';
				break;
			case 'x':
				run = false;
				break;
			default:
				direction = direction;
			}
		}
	}

	void logic() {
		location point1 = snake[0];
		location point2;

		snake[0].x += (direction == 'r') - (direction == 'l');
		snake[0].y += (direction == 'd') - (direction == 'u');

		for (int k = 1; k < snake.size(); ++k) {			 //for moving the snake
			point2 = snake[k];
			snake[k] = point1;
			point1 = point2;
		}

		for (int i = 0; i < snake.size(); ++i) {
			if (snake[i].x < 0) {
				snake[i].x = width - 1;
			}
			if(snake[i].x >= width) {
				snake[i].x = 0;
			}
		}
		
		for (int i = 0; i < snake.size(); ++i) {
			if (snake[i].y < 0) {
				snake[i].y = height - 1;
			}
			if (snake[i].y >= height) {
				snake[i].y = 0;
			}
		}
		

		for (int k = 2; k < snake.size(); ++k) {			 //for collision with itself
			if (snake[0].x == snake[k].x && snake[0].y == snake[k].y) run = false;
		}

		if (snake[0].x == food.x && snake[0].y == food.y) {				//for consuming food
			snake.push_back(point2);
			generate_food();
		}
	}

	void Run() {

		while (run) {
			draw();
			input();
			logic();
			Sleep(100);
		}
		cout << " Game Over!!!" << endl;
		system("pause");
	}
};

int main() {
	srand(static_cast<unsigned int>(time(0)));
	tools t;
	t.Run();
}
