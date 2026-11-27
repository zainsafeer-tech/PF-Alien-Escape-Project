#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>

using namespace std;

// Constants
const int ROWS = 15;
const int COLS = 35;
const int ALIENS = 3;

// Colors
const int C_PLAYER = 11;
const int C_ALIEN  = 12;
const int C_COIN   = 14;
const int C_EXIT   = 10;
const int C_WALL   = 9;
const int C_NORM   = 15;


// FUNCTION PROTOTYPES

void setCursor(int x, int y);
void setColor(int color);
void flashDamage();
void drawMap(char m[ROWS][COLS], int px, int py, int ax[], int ay[], int h, int s);
void movePlayer(int &px, int &py, char m[ROWS][COLS], int &s, bool &quit);
void moveAliens(int ax[], int ay[], int &px, int &py, int &h, char m[ROWS][COLS]);
bool canMove(int x, int y, char m[ROWS][COLS]);


// MAIN FUNCTION

int main() {
    srand((unsigned int)time(0));
    char menuChoice;

    while (true) {
        system("cls");
        setColor(C_PLAYER);
        cout << "====================================\n";
        cout << "        ALIEN ESCAPE MISSION        \n";
        cout << "====================================\n";
        setColor(C_NORM);
        cout << "  1. Start New Game\n";
        cout << "  2. How to Play\n";
        cout << "  3. Exit\n\n";
        cout << "  Select Choice (1-3): ";
        
        menuChoice = _getch();

        if (menuChoice == '1') {
           // local variable, like health and scor:
            int pX = 1, pY = 1, health = 3, score = 0;
            bool quit = false;
            int aX[ALIENS] = {10, 25, 15}, aY[ALIENS] = {5, 8, 12};

            char gameMap[ROWS][COLS] = {
                "##################################",
                "#S.......#..........$............#",
                "#.####..#..###############..####.#",
                "#.....#..#.........#.........#...#",
                "####..#..#########.#..########...#",
                "#$....#............#.........$...#",
                "#.##########..############..######",
                "#..........#..$..........#.......#",
                "#######..############..#######...#",
                "#........#........$..........#...#",
                "#.########..################.#...#",
                "#.#........$.................#...#",
                "#.#..#########################...#",
                "#.$............................E.#",
                "##################################"
            };

            system("cls");
            HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
            CONSOLE_CURSOR_INFO cursorInfo;
            GetConsoleCursorInfo(out, &cursorInfo);
            cursorInfo.bVisible = false;
            SetConsoleCursorInfo(out, &cursorInfo);

            while (health > 0 && !quit) {
                drawMap(gameMap, pX, pY, aX, aY, health, score);
                movePlayer(pX, pY, gameMap, score, quit);
                moveAliens(aX, aY, pX, pY, health, gameMap);

              
                if (gameMap[pY][pX] == 'E' && score >= 50) {
                    system("cls");
                    setColor(C_EXIT);         //when we win
                    cout << "\n\n   MISSION PASSED! YOU ESCAPED!\n";
                    cout << "   Returning to Menu...";
                    Sleep(2000);
                    break; 
                }
                Sleep(30);
            }

        
            if (health <= 0) {  // when we have zero lives
                system("cls");
                setColor(C_ALIEN);
                cout << "\n\n   GAME OVER! ALIENS CAUGHT YOU.\n";
                cout << "   Returning to Menu...";
                Sleep(2000);
            }
        } 
        else if (menuChoice == '2') {
            system("cls");
            setColor(C_COIN);
            cout << "--- INSTRUCTIONS ---\n\n";
            setColor(C_NORM);
            cout << " * Use W, A, S, D keys to move.\n";
            cout << " * Collect $ signs to increase score.\n";
            cout << " * Reach 50 score to unlock the Exit (E).\n";  // instructions
            cout << " * Avoid the Aliens (A).\n";
            cout << " * Press 'Q' to quit to menu.\n\n";
            cout << " Press any key to go back...";
            _getch();
        }
        else if (menuChoice == '3') {
            system("cls");
            setColor(C_EXIT);
            cout << "\n\n   THANKS FOR PLAYING! ALLAH HAFIZ :)\n\n";
            Sleep(1500);
            break;  // programe finish
        }
    }
    return 0;
}


// FUNCTION DEFINITIONS


void setCursor(int x, int y) {
    COORD c = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void flashDamage() {
    Beep(500, 100);
    system("color 4F"); 
    Sleep(50);
    system("color 0F");
}

void drawMap(char m[ROWS][COLS], int px, int py, int ax[], int ay[], int h, int s) {
    setCursor(0, 0);
    setColor(13);
    cout << "------------------------------------\n";
    setColor(C_NORM);
    cout << " HP: "; setColor(C_ALIEN); cout << h;
    setColor(C_NORM); cout << " | Score: "; setColor(C_COIN); cout << s << "/50\n";
    setColor(13);
    cout << "------------------------------------\n";

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 1; j++) {
            bool alienHere = false;
            for (int k = 0; k < ALIENS; k++) {
                if (ay[k] == i && ax[k] == j) { alienHere = true; break; }
            }

            if (i == py && j == px) { setColor(C_PLAYER); cout << "P"; }
            else if (alienHere) { setColor(C_ALIEN); cout << "A"; }
            else {
                char tile = m[i][j];
                if (tile == '#') { setColor(C_WALL); cout << (char)178; }
                else if (tile == '$') { setColor(C_COIN); cout << "$"; }
                else if (tile == 'E') { 
                    if (s >= 50) setColor(C_EXIT); else setColor(8);
                    cout << "E"; 
                }
                else { setColor(8); cout << "."; }
            }
        }
        cout << endl;
    }
}

void movePlayer(int &px, int &py, char m[ROWS][COLS], int &s, bool &quit) {
    if (_kbhit()) {
        char key = _getch();
        int nx = px, ny = py;
        if (key == 'w' || key == 'W') ny--;
        else if (key == 's' || key == 'S') ny++;
        else if (key == 'a' || key == 'A') nx--;
        else if (key == 'd' || key == 'D') nx++;
        else if (key == 'q' || key == 'Q') quit = true;

        if (canMove(nx, ny, m)) {
            px = nx; py = ny;
            if (m[py][px] == '$') {
                s += 10; m[py][px] = '.';
                Beep(1500, 30);
            }
        }
    }
}

void moveAliens(int ax[], int ay[], int &px, int &py, int &h, char m[ROWS][COLS]) {
    for (int i = 0; i < ALIENS; i++) {
        if (rand() % 6 == 0) {
            int nx = ax[i], ny = ay[i];
            if (px > ax[i]) nx++; else if (px < ax[i]) nx--;
            if (py > ay[i]) ny++; else if (py < ay[i]) ny--;
            
            if (canMove(nx, ny, m) && m[ny][nx] != 'E') {
                ax[i] = nx; ay[i] = ny;
            }
        }
        if (ax[i] == px && ay[i] == py) {
            h--; flashDamage(); px = 1; py = 1;
        }
    }
}

bool canMove(int x, int y, char m[ROWS][COLS]) {
    return (x >= 0 && x < COLS - 1 && y >= 0 && y < ROWS && m[y][x] != '#');
}