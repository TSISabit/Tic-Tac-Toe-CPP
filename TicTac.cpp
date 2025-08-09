#include <bits/stdc++.h>
#include <windows.h>
#include <conio.h>
using namespace std;

char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

int cursorX = 0, cursorY = 0;
int currentPlayer = 1;
char currentMarker = 'X';

const int PAD_X = 30; 
const int PAD_Y = 5; 

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x; coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void draw_board() {
    system("cls");
    gotoxy(PAD_X, PAD_Y);
    cout << "Tic Tac Toe - Use Arrow Keys + ENTER | Q to quit\n\n";

    for (int i = 0; i < 3; i++) {
        gotoxy(PAD_X, PAD_Y + 1 + i * 4);
        for (int j = 0; j < 3; j++) {
            cout << "  +-----";
        }
        cout << "+\n";

        for (int line = 0; line < 3; line++) {
            gotoxy(PAD_X, PAD_Y + 2 + i * 4 + line);
            for (int j = 0; j < 3; j++) {
                cout << "  |";
                if (line == 1) {
                    if (i == cursorY && j == cursorX)
                        cout << " >" << board[i][j] << "< ";
                    else
                        cout << "  " << board[i][j] << "  ";
                } else {
                    cout << "     ";
                }
            }
            cout << "|\n";
        }
    }

    gotoxy(PAD_X, PAD_Y + 14);
    for (int j = 0; j < 3; j++) cout << "  +-----";
    cout << "+\n";

    gotoxy(PAD_X, PAD_Y + 16);
    cout << "Current Player: " << currentMarker << "\n";
}

bool is_winner() {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == currentMarker && board[i][1] == currentMarker && board[i][2] == currentMarker) ||
            (board[0][i] == currentMarker && board[1][i] == currentMarker && board[2][i] == currentMarker))
            return true;
    }
    if ((board[0][0] == currentMarker && board[1][1] == currentMarker && board[2][2] == currentMarker) ||
        (board[0][2] == currentMarker && board[1][1] == currentMarker && board[2][0] == currentMarker))
        return true;
    return false;
}

bool is_draw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ') return false;
    return true;
}

void switch_player() {
    if (currentMarker == 'X') {
        currentMarker = 'O';
        currentPlayer = 2;
    } else {
        currentMarker = 'X';
        currentPlayer = 1;
    }
}

int main() {
    system("color 0B"); 

    while (true) {
        draw_board();
        int ch = _getch();

        if (ch == 224) {
            ch = _getch(); // Get arrow key code
            if (ch == 72) cursorY = (cursorY + 2) % 3;      // ↑
            else if (ch == 80) cursorY = (cursorY + 1) % 3; // ↓
            else if (ch == 75) cursorX = (cursorX + 2) % 3; // ←
            else if (ch == 77) cursorX = (cursorX + 1) % 3; // →
        }
        else if (ch == 13) { // ENTER key
            if (board[cursorY][cursorX] == ' ') {
                board[cursorY][cursorX] = currentMarker;
                if (is_winner()) {
                    draw_board();
                    gotoxy(PAD_X, PAD_Y + 18);
                    cout << " Player " << currentPlayer << " (" << currentMarker << ") wins!\n";
                    break;
                } else if (is_draw()) {
                    draw_board();
                    gotoxy(PAD_X, PAD_Y + 18);
                    cout << " It's a draw!\n";
                    break;
                }
                switch_player();
            }
        }
        else if (ch == 'q' || ch == 'Q') {
            gotoxy(PAD_X, PAD_Y + 18);
            cout << "Game exited.\n";
            break;
        }
    }

    gotoxy(PAD_X, PAD_Y + 20);
    cout << "Press any key to exit...\n";
    _getch();
    return 0;
}
