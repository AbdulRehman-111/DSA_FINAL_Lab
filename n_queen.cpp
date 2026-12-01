#include <iostream>
#include <string.h>
using namespace std;

bool is_safe(char board[][20], int row, int column, int n, int count)
{
    // vertical
    for (int i = 0; i < row; i++)
    {
        if (board[i][column] == 'Q')
        {
            return false;
        }
    } // horizantal
    for (int j = 0; j < n; j++)
    {
        if (board[row][j] == 'Q')
        {
            return false;
        }
    }
    // left Digonal
    for (int i = row, j = column; i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 'Q')
        {
            return false;
        }
    }
    // right Digoanl
    for (int i = row, j = column; i >= 0 && j < n; i--, j++)
    {
        if (board[i][j] == 'Q')
        {
            return false;
        }
    }

    return true;
}

void nqueen(char board[][20], int row, int n, int &count)
{
    if (row == n)
    {
        count++;
        cout << "Solution: " << count << endl;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                cout << board[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
        return;
    }

    for (int j = 0; j < n; j++)
    {
        if (is_safe(board, row, j, n, count))
        {
            board[row][j] = 'Q';
            nqueen(board, row + 1, n, count);
            board[row][j] = '.';
        }
    }
}
int main()
{

    int n = 4; // Change this for larger boards (max 20 with this static array setup)
    char board[20][20];

    // Initialize the board with '.'
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            board[i][j] = '.';
        }
    }

    int totalSolutions = 0;
    nqueen(board, 0, n, totalSolutions);

    cout << "Total solutions found: " << totalSolutions << endl;

    return 0;
}