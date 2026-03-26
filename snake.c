#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<termios.h>
#include<fcntl.h>

//GAME VARIABLES
int width = 20,height = 20;
int x,y,foodX,foodY,score;
int tailX[100],tailY[100];
int nTail;
int gameOver;

enum eDirection { STOP = 0,LEFT,RIGHT,UP,DOWN } ;
enum eDirection dir;

// DETECT KEY PRESS
int kbhit(){
    struct termios oldt,newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO,&oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO,TCSANOW,&newt);
    oldf = fcntl(STDERR_FILENO,F_GETFL,0);
    fcntl(STDIN_FILENO,F_SETFL,oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO,TCSANOW, &oldt);
    fcntl(STDIN_FILENO,F_SETFL,oldf);

    if (ch != EOF) {
        ungetc(ch,stdin);
        return 1;

    }
    return 0;

}

// SETUP

void setup(){
    gameOver = 0;
    dir = STOP;
    x = width/2;
    y = height/2;
    foodX = rand() % width;
    foodY = rand() % height;
    score = 0;
    
}

// DRAW
void draw() {
    system("clear");

    for (int i = 0; i < width + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) printf("#");

            if (i == y && j == x) printf("O");
            else if (i == foodY && j == foodX) printf("F");
            else {
                int print = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o");
                        print = 1;
                    }
                }
                if (!print) printf(" ");
            }

            if (j == width - 1) printf("#");
        }
        printf("\n");
    }

    for (int i = 0; i < width + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
}

// INPUT
void input() {
    if (kbhit()) {
        char ch = getchar();
        switch (ch) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': gameOver = 1; break;
        }
    }
}

// LOGIC
void logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
    }

    // WALL COLLISION
    if (x >= width || x < 0 || y >= height || y < 0)
        gameOver = 1;

    // SELF COLLISION
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = 1;

    // FOOD
    if (x == foodX && y == foodY) {
        score += 10;
        foodX = rand() % width;
        foodY = rand() % height;
        nTail++;
    }
}

// MAIN
int main() {
    setup();

    while (!gameOver) {
        draw();
        input();
        logic();
        usleep(100000);
    }

    printf("Game Over! Score: %d\n", score);
    return 0;
}