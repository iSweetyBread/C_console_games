#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <conio.h>
#include <ctype.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50

enum Direction{
    LEFT = 1,
    UP = 2,
    RIGHT = 3,
    DOWN = 4
};
int direction;

int score;
int gameover;

int snakeHead_x;
int snakeHead_y;

int snakeTail_len;
int snakeTail_x[100];
int snakeTail_y[100];

int apple_x;
int apple_y;

char key;

void draw();
void setup();
void input();
void engine();
void apple();
void clear_console();
void hide_cursor();

int main(){
    srand(time(NULL));

    setup();
    while(!gameover){
        draw();
        input();
        engine();

        Sleep(50);
    }

    return 0;
}

void setup(){
    hide_cursor();

    score = 0;
    gameover = 0;

    //Initial position of the snake (middle of the field)
    snakeHead_x = WIDTH/2;
    snakeHead_y = HEIGHT/2;

    //Initial position of the apple (random) 
    apple();
}

//Creates map, snake and apples
void draw(){
    //clear screen
    clear_console();

    //Top border
    for(int i = 0; i < WIDTH+2; i++){
        printf("-");
    }
    printf("\n");

    //Drawing the game from top to down, line by line
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j <= WIDTH; j++){

            //Side borders
            if(j == 0 || j == WIDTH){
                printf("#");
            }

            //Snake's head
            else if(i == snakeHead_y && j == snakeHead_x){
                printf("G");
            }

            //Apples
            else if(i == apple_y && j == apple_x){
                printf("a");
            }

            //Snake's tail
            else{
                int tail = 0;
                for(int k = 0; k < snakeTail_len; k++){
                    if(snakeTail_y[k] == i && snakeTail_x[k] == j){
                        printf("o");
                        tail = 1;
                    }
                }

                //Empty space for the field
                if(!tail){
                    printf(" ");
                }
            }
        }
        printf("\n");
    }

    //Bottom border
    for(int i = 0; i < WIDTH+2; i++){
        printf("-");
    }
    printf("\n");

    //Instructions
    printf("score = %d", score);
    printf("\n");
    printf("Press W, A, S, D for movement.\n");
    printf("Press X to quit the game.");
}

//Registers player input (wasd, x)
void input(){
    if(kbhit()){
        key = tolower(getch());
        switch(key){
            //Up
            case 'w':
                if(direction != DOWN){
                    direction = UP;
                }
                break;
            //Left
            case 'a':
                if(direction != RIGHT){
                    direction = LEFT;
                }
                break;
            //Down
            case 's':
                if(direction != UP){
                    direction = DOWN;
                }
                break;
            //Right
            case 'd':
                if(direction != LEFT){
                    direction = RIGHT;
                }
                break;
            //Exit game
            case 'x':
                gameover = 1;
                break;
        }
    }
}

//Handles Snake's movement, snake hitting walls or tail, snake eating
void engine(){
    
    //Exits the game, when snake hits the wall
    if(snakeHead_x < 0 || snakeHead_x >= WIDTH || snakeHead_y < 0 || snakeHead_y >= HEIGHT){
        gameover = 1;
    }

    //Exits the game, when snake hits its tail
    for(int i = 0; i < snakeTail_len; i++){
        if(snakeTail_x[i] == snakeHead_x && snakeTail_y[i] == snakeHead_y){
            gameover = 1;
        }
    }

    //Updates the coordinates for snake's head and tail
    int prev_x = snakeTail_x[0];
    int prev_y = snakeTail_y[0];
    snakeTail_x[0] = snakeHead_x;
    snakeTail_y[0] = snakeHead_y;
    int prev_x2;
    int prev_y2;
    for(int i = 1; i < snakeTail_len; i++){
        prev_x2 = snakeTail_x[i];
        prev_y2 = snakeTail_y[i];
        snakeTail_x[i] = prev_x;
        snakeTail_y[i] = prev_y;
        prev_x = prev_x2;
        prev_y = prev_y2;
    }

    //Changes the direction for snake's head
    //NOTE: y coordinates are reversed, because the field is drawn top to bottom
    switch(direction){
        case UP:
            snakeHead_y--;
            break;
        case LEFT:
            snakeHead_x--;
            break;
        case DOWN:
            snakeHead_y++;
            break;
        case RIGHT:
            snakeHead_x++;
            break;
    }

    //Snake eats the apple => score update and longer tail
    if(snakeHead_x == apple_x && snakeHead_y == apple_y){
        apple();
        score++;
        snakeTail_len++;
    }
}

//Generates apple on the map
void apple(){
    apple_x = rand() % WIDTH;
    apple_y = rand() % HEIGHT;
    while(apple_x == 0){
        apple_x = rand() % WIDTH;
    }
    while(apple_y == 0){
        apple_y = rand() % HEIGHT;
    }
}

//Overwrites the previous frame
void clear_console(){
    COORD coord;
    coord.X = 0;
    coord.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

//Moves flickering console cursor to the right
void hide_cursor(){
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}
