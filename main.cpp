#include <iostream>
using namespace std;

char board[9] = {'1','2','3','4','5','6','7','8','9'};

// ANSI color codes for a nicer terminal UI
const string RED = "\033[1;31m", BLUE = "\033[1;36m", GREY = "\033[2;37m", YELLOW = "\033[1;33m", GREEN = "\033[1;32m", RESET = "\033[0m", BOLD = "\033[1m";

void clearScreen() { cout << "\033[2J\033[1;1H"; }

void drawBoard() {
    clearScreen();
    cout << GREEN << BOLD << "\n     T I C - T A C - T O E\n\n" << RESET;
    for (int i = 0; i < 9; i += 3) {
        cout << "   ";
        for (int j = 0; j < 3; j++) {
            char c = board[i + j];
            if (c == 'X') cout << " " << RED << c << RESET << " ";
            else if (c == 'O') cout << " " << BLUE << c << RESET << " ";
            else cout << " " << GREY << c << RESET << " ";
            if (j < 2) cout << YELLOW << "|" << RESET;
        }
        cout << "\n";
        if (i < 6) cout << "   " << YELLOW << "---+---+---\n" << RESET;
    }
    cout << "\n";
}

bool placeMarker(int slot, char marker) {
    if (slot < 1 || slot > 9 || board[slot - 1] == 'X' || board[slot - 1] == 'O') return false;
    board[slot - 1] = marker;
    return true;
}

bool checkWin(char marker) {
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},   // rows
        {0,3,6},{1,4,7},{2,5,8},   // cols
        {0,4,8},{2,4,6}            // diagonals
    };
    for (auto& l : lines)
        if (board[l[0]] == marker && board[l[1]] == marker && board[l[2]] == marker)
            return true;
    return false;
}

bool boardFull() {
    for (char c : board) if (c != 'X' && c != 'O') return false;
    return true;
}

int main() {
    char marker = 'X';
    cout << "Welcome to Tic-Tac-Toe!\n";

    for (int turn = 0, player = 1; turn < 9; turn++, player = 3 - player) {
        drawBoard();
        int slot;
        string pc = (marker == 'X') ? RED : BLUE;
        cout << pc << "Player " << player << " (" << marker << ")" << RESET << ", enter slot (1-9): ";
        cin >> slot;

        if (!placeMarker(slot, marker)) {
            cout << YELLOW << "Invalid move! Try again.\n" << RESET;
            turn--; player = 3 - player; // undo turn/player advance
            cin.clear(); cin.ignore(10000, '\n');
            continue;
        }

        if (checkWin(marker)) {
            drawBoard();
            cout << pc << BOLD << "\n  ** Player " << player << " (" << marker << ") wins! **\n" << RESET;
            return 0;
        }
        if (boardFull()) {
            drawBoard();
            cout << YELLOW << BOLD << " It's a tie game!\n" << RESET;
            return 0;
        }
        marker = (marker == 'X') ? 'O' : 'X';
    }
    return 0;
}
