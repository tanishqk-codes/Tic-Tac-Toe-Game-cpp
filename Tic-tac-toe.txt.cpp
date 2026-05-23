#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// =====================================
// GLOBAL BOARD
// =====================================

char board[3][3] =
{
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
    };
  char currentPlayer = 'X';
int scoreX = 0;
int scoreO = 0;
int gameMode;
int difficulty;

// =====================================
// FUNCTIONS
// =====================================

void showBoard();
void playerMove();
bool checkWin();
bool checkDraw();
void resetBoard();
void computerMove();
bool blockPlayerWin();

// =====================================
// MAIN FUNCTION
// =====================================

int main()
{
srand(time(0));

    char playAgain;
    
    cout << "\n====== TIC TAC TOE ======\n";

cout << "1. Player vs Player\n";
cout << "2. Player vs Computer\n";

cout << "Enter Choice: ";
cin >> gameMode;

if (gameMode == 2)
{
    cout << "\nSelect Difficulty\n";

    cout << "1. Easy\n";
    cout << "2. Medium\n";
    cout << "3. Hard\n";

    cout << "Enter Choice: ";
    cin >> difficulty;
}
    do
    {
        resetBoard();

        currentPlayer = 'X';

        while (true)
        {
            showBoard();

            if (gameMode == 1)
{
    playerMove();
}

else
{
    if (currentPlayer == 'X')
    {
        playerMove();
    }

    else
    {
        computerMove();
    }
}

            if (checkWin())
            {
                showBoard();

                cout << "\nPlayer ";

                if (currentPlayer == 'X')
                {
                    cout << "O";
                }

                else
                {
                    cout << "X";
                }

                cout << " Wins!\n";
                
                if (currentPlayer == 'X')
{
    scoreO++;
}

else
{
    scoreX++;
}

                break;
            }

            if (checkDraw())
            {
                showBoard();

                cout << "\nMatch Draw!\n";

                break;
            }
        }

        cout << "\nDo You Want To Play Again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThank You For Playing!\n";

    return 0;
}

// =====================================
// SHOW BOARD FUNCTION
// =====================================

void showBoard()
{
    cout << "\n====================================\n";

    cout << "         TIC TAC TOE GAME\n";

    cout << "====================================\n";

    cout << "Player X Score : "
         << scoreX << endl;

    cout << "Player O Score : "
         << scoreO << endl;

    cout << "====================================\n";

    cout << "\n";

    cout << "     |     |     \n";

    cout << "  " << board[0][0]
         << "  |  " << board[0][1]
         << "  |  " << board[0][2] << endl;

    cout << "_____|_____|_____\n";

    cout << "     |     |     \n";

    cout << "  " << board[1][0]
         << "  |  " << board[1][1]
         << "  |  " << board[1][2] << endl;

    cout << "_____|_____|_____\n";

    cout << "     |     |     \n";

    cout << "  " << board[2][0]
         << "  |  " << board[2][1]
         << "  |  " << board[2][2] << endl;

    cout << "     |     |     \n";
}
// =====================================
// PLAYER MOVE FUNCTION
// =====================================

void playerMove()
{
    int choice;

    cout << "\nPlayer "
         << currentPlayer
         << ", Enter Position (1-9): ";

    cin >> choice;

    int row;
    int column;

    if (choice == 1)
    {
        row = 0;
        column = 0;
    }

    else if (choice == 2)
    {
        row = 0;
        column = 1;
    }

    else if (choice == 3)
    {
        row = 0;
        column = 2;
    }

    else if (choice == 4)
    {
        row = 1;
        column = 0;
    }

    else if (choice == 5)
    {
        row = 1;
        column = 1;
    }

    else if (choice == 6)
    {
        row = 1;
        column = 2;
    }

    else if (choice == 7)
    {
        row = 2;
        column = 0;
    }

    else if (choice == 8)
    {
        row = 2;
        column = 1;
    }

    else if (choice == 9)
    {
        row = 2;
        column = 2;
    }

    else
    {
        cout << "\nInvalid Position!\n";
        return;
    }

    if (board[row][column] == 'X' ||
        board[row][column] == 'O')
    {
        cout << "\nPosition Already Taken!\n";
        return;
    }

    board[row][column] = currentPlayer;

    if (currentPlayer == 'X')
    {
        currentPlayer = 'O';
    }

    else
    {
        currentPlayer = 'X';
    }
}

// =====================================
// COMPUTER MOVE FUNCTION
// =====================================
void computerMove()
{
    int row;
    int column;

    while (true)
    {
        int choice;

        if (difficulty == 1)
        {
            choice = rand() % 9 + 1;
        }

        else
        {
            choice = rand() % 9 + 1;
        }

        row = (choice - 1) / 3;
        column = (choice - 1) % 3;

        if (board[row][column] != 'X' &&
            board[row][column] != 'O')
        {
            board[row][column] = 'O';

            cout << "\nComputer Chose Position "
                 << choice << endl;

            currentPlayer = 'X';

            break;
        }
    }
}

// =====================================
// CHECK WIN FUNCTION
// =====================================
bool checkWin()
{
    // ROW CHECK

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return true;
        }
    }

    // COLUMN CHECK

    for (int i = 0; i < 3; i++)
    {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            return true;
        }
    }

    // DIAGONAL CHECK

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return true;
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return true;
    }

    return false;
}

// =====================================
// CHECK DRAW FUNCTION
// =====================================

bool checkDraw()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
            {
                return false;
            }
        }
    }

    return true;
}

// =====================================
// RESET BOARD FUNCTION
// =====================================
void resetBoard()
{
    char position = '1';

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = position;

            position++;
        }
    }
}