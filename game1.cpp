#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;
int pacmanX = 4;
int pacmanY = 4;
void hideCursor();
void printMaze();
void gotoxy(short int x, short int y);
void erasePacman();
void printPacman();
char getCharAtxy(short int x, short int y);
int main()
{
    bool gameRunning = true;
    hideCursor();
    system("cls");
    printMaze();
    gotoxy(pacmanX, pacmanY);
    cout << "P";
    while (gameRunning)
    {
        if (GetAsyncKeyState(VK_LEFT)){
            char nextLocation = getCharAtxy(pacmanX - 1, pacmanY);
            if (nextLocation == ' ') {
                erasePacman();
                pacmanX = pacmanX - 1;
                printPacman();
            }
        }
        if (GetAsyncKeyState(VK_RIGHT)){
            char nextLocation = getCharAtxy(pacmanX + 1, pacmanY);
            if (nextLocation == ' ') {
                erasePacman();
                pacmanX = pacmanX + 1;
                printPacman();
            }
        }
        if (GetAsyncKeyState(VK_UP)) {
            char nextLocation = getCharAtxy(pacmanX, pacmanY - 1);
            if (nextLocation == ' ') {
                erasePacman();
                pacmanY = pacmanY - 1;
                printPacman();
            }
        }
        if (GetAsyncKeyState(VK_DOWN)) {
            char nextLocation = getCharAtxy(pacmanX, pacmanY + 1);
            if (nextLocation == ' ') {
                erasePacman();
                pacmanY = pacmanY + 1;
                printPacman();
            }
        }
        if (GetAsyncKeyState(VK_ESCAPE))
        {
            gameRunning = false;
        }
        Sleep(100);
    }
    return 0;
}
void printMaze()
{
    cout << "##########" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "#        #" << endl;
    cout << "##########" << endl;
}
void gotoxy(short int x, short int y)
{
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
void erasePacman()
{
    gotoxy(pacmanX, pacmanY);
    cout << " ";
}
void printPacman()
{
    gotoxy(pacmanX, pacmanY);
    cout << "P";
}
char getCharAtxy(short int x, short int y)
{
    CHAR_INFO ci;
    COORD xy = {0, 0};
    SMALL_RECT rect = {x, y, x, y};
    COORD coordBufSize;
    coordBufSize.X = 1;
    coordBufSize.Y = 1;
    return ReadConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), &ci, coordBufSize, xy, &rect) ? ci.Char.AsciiChar : ' ';
}
void hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}