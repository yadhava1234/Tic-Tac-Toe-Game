#include <iostream>
#include <limits>

using namespace std;

int main()
{
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}};

    const char playerX = 'X';
    const char playerO = 'O';
    char currentPlayer = playerX;
    char winner = ' ';

    for (int turn = 0; turn < 9; turn++)
    {
        // Display the 3x3 board
        cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " " << endl;
        cout << "_|_|_" << endl;
        cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " " << endl;
        cout << "_|_|_" << endl;
        cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " " << endl;
        cout << "   |   |   " << endl;

        // Check for a winner before prompting the next move
        if (winner != ' ')
        {
            break;
        }

        int r = -1;
        int c = -1;

        while (true)
        {
            cout << "Current player is: " << currentPlayer << endl;
            cout << "Enter r c (from 0 to 2) for row and column: ";
            cin >> r >> c;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Try again." << endl;
                r = -1;
                c = -1;
                continue;
            }

            cin.ignore(10000, '\n');

            if (r < 0 || r > 2 || c < 0 || c > 2)
            {
                cout << "Invalid input. Try again." << endl;
                r = -1;
                c = -1;
            }
            else if (board[r][c] != ' ')
            {
                cout << "Tile is full. Try again." << endl;
                r = -1;
                c = -1;
            }
            else
            {
                break;
            }
        }

        board[r][c] = currentPlayer;
        currentPlayer = (currentPlayer == playerX) ? playerO : playerX;

        // Check rows (horizontal)
        for (int row = 0; row < 3; row++)
        {
            if (board[row][0] != ' ' &&
                board[row][0] == board[row][1] &&
                board[row][1] == board[row][2])
            {
                winner = board[row][0];
                break;
            }
        }

        // Check columns (vertical)
        if (winner == ' ')
        {
            for (int col = 0; col < 3; col++)
            {
                if (board[0][col] != ' ' &&
                    board[0][col] == board[1][col] &&
                    board[1][col] == board[2][col])
                {
                    winner = board[0][col];
                    break;
                }
            }
        }

        // Check diagonals
        if (winner == ' ')
        {
            if (board[0][0] != ' ' &&
                board[0][0] == board[1][1] &&
                board[1][1] == board[2][2])
            {
                winner = board[0][0];
            }
            else if (board[0][2] != ' ' &&
                     board[0][2] == board[1][1] &&
                     board[1][1] == board[2][0])
            {
                winner = board[0][2];
            }
        }
    }

    if (winner != ' ')
    {
        cout << "Player " << winner << " is the winner!" << endl;
    }
    else
    {
        cout << "Tie!" << endl;
    }

    return 0;
}