#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <random>
#include <cstdlib>

struct Player {
    std::string name;
    long long balance = 1000;
    int wins = 0, losses = 0, draws = 0;
};

inline int input(const std::string& prompt, int low, int high) {
    for (;;) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) std::exit(0);
        std::istringstream stream(line);
        int n;
        char extra;
        if (stream >> n && !(stream >> extra) && n >= low && n <= high) return n;
        std::cout << "Введите целое число от " << low << " до " << high << ".\n";
    }
}

inline int randomInt(int low, int high) {
    static std::mt19937 generator(std::random_device{}());
    return std::uniform_int_distribution<int>(low, high)(generator);
}

inline int getBet(const Player& p) {
    int limit = p.balance > 1000000 ? 1000000 : static_cast<int>(p.balance);
    return input("Ставка (0 — назад): ", 0, limit);
}

// Коэффициент включает возврат ставки. 0 — проигрыш, 1 — ничья.
inline void settle(Player& p, int bet, int multiplier) {
    long long change = 1LL * bet * (multiplier - 1);
    p.balance += change;
    if (change > 0) ++p.wins;
    else if (change < 0) ++p.losses;
    else ++p.draws;
    std::cout << "Изменение баланса: " << change << "   Осталось: " << p.balance << '\n';
}

void roulette(Player&);
void blackjack(Player&);
void slots(Player&);
void showRules();
void showStatistics(const Player&);
void saveGame(const Player&);
bool loadGame(Player&);
