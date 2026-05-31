#include <graphics.h>
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define WIDTH 640
#define HEIGHT 480

int snakeX[100], snakeY[100];
int length = 5;
int direction = 0; // 0=right,1=left,2=up,3=down
int foodX, foodY;
int score = 0;
int speed = 100;

void drawBox(int x, int y, int color) {
    setfillstyle(SOLID_FILL, color);
    bar(x, y, x + SIZE, y + SIZE);
}

void generateFood() {
    foodX = SIZE + (rand() % ((WIDTH / SIZE) - 2)) * SIZE;
    foodY = SIZE + (rand() % ((HEIGHT / SIZE) - 2)) * SIZE;
    drawBox(foodX, foodY, RED);
}

void drawSnake() {
    int i;
    for (i = 0; i < length; i++) {
        drawBox(snakeX[i], snakeY[i], GREEN);
    }
}

void eraseSnake() {
    int i;
    for (i = 0; i < length; i++) {
        drawBox(snakeX[i], snakeY[i], BLACK);
    }
}

void drawBoundary() {
    setcolor(WHITE);
    rectangle(SIZE - 1, SIZE - 1, WIDTH - SIZE + 1, HEIGHT - SIZE + 1);
}

int checkCollision() {
    int i;
    // Check collision with itself
    for (i = 1; i < length; i++) {
        if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
            return 1;
    }
    // Check collision with boundary (accounting for snake block size)
    if (snakeX[0] < SIZE || snakeX[0] > WIDTH - 2 * SIZE ||
        snakeY[0] < SIZE || snakeY[0] > HEIGHT - 2 * SIZE)
        return 1;

    return 0;
}

void updatePosition() {
    int i;
    for (i = length - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    if (direction == 0) snakeX[0] += SIZE;
    else if (direction == 1) snakeX[0] -= SIZE;
    else if (direction == 2) snakeY[0] -= SIZE;
    else if (direction == 3) snakeY[0] += SIZE;
}

void handleInput() {
    if (kbhit()) {
        char ch = getch();
        if ((ch == 'd' || ch == 'D') && direction != 1) direction = 0;
        else if ((ch == 'a' || ch == 'A') && direction != 0) direction = 1;
        else if ((ch == 'w' || ch == 'W') && direction != 3) direction = 2;
        else if ((ch == 's' || ch == 'S') && direction != 2) direction = 3;
    }
}

int main() {
    int i;
    char str[30];
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "C:\\TURBOC3\\BGI");
    srand(time(NULL));

    for (i = 0; i < length; i++) {
        snakeX[i] = 100 - i * SIZE;
        snakeY[i] = 100;
    }

    generateFood();

    while (1) {
        eraseSnake();
        drawBoundary();
        handleInput();
        updatePosition();

        if (checkCollision()) break;

        if (snakeX[0] == foodX && snakeY[0] == foodY) {
            if (length < 100) length++;
            score++;
            generateFood();
        }

        drawBox(foodX, foodY, RED);
        drawSnake();
        delay(speed);
    }

    cleardevice();
    setcolor(RED);
    settextstyle(3, 0, 2);
    outtextxy(200, 200, "Game Over!");

    sprintf(str, "Score: %d", score);
    outtextxy(200, 240, str);
    getch();
    closegraph();
    return 0;
}
