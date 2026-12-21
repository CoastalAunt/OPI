#include "casino.h"
#include <fstream>

void saveGame(const Player& p) {
    std::ofstream file("player.txt");
    file << p.name << '\n' << p.balance << ' ' << p.wins << ' ' << p.losses << ' ' << p.draws << '\n';
    file.close();
    if (!file) std::cerr << "Ошибка сохранения player.txt\n";
}

bool loadGame(Player& p) {
    std::ifstream file("player.txt");
    Player temp;
    if (!std::getline(file, temp.name) || temp.name.empty()) return false;
    if (!(file >> temp.balance >> temp.wins >> temp.losses >> temp.draws)) return false;
    if (temp.balance < 0 || temp.balance > 1000000000000000LL ||
        temp.wins < 0 || temp.losses < 0 || temp.draws < 0 ||
        0LL + temp.wins + temp.losses + temp.draws > 1000000000) return false;
    p = temp;
    return true;
}
