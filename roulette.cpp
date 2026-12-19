#include "casino.h"
#include <algorithm>
#include <array>

void roulette(Player& p) {
    int bet = getBet(p);
    if (!bet) return;
    int mode = input("1 — цвет, 2 — чётность, 3 — число: ", 1, 3);
    int pick;
    if (mode == 1) pick = input("1 — красное, 2 — чёрное: ", 1, 2);
    else if (mode == 2) pick = input("1 — нечётное, 2 — чётное: ", 1, 2);
    else pick = input("Число (0–36): ", 0, 36);

    const std::array<int,18> red = {1,3,5,7,9,12,14,16,18,19,21,23,25,27,30,32,34,36};
    int n = randomInt(0, 36);
    bool isRed = std::find(red.begin(), red.end(), n) != red.end();
    std::cout << "Выпало " << n << (n == 0 ? " зелёное" : isRed ? " красное" : " чёрное") << '\n';
    bool win = false;
    if (mode == 1) win = n != 0 && (pick == 1) == isRed;
    if (mode == 2) win = n != 0 && pick % 2 == n % 2;
    if (mode == 3) win = pick == n;
    settle(p, bet, win ? (mode == 3 ? 36 : 2) : 0);
}
