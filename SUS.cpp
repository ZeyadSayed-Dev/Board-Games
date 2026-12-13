#include "BoardGame_Framework.h"
#include "SUS.h"
#include <iostream>
#include <algorithm>
#include <optional>
#include <vector>
#include <limits>

int SUSBoard::count_Of_suslines() const
{
    int total = 0;

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
        {
            total = total + 1;
        }
    }

    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S')
        {
            total = total + 1;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
    {
        total = total + 1;
    }

    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
    {
        total = total + 1;
    }

    return total;
}

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK), score_s(0), score_u(0)
{
}

int SUSBoard::get_score_s() const
{
    return score_s;
}

int SUSBoard::get_score_u() const
{
    return score_u;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y))
    {
        return false;
    }

    if (board[x][y] != BLANK)
    {
        return false;
    }

    if (sym != 'S' && sym != 'U')
    {
        return false;
    }

    int before_count = count_Of_suslines();

    board[x][y] = sym;
    n_moves = n_moves + 1;

    int after_count = count_Of_suslines();
    int gained = after_count - before_count;

    if (sym == 'S')
    {
        score_s = score_s + gained;
    }
    else
    {
        score_u = score_u + gained;
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }

    char sym = player.get_symbol();
    if (sym == 'S')
    {
        return score_s > score_u;
    }
    else if (sym == 'U')
    {
        return score_u > score_s;
    }

    return false;
}

bool SUSBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }

    char sym = player.get_symbol();
    if (sym == 'S')
    {
        return score_s < score_u;
    }
    else if (sym == 'U')
    {
        return score_u < score_s;
    }

    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
    {
        return false;
    }

    return score_s == score_u;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    std::string name1 = bgf::ConsoleUI<char>::prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = bgf::ConsoleUI<char>::prompt_player_type("Player 1 (S)");
    if (type1 == bgf::PlayerType::AI)
    {
        display_message("Smart AI is disabled for SUS. Switching Player 1 to Random Computer.");
        type1 = bgf::PlayerType::RANDOM;
    }

    std::string name2 = bgf::ConsoleUI<char>::prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = bgf::ConsoleUI<char>::prompt_player_type("Player 2 (U)");
    if (type2 == bgf::PlayerType::AI)
    {
        display_message("Smart AI is disabled for SUS. Switching Player 2 to Random Computer.");
        type2 = bgf::PlayerType::RANDOM;
    }

    std::shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM)
    {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'S');
    }
    else
    {
        p1 = std::make_shared<bgf::Player<char>>(name1, 'S', bgf::PlayerType::HUMAN);
    }

    std::shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM)
    {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'U');
    }
    else
    {
        p2 = std::make_shared<bgf::Player<char>>(name2, 'U', bgf::PlayerType::HUMAN);
    }

    return {p1, p2};
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x = -1;
    int y = -1;

    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and column (0 to 2): ";
    if (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
