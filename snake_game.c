#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

int width = 20;
int height = 20;

int gameover;
int x, y, fruitX, fruitY, score, highscore;
int tailX[100], tailY[100];
int ntail;

enum edirection {
    STOP = 0, LEFT, RIGHT, UP, DOWN
};
enum edirection dir;

void setup() {
    gameover = 0;
    dir = STOP;

    x = width/2;
    y = height/2;

    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    ntail  = 0;

FILE *fptr = fopen("highscore.txt", "r");
if(fptr != NULL) {
    fscanf(fptr, "%d", &highscore);
    fclose(fptr);
} else {
    highscore = 0;
}
}

void Draw() {
    system("cls");

    for(int i = 0; i < width + 2; i++) {

    printf("#");
    }
    printf("\n");

    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            if(j == 0) {
            printf("#");
            }

            if(i == y && j == x) {
            printf("0");
             } else if (i == fruitY && j == fruitX) {
            printf("F");
             }
             else {
            int print = 0;

            for(int k = 0; k < ntail; k++) {
                if (tailX[k] == j && tailY[k] == i) {
                    printf("o");
                    print = 1;
                }
            }
            if (print == 0) { 
                 printf(" ");
            }
        }
        if(j == width - 1) {
            printf("#");
          }
        }
        printf("\n");
    }
    for(int i = 0; i < width + 2; i++) {
     printf("#");
    }
     printf("\n");

     printf("score: %d  | highscore: %d\n", score, highscore);
     printf("game band karne ke liye'X' dabayein.\n");
}
void Input() {
    if(kbhit()) {
        switch(getch()) {
            case 'a':
            if(dir != RIGHT) dir = LEFT;
            break;
            case 'd':
            if(dir != LEFT) dir = RIGHT;
            break;
            case 'w':
            if(dir != DOWN) dir = UP;
            break;
            case 's':
            if(dir != UP) dir = DOWN;
            break;
            case 'x':
            gameover = 1;
            break;
        }
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for(int i = 1; i < ntail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (dir) {
        case LEFT:
        x--;
        break;
        case RIGHT:
        x++;
        break;
        case UP:
        y--;
        break;
        case DOWN:
        y++;
        break;
        default:
        break;
    }

    if(x >= width || x < 0 || y >= height || y < 0)
    gameover = 1;

    for (int i = 0; i < ntail; i++) {
        if (tailX[i] == x && tailY[i] == y)
        gameover = 1;
    }

    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        ntail++;
        }
    }
    int main() {
        setup();

        while (!gameover) {
            Draw();
            Input();
            Logic();
            Sleep(100);
        }
        
        printf("\n========================\n");
        printf("  GAME OVER ! KOI NAHI  \n");
        printf("\n=========================\n");
        printf(" Your final score: %d\n", score);

        if (score > highscore) {
            printf("well done! this is new high score! \n");
            FILE *fptr = fopen("highscore.txt", "w");
            if (fptr != NULL) {
                fprintf(fptr, "%d", score);
                fclose(fptr);
                printf("New high score saved in hard drive. \n");
            }
        } else {
            printf("last high score: %d. break record next time\n", highscore);
        }
        printf("\n For Exit press any key...\n ");
        getch();
        return 0;
    }
