#include "casino.h"
#include <thread>
#include <chrono>

void slots(Player& p) {
    int bet = getBet(p);
    if (!bet) return;
    int reel[3];
    for (int frame = 0; frame < 8; ++frame) {
        std::cout << "\r";
        for (int& value : reel) {
            value = randomInt(1, 7);
            std::cout << "[ " << value << " ] ";
        }
        std::cout << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
    }
    int a = reel[0], b = reel[1], c = reel[2];
    int factor = 0;
    if (a == b && b == c) factor = a == 7 ? 10 : 5;
    else if (a == b || a == c || b == c) factor = 2;
    if (factor == 10) std::cout << " ДЖЕКПОТ!";
    std::cout << "\nВыплата: " << bet * factor << '\n';
    settle(p, bet, factor);
}
