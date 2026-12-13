#include "Four-in-a-row.h"
#include <algorithm>
#include <iostream>
#include <limits>

int FourInARowBoard::find_lowest_empty_row(int col) const
{
    for (int i = ROWS - 1; i >= 0; i = i - 1)
    {
        if (board[i][col] == BLANK)
        {
            return i;
        }
    }

    return -1;
}

bool FourInARowBoard::check_four_in_row(char sym) const
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j <= COLOMNS - 4; j++)
        {
            if (board[i][j] == sym &&
                board[i][j + 1] == sym &&
                board[i][j + 2] == sym &&
                board[i][j + 3] == sym)
            {
                return true;
            }
        }
    }

    for (int j = 0; j < COLOMNS; j++)
    {
        for (int i = 0; i <= ROWS - 4; i++)
        {
            if (board[i][j] == sym &&
                board[i + 1][j] == sym &&
                board[i + 2][j] == sym &&
                board[i + 3][j] == sym)
            {
                return true;
            }
        }
    }

    for (int i = 0; i <= ROWS - 4; i = i + 1)
    {
        for (int j = 0; j <= COLOMNS - 4; j = j + 1)
        {
            if (board[i][j] == sym &&
                board[i + 1][j + 1] == sym &&
                board[i + 2][j + 2] == sym &&
                board[i + 3][j + 3] == sym)
            {
                return true;
            }
        }
    }

    for (int i = 3; i < ROWS; i = i + 1)
    {
        for (int j = 0; j <= COLOMNS - 4; j = j + 1)
        {
            if (board[i][j] == sym &&
                board[i - 1][j + 1] == sym &&
                board[i - 2][j + 2] == sym &&
                board[i - 3][j + 3] == sym)
            {
                return true;
            }
        }
    }

    return false;
}

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(ROWS, COLOMNS, BLANK)
{
}

bool FourInARowBoard::update_board(const bgf::Move<char> &move)
{
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= COLOMNS)
    {
        return false;
    }

    if (sym != 'X' && sym != 'O')
    {
        return false;
    }

    int target_row = find_lowest_empty_row(col);
    if (target_row == -1)
    {
        return false;
    }

    board[target_row][col] = sym;
    n_moves = n_moves + 1;

    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char> &player) const
{
    return check_four_in_row(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < ROWS * COLOMNS)
    {
        return false;
    }

    if (is_win(player))
    {
        return false;
    }

    return true;
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int j = 0; j < COLOMNS; j++)
    {
        if (board[0][j] == BLANK)
        {
            moves.push_back(bgf::Move<char>(0, j, symbol));
        }
    }

    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players()
{
    std::string name1 = bgf::ConsoleUI<char>::prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = bgf::ConsoleUI<char>::prompt_player_type("Player 1 (X)");
    if (type1 == bgf::PlayerType::AI)
    {
        display_message("Smart AI is disabled for Four-in-a-row. Switching Player 1 to Random Computer.");
        type1 = bgf::PlayerType::RANDOM;
    }

    std::string name2 = bgf::ConsoleUI<char>::prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = bgf::ConsoleUI<char>::prompt_player_type("Player 2 (O)");
    if (type2 == bgf::PlayerType::AI)
    {
        display_message("Smart AI is disabled for Four-in-a-row. Switching Player 2 to Random Computer.");
        type2 = bgf::PlayerType::RANDOM;
    }

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM)
    {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }
    else
    {
        p1 = std::make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM)
    {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }
    else
    {
        p2 = std::make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int col = -1;

    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter column (0 to 6): ";
    if (!(std::cin >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}
