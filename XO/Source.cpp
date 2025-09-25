#include <iostream>
#include <string>
#include <limits>
using namespace std;
//===========================STRUCT===========================
struct player_info {
    string name;
    int point = 0;
};
player_info player1, player2;
//==========================variables==========================
char board[7][7];
int x = 1;
int counter = 0;
//===========================functions===========================
void make_board();// فانكشن عامله بورد فاضيه
void print_board();//فانكشن هتظهر البورد
bool BoardFull();//فانكشن هتتشك لو في مكان فاضي في البورد ولا لا
bool checkWin(char player);// فانكشن تتشك لو حد كسب
void playConnectFour();// فانكشن يلا نلعب
void same_players();
void try_again1();
int main() {
    cout << "Enter name of player 1: \n";
    cin >> player1.name;
    cout << "Enter name of player 2: \n";
    cin >> player2.name;
    while (x) {
        playConnectFour();
    }
    try_again1();
    return 0;
}
void make_board()
{
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 7; ++j)
        {
            board[i][j] = ' ';
        }
    }
}
void print_board() {
    for (int i = 0;i < 7;++i)
    {
        if (i == 0)
            cout << "  1    2    3    4    5    6    7 \n";

        for (int j = 0;j < 7;++j)
        {
            cout << "| " << board[i][j] << "  ";
            if (j == 6)
                cout << " | ";
        }
        cout << "\n";
        cout << "+----+----+----+----+----+----+-----+\n";
    }
}
bool BoardFull()
{
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 7; ++j)
        {
            if (board[i][j] == ' ')
            {
                return false; //في مكان فاضي
            }
        }
    }

    return true; //البورد مليانه
}
bool checkWin(char player)
{
    if (counter <= 6) {
        return false;
    }
    // Check horizontally
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j <= 3; ++j)
        {
            if (board[i][j] == player && board[i][j + 1] == player &&
                board[i][j + 2] == player && board[i][j + 3] == player) {
                return true;
            }
        }
    }
    // Check vertically
    for (int j = 0; j < 7; ++j)
    {
        for (int i = 0; i <= 3; ++i)
        {
            if (board[i][j] == player && board[i + 1][j] == player &&
                board[i + 2][j] == player && board[i + 3][j] == player) {
                return true;
            }
        }
    }
    // Check diagonally  \الاساسي
    for (int i = 0; i <= 3; ++i)
    {
        for (int j = 0; j <= 3; ++j)
        {
            if (board[i][j] == player && board[i + 1][j + 1] == player &&
                board[i + 2][j + 2] == player && board[i + 3][j + 3] == player)
            {
                return true;
            }
        }
    }
    // Check diagonally (التاني)   /
    for (int i = 0; i <= 3; ++i)
    {
        for (int j = 3; j < 7; ++j)
        {
            if (board[i][j] == player && board[i + 1][j - 1] == player &&
                board[i + 2][j - 2] == player && board[i + 3][j - 3] == player)
            {
                return true;
            }
        }
    }
    return false;
}
void playConnectFour() {
    char currentPlayer = 1;// دي اللي هتغير اسم اللاعب
    char piece = 'x'; // اللي هتغير الاكس ل او والعكس
    bool gameOver = false;
    make_board();
    print_board();
    while (!gameOver) {
        int col;
        cout << "turn " << piece << endl;
        cout << "player " << (currentPlayer == 1 ? player1.name : player2.name) << "'s turn\n please Enter column (1-7): \n";
        cin >> col;
        while (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "invalid number !,please try again(don't enter character \n";
            cout << "Enter number of column :\n ";
            cin >> col;

        }
        counter++;
        while (col <= 0 || col > 7)
        {
            cout << "invalid number of column ,please try again\n";
            cout << "player " << (currentPlayer == 1 ? player1.name : player2.name) << "'s turn \n please Enter column (1-7): \n";
            cin >> col;
            while (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "invalid number !,please try again(don't enter character \n";
                cout << "Enter number of column :\n ";
                cin >> col;
            }
        }
        col--;

        int row = 6; // هتشوف اول صف فاضي
        while (row >= 0 && board[row][col] != ' ')
        {
            row--;
        }
        if (row >= 0)
        {
            board[row][col] = piece;
            print_board();
            // هتتشك لو حد كسب
            if (checkWin(piece))
            {
                if (currentPlayer == 1) {
                    player1.point++;
                    x = 0;

                    cout << player1.name << ":" << player2.name << endl;
                    cout << " " << player1.point << " : " << player2.point << endl;
                }
                else if (currentPlayer == 2) {
                    player2.point++;
                    x = 0;
                    cout << player1.name << ":" << player2.name << endl;
                    cout << " " << player1.point << " : " << player2.point << endl;
                }
                cout << "congratulation " << (currentPlayer == 1 ? player1.name : player2.name) << "! " << endl << "you wins" << char(3) << endl;

                gameOver = true;
            }
            else if (BoardFull())
            {
                x = 0;
                gameOver = true;
                cout << "DRAW" << char(3) << endl;
                cout << "No one is win!" << endl;
                cout << player1.name << ":" << player2.name << endl;
                cout << " " << player1.point << " : " << player2.point << endl;
            }
            else
            {
                // Switch players
                currentPlayer = (currentPlayer == 1) ? 2 : 1;
                piece = (piece == 'x') ? 'o' : 'x';
            }

        }
        else
        {
            cout << "Column is full. Try again.\n";
        }
    }
}
void same_players() {
    string check_same_player;
    cout << "with the same players ? " << "Y / N\n";
    cin >> check_same_player;
    if (check_same_player == "y" || check_same_player == "Y") {
    }
    else if (check_same_player == "n" || check_same_player == "N") {
        cout << "Enter name player X" << endl;
        cin >> player1.name;
        cout << "Enter name player O" << endl;
        cin >> player2.name;
        player1.point = 0;
        player2.point = 0;
    }
    else {
        cout << "invalid char\n";
        same_players();
    }
}
void try_again1()
{
    string try_again;
    cout << "Play again? (y/n): ";
    cin >> try_again;
    if (try_again == "y" || try_again == "Y") {
        x = 1;
        same_players();
        while (x) {
            playConnectFour();
        }
        try_again1();
    }
    else if (try_again == "n" || try_again == "N") {
        x = 0;
        cout << "Good bye" << char(3);
    }
    else
    {
        cout << "invalid character,please try again \n" << endl;
        try_again1();
    }
}
//===========================COMMENTS================================
//1 2 1 2 1 2 2 1 2 1 2 1 1 2 3 4 3 4 3 4 4 3 4 3  4 3 3 4 5 6 5 6 5 6 6 5 6 5 6 5#include <iostream>