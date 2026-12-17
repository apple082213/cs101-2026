#include <iostream>
#include <limits>

class TicTacToe {
public:
    TicTacToe() {
        reset();
    }

    void reset() {
        for (int i = 0; i < 9; ++i) {
            board_[i] = static_cast<char>('1' + i);
        }
        current_player_ = 1;
    }

    void play() {
        while (true) {
            printBoard();
            int pos = readMove();
            char mark = currentMark();
            board_[pos - 1] = mark;

            if (checkWin(mark)) {
                printBoard();
                std::cout << "==>Player " << current_player_ << " win\n";
                break;
            }

            if (isDraw()) {
                printBoard();
                std::cout << "==>Game draw\n";
                break;
            }

            current_player_ = (current_player_ == 1) ? 2 : 1;
        }
    }

private:
    char board_[9];
    int current_player_;

    char currentMark() const {
        return (current_player_ == 1) ? 'X' : 'O';
    }

    int readMove() const {
        while (true) {
            std::cout << "Player " << current_player_
                      << ", 請輸入『1-9』的數字: ";
            int choice = 0;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "請重新輸入下一步\n";
                continue;
            }

            if (choice < 1 || choice > 9 ||
                board_[choice - 1] == 'X' || board_[choice - 1] == 'O') {
                std::cout << "請重新輸入下一步\n";
                continue;
            }

            return choice;
        }
    }

    bool checkWin(char mark) const {
        const int wins[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };
        for (const auto& w : wins) {
            if (board_[w[0]] == mark &&
                board_[w[1]] == mark &&
                board_[w[2]] == mark) {
                return true;
            }
        }
        return false;
    }

    bool isDraw() const {
        for (int i = 0; i < 9; ++i) {
            if (board_[i] != 'X' && board_[i] != 'O') {
                return false;
            }
        }
        return true;
    }

    void printCellRow(int start_idx) const {
        std::cout << "     █      █\n";
        std::cout << "  " << board_[start_idx] << "  █  "
                  << board_[start_idx + 1] << "   █  "
                  << board_[start_idx + 2] << "\n";
        std::cout << "     █      █\n";
    }

    void printBoard() const {
        std::cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        std::cout << "Player 1 (X) -  Player 2 (O)\n\n";
        printCellRow(0);
        std::cout << "████████████████████████\n";
        printCellRow(3);
        std::cout << "████████████████████████\n";
        printCellRow(6);
        std::cout << "\n";
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
