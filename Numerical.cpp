#include "Numerical.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

Numerical::Numerical()
    : Board<int>(3, 3, BLANK)
{
}
bool Numerical::check_three_cells(int a, int b, int c) const
{
    if (a == BLANK || b == BLANK || c == BLANK)
    {
        return false;
    }

    if (a + b + c == 15)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool Numerical::update_board(const Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    if (num < 1 || num > 9 || used_numbers.count(num) > 0)
    {
        return false;
    }
    if (n_moves % 2 == 0)
    {
        if (num % 2 == 0)
        {
            return false;
        }
    }
    else
    {
        if (num % 2 != 0)
        {
            return false;
        }
    }

    board[x][y] = num;
    ++n_moves;
    return true;
}

bool Numerical::is_win(const Player<int> &player) const
{
    for (int i = 0; i < 3; i++)
    {
        if (check_three_cells(board[i][0], board[i][1], board[i][2]))
        {
            return true;
        }
        if (check_three_cells(board[0][i], board[1][i], board[2][i]))
        {
            return true;
        }
    }
    if (check_three_cells(board[0][0], board[1][1], board[2][2]))
    {
        return true;
    }
    if (check_three_cells(board[0][2], board[1][1], board[2][0]))
    {
        return true;
    }
    return false;
}

bool Numerical::is_draw(const Player<int> &player) const
{
    if (n_moves == 9 && !is_win(player))
    {
        return true;
    }
    else
    {
        return false;
    }
}
vector<Move<int>> Numerical::get_valid_moves(int symbol) const
{
    vector<Move<int>> moves;
    vector<int> available_nums;

    for (int num = 1; num <= 9; num++)
    {
        if (used_numbers.count(num) == 0)
        {
            if (symbol == 1 && num % 2 != 0)
            {
                available_nums.push_back(num);
            }
            else if (symbol == 2 && num % 2 == 0)
            {
                available_nums.push_back(num);
            }
        }
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == BLANK)
            {
                for (int k = 0; k < available_nums.size(); k++)
                {
                    moves.push_back(Move<int>(i, j, available_nums[k]));
                }
            }
        }
    }
    return moves;
}
NumericalConsoleUI::NumericalConsoleUI()
    : ConsoleUI<int>(3)
{
}
PlayerType NumericalConsoleUI::confirm_player_type(const string &label)
{
    cout << "Choose " << label << " type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n> ";

    int choice = 1;
    while (!(cin >> choice) || (choice != 1 && choice != 2))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2)
    {
        return PlayerType::RANDOM;
    }
    else
    {
        return PlayerType::HUMAN;
    }
}

shared_ptr<Player<int>> NumericalConsoleUI::create_single_player(const string &label, int symbol)
{
    string name = prompt_player_name(label);
    PlayerType type = confirm_player_type(label);

    if (type == PlayerType::RANDOM)
    {
        return make_shared<RandomPlayer<int>>(name, symbol);
    }
    else
    {
        return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
    }
}
array<shared_ptr<Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    shared_ptr<Player<int>> player1 = create_single_player("Player 1 (Odd: 1, 3, 5, 7, 9)", 1);
    shared_ptr<Player<int>> player2 = create_single_player("Player 2 (Even: 2, 4, 6, 8)", 2);

    return {player1, player2};
}

optional<Move<int>> NumericalConsoleUI::get_human_move(const Player<int> &player)
{
    int x, y, num;
    string type_hint;

    if (player.get_symbol() == 1)
    {
        type_hint = "Odd: 1, 3, 5, 7, 9";
    }
    else
    {
        type_hint = "Even: 2, 4, 6, 8";
    }

    cout << endl
         << player.get_name() << " (" << type_hint << "), enter x, y (0 to 2) and number: ";

    while (!(cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter x (0-2), y (0-2), and number (1-9): ";
    }

    return Move<int>(x, y, num);
}
