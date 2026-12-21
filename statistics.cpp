#include "casino.h"
void showStatistics(const Player& p) {
    int count = p.wins + p.losses + p.draws;
    std::cout << "Раундов: " << count << "  Побед: " << p.wins
              << "  Поражений: " << p.losses << "  Ничьих: " << p.draws
              << "\nПроцент побед: " << (count ? 100.0 * p.wins / count : 0)
              << "%  Итог: " << p.balance - 1000 << '\n';
}
