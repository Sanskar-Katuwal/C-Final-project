#include <iostream>
#include <cstdlib> // needed for rand() -- lets the computer pick "random" numbers
#include <ctime>   // needed for time() -- used to make rand() give different results each run
using namespace std;

char board[9] = {'1','2','3','4','5','6','7','8','9'};

char humanMarker = 'X';
char botMarker = 'O';
int difficulty = 0; // 1 = Easy, 2 = Medium, 3 = Hard

void drawBoard() {
    cout << "\n     T I C - T A C - T O E\n\n";
    for (int i = 0; i < 9; i += 3) { // i jumps 0,3,6 to move row by row (3 cells per row)
        cout << "   ";
        for (int j = 0; j < 3; j++) {
            char c = board[i + j];
            cout << " " << c << " ";
            if (j < 2) cout << "|";
        }
        cout << "\n";
        if (i < 6) cout << "   ---+---+---\n";
    }
    cout << "\n";
}

bool placeMarker(int slot, char marker) {
    if (slot < 1 || slot > 9 || board[slot - 1] == 'X' || board[slot - 1] == 'O') return false; // slot-1 because arrays start counting at 0, not 1
    board[slot - 1] = marker;
    return true;
}

bool checkWin(char marker) {
    static const int lines[8][3] = { // a "list of lists": each row here is one winning combo of board positions
        {0,1,2},{3,4,5},{6,7,8},   // rows
        {0,3,6},{1,4,7},{2,5,8},   // cols
        {0,4,8},{2,4,6}            // diagonals
    };
    for (auto& l : lines) // shortcut loop that goes through each winning combo automatically
        if (board[l[0]] == marker && board[l[1]] == marker && board[l[2]] == marker)
            return true;
    return false;
}

bool boardFull() {
    for (char c : board) if (c != 'X' && c != 'O') return false; // shortcut loop that checks every cell one by one
    return true;
}

// ---------- BOT LOGIC STARTS HERE ----------

// EASY: bot just picks any empty slot at random, no strategy at all
int botEasyMove() {
    int empties[9], count = 0;
    for (int i = 0; i < 9; i++)
        if (board[i] != 'X' && board[i] != 'O') empties[count++] = i + 1; // collect all open slot numbers
    return empties[rand() % count]; // rand() % count picks a random index from the empty slots we found
}

// MEDIUM: bot checks "can I win right now?", then "must I block the human?", otherwise plays random
int botMediumMove() {
    // 1) check every empty slot: would placing my marker there win the game?
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char saved = board[i];
            board[i] = botMarker;          // temporarily try the move
            bool win = checkWin(botMarker);
            board[i] = saved;              // undo the trial move
            if (win) return i + 1;
        }
    }
    // 2) check every empty slot: would the HUMAN win if they played there next? if so, block it
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char saved = board[i];
            board[i] = humanMarker;        // pretend the human played here
            bool humanWouldWin = checkWin(humanMarker);
            board[i] = saved;              // undo the trial move
            if (humanWouldWin) return i + 1;
        }
    }
    // 3) nothing urgent, just play randomly
    return botEasyMove();
}

// HARD: uses "minimax" -- the bot imagines every possible future game and picks the move
// that guarantees the best outcome even if the human plays perfectly. This is the trickiest
// part of the whole program, so don't worry if it takes a while to sink in.
int minimax(char turnMarker, int depth) {
    if (checkWin(botMarker))   return 10 - depth; // bot winning sooner (smaller depth) scores higher
    if (checkWin(humanMarker)) return depth - 10; // human winning is bad, and worse the sooner it happens
    if (boardFull())           return 0;          // tie game scores neutral

    if (turnMarker == botMarker) {
        int best = -1000; // start pretending the worst, then look for something better
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char saved = board[i];
                board[i] = botMarker;
                int score = minimax(humanMarker, depth + 1); // imagine the human's best reply next
                board[i] = saved;
                if (score > best) best = score; // bot wants the HIGHEST score
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] != 'X' && board[i] != 'O') {
                char saved = board[i];
                board[i] = humanMarker;
                int score = minimax(botMarker, depth + 1); // imagine the bot's best reply next
                board[i] = saved;
                if (score < best) best = score; // human wants the LOWEST score, so we assume they play their best too
            }
        }
        return best;
    }
}

int botHardMove() {
    int bestScore = -1000, bestMove = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            char saved = board[i];
            board[i] = botMarker;
            int score = minimax(humanMarker, 0); // score this move by simulating the rest of the game
            board[i] = saved;
            if (score > bestScore) { bestScore = score; bestMove = i + 1; }
        }
    }
    return bestMove;
}

// picks which bot function to use based on the difficulty the player chose
int getBotMove() {
    if (difficulty == 1) return botEasyMove();
    if (difficulty == 2) return botMediumMove();
    return botHardMove();
}

// ---------- BOT LOGIC ENDS HERE ----------

int main() {
    srand(time(0)); // "seeds" the random number generator so games aren't identical every run
    cout << "Welcome to Tic-Tac-Toe!\n";

    bool vsBot = false;
    cout << "Play against the Bot? (y/n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        vsBot = true;
        cout << "Choose difficulty:\n";
        cout << " 1. Easy   (random moves)\n";
        cout << " 2. Medium (wins if it can, blocks you if it must)\n";
        cout << " 3. Hard   (unbeatable)\n";
        cout << "Enter 1, 2 or 3: ";
        cin >> difficulty;
        if (difficulty < 1 || difficulty > 3) difficulty = 2; // fallback if they type something odd
    }

    char marker = 'X';

    for (int turn = 0, player = 1; turn < 9; turn++, player = 3 - player) { // player flips 1->2->1->2 because 3-1=2 and 3-2=1
        drawBoard();
        int slot;

        bool isBotTurn = (vsBot && marker == botMarker);

        if (isBotTurn) {
            slot = getBotMove();
            cout << "Bot (" << marker << ") chooses slot " << slot << "\n";
        } else {
            cout << "Player " << player << " (" << marker << "), enter slot (1-9): ";
            cin >> slot;
        }

        if (!placeMarker(slot, marker)) {
            cout << "Invalid move! Try again.\n";
            turn--; player = 3 - player; // cancels the loop's automatic turn/player change since this move didn't count
            cin.clear(); cin.ignore(10000, '\n'); // resets input in case the player typed letters instead of a number
            continue;
        }

        if (checkWin(marker)) {
            drawBoard();
            if (isBotTurn) cout << "\n  ** Bot (" << marker << ") wins! **\n";
            else cout << "\n  ** Player " << player << " (" << marker << ") wins! **\n";
            return 0;
        }
        if (boardFull()) {
            drawBoard();
            cout << " It's a tie game!\n";
            return 0;
        }
        marker = (marker == 'X') ? 'O' : 'X'; // shorthand for: if marker is X, make it O, otherwise make it X
    }
    return 0;
}



