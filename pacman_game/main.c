#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include <conio.h>
#include <string.h>
#include <stdbool.h>

#define HEIGHT 20
#define WIDTH 40

enum Direction{
    LEFT = 1,
    UP = 2,
    RIGHT = 3,
    DOWN = 4
};
int pacman_direction;
int ghosts_direction[4];

int score, gameover;
char gameover_msg[1024];

char map[HEIGHT][WIDTH];
char screen[HEIGHT][WIDTH];

int pacman_x, pacman_y;

int ghosts_x[4], ghosts_y[4];

char key;

void read_map(const char* filename);
void draw();
void clear_console();
void hide_cursor();
void setup();
void input();
void engine();
bool check_path(int next_x, int next_y);

int main(){
    srand(time(NULL));

    setup();
    while(!gameover){
        draw();
        input();
        engine();

        Sleep(50);
    }
    printf("\n%s\n", gameover_msg);

    return 0;
}

//Sets initial state of the game
void setup(){
    system("cls");
    hide_cursor();
    read_map("level1.txt");

    score = 0;
    gameover = 0;
    gameover_msg[0] = '\0';

    //Initial position of the pacman (middle)
    pacman_x = WIDTH/2;
    pacman_y = HEIGHT/2;

    //Initial positions of the ghosts (corners)
    ghosts_x[0] = 1;
    ghosts_y[0] = 1;
    ghosts_x[1] = 1;
    ghosts_y[1] = 18;
    ghosts_x[2] = 38;
    ghosts_y[2] = 1;
    ghosts_x[3] = 38;
    ghosts_y[3] = 18;
}

//Creates the map, the pacman and the ghosts
void draw(){
    //Clear screen
    clear_console();

    //Copy map buffer into screen buffer
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            screen[i][j] = map[i][j];
        }
    }

    //Insert pacman into the screen buffer
    screen[pacman_y][pacman_x] = 'G';

    //Insert ghosts into the screen buffer
    for(int i = 0; i < sizeof(ghosts_y)/sizeof(ghosts_y[0]); i++){
        screen[ghosts_y[i]][ghosts_x[i]] = 'm';
    }

    //Print out the screen buffer
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            printf("%c", screen[i][j]);
        }
        printf("\n");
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
    if(GetAsyncKeyState('W') & 0x8000){
        pacman_direction = UP;
    }else if(GetAsyncKeyState('A') & 0x8000){
        pacman_direction = LEFT;
    }else if(GetAsyncKeyState('S') & 0x8000){
        pacman_direction = DOWN;
    }else if(GetAsyncKeyState('D') & 0x8000){
        pacman_direction = RIGHT;
    }

    if(GetAsyncKeyState('X') & 0x8000){
        strcat(gameover_msg, "== YOU HAVE LEFT THE GAME ==");
        gameover = 1;
    }
}

//Stores the map in the "screen[][]" buffer from the file
void read_map(const char* filename){
    FILE *fp = fopen(filename, "r");
    if(!fp){
        printf("Error loading map file\n");
        exit(1);
    }

    char line[WIDTH+3];
    for(int i = 0; i < HEIGHT; i++){
        fgets(line, sizeof(line), fp);
        for(int j = 0; j < WIDTH; j++){
            if(line[j] == '#'){
                map[i][j] = '#';
            }else{
                map[i][j] = '\'';
            }
        }
    }
    
    fclose(fp);
}

//Handles pacman's and ghosts' movement, earning scores and finishing the game
void engine(){
    //Exists the game, when pacman hits the ghost
    for(int i = 0; i < sizeof(ghosts_y)/sizeof(ghosts_y[0]); i++){
        if(pacman_x == ghosts_x[i] && pacman_y == ghosts_y[i]){
            strcat(gameover_msg, "== YOU HAVE HIT THE GHOST ==");
            gameover = 1;
        }
    }

    //Changes the movement of the pacman
    switch(pacman_direction){
        case UP:
            if(check_path(pacman_x, pacman_y-1)){
                pacman_y--;
            }
            break;
        case LEFT:
            if(check_path(pacman_x-1, pacman_y)){
                pacman_x--;
            }
            break;
        case DOWN:
            if(check_path(pacman_x, pacman_y+1)){
                pacman_y++;
            }
            break;
        case RIGHT:
            if(check_path(pacman_x+1, pacman_y)){
                pacman_x++;
            }
            break;
    }

    //Changes the movement of the ghosts at random
    for(int i = 0; i < 4; i++){
        int attempts = 0;
        while(attempts < 4){
            int nx = ghosts_x[i];
            int ny = ghosts_y[i];

            switch((rand() % 4) + 1){
                case UP:
                    ny--;
                    break;
                case LEFT:
                    nx--;
                    break;
                case DOWN:
                    ny++;
                    break;
                case RIGHT:
                    nx++;
                    break;
            }

            if(check_path(nx, ny)){
                ghosts_x[i] = nx;
                ghosts_y[i] = ny;
                break;
            }

            attempts++;
        }
    }

    //Adds score
    if(map[pacman_y][pacman_x] == '\''){
        map[pacman_y][pacman_x] = ' ';
        score++;
    }

    //Checks if there are still dots left on the map
    bool scores = false;
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(map[i][j] == '\''){
                scores = true;
            }
        }
    }
    if(!scores){
        strcat(gameover_msg, "== YOU WIN! CONGRATS! ==");
        gameover = 1;
    }
}

//Checks if pacman/ghost can enter the tile
bool check_path(int next_x, int next_y){
    //Out of map bounds
    if(next_x < 0 || next_x >= WIDTH || next_y < 0 || next_y >= HEIGHT){
        return false;
    }
    //Map wall tile
    if(map[next_y][next_x] == '#'){
        return false;
    }
    return true;
}

//Overwrites the previous frame and clears the console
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