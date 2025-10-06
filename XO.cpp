#include <iostream>
using namespace std;


char board[9];
char currentPlayer;


void displayWelcome();
void initializeBoard();
void displayBoard();
void switchPlayer();
bool placeMark(int position);
bool checkWinner();
bool checkDraw();
void playGame();


int main() {
    char playAgain;
    do {
        displayWelcome();
        playGame();
        cout << "Do you want to play again? (Y/N): ";
        cin >> playAgain;
    } while (playAgain == 'Y' || playAgain == 'y');

    cout << "Thanks for playing!\n";
    return 0;
}



void displayWelcome() {
    cout << "=====================\n";
    cout << "   TIC-TAC-TOE GAME   \n";
    cout << "=====================\n";
    cout << "Player 1: X\n";
    cout << "Player 2: O\n";
    cout << "Enter a number between 1-9 to place your mark.\n";
    cout << "Positions are as follows:\n\n";
    cout << " 1 | 2 | 3\n";
    cout << "---|---|---\n";
    cout << " 4 | 5 | 6\n";
    cout << "---|---|---\n";
    cout << " 7 | 8 | 9\n\n";
}

void initializeBoard() {
    for (int i = 0; i < 9; i++) {
        board[i] = '1' + i;
    }
    currentPlayer = 'X';
}

void displayBoard() {
    cout << "\n";
    cout << " " << board[0] << " | " << board[1] << " | " << board[2] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[3] << " | " << board[4] << " | " << board[5] << "\n";
    cout << "---|---|---\n";
    cout << " " << board[6] << " | " << board[7] << " | " << board[8] << "\n";
    cout << "\n";
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

bool placeMark(int position) {
    if (position < 1 || position > 9) {
        cout << "Invalid position. Choose between 1 and 9.\n";
        return false;
    }

    int index = position - 1;
    if (board[index] == 'X' || board[index] == 'O') {
        cout << "Position already taken. Try again.\n";
        return false;
    }

    board[index] = currentPlayer;
    return true;
}

bool checkWinner() {
    int winCombos[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
            {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (auto &combo : winCombos) {
        if (board[combo[0]] == currentPlayer &&
            board[combo[1]] == currentPlayer &&
            board[combo[2]] == currentPlayer) {
            return true;
        }
    }
    return false;
}

bool checkDraw() {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            return false;
        }
    }
    return true;
}

void playGame() {
    initializeBoard();

    while (true) {
        displayBoard();
        int position;

        cout << "Player " << currentPlayer << ", enter your move (1-9): ";
        cin >> position;

        if (!cin) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number between 1 and 9.\n";
            continue;
        }

        if (!placeMark(position)) {
            continue; 
        }

        if (checkWinner()) {
            displayBoard();
            cout << "Player " << currentPlayer << " wins! 🎉\n";
            break;
        }

        if (checkDraw()) {
            displayBoard();
            cout << "It's a draw! 🤝\n";
            break;
        }

        switchPlayer();
    }
}











