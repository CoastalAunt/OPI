#include "casino.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Player p;
    bool resume = loadGame(p) && input("Продолжить игру " + p.name + "? 1 — да, 0 — новая: ", 0, 1);
    if (!resume) {
        p = Player{};
        std::cout << "Имя игрока: ";
        if (!std::getline(std::cin, p.name)) return 0;
        if (p.name.empty()) p.name = "Гость";
    }
    while (true) {
        std::cout << "\n======= CASINO ROYALE =======\n" << p.name << " | " << p.balance
                  << " фишек\n1. Рулетка\n2. Блэкджек\n3. Автомат\n4. Статистика\n5. Правила\n0. Сохранить и выйти\n";
        int choice = input("> ", 0, 5);
        if (!choice) { saveGame(p); break; }
        if (choice <= 3 && !p.balance) {
            std::cout << "Фишки закончились. Для новой игры перезапустите программу.\n";
            continue;
        }
        switch (choice) {
            case 1: roulette(p); break;
            case 2: blackjack(p); break;
            case 3: slots(p); break;
            case 4: showStatistics(p); break;
            case 5: showRules(); break;
        }
        if (choice <= 3) saveGame(p);
    }
}
