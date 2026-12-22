#include "casino.h"
#include <vector>

namespace {
struct Hand {
    int total = 0, highAces = 0;
    void draw(std::vector<int>& deck, const char* owner) {
        int i = randomInt(0, static_cast<int>(deck.size()) - 1);
        int rank = deck[i];
        deck[i] = deck.back();
        deck.pop_back();
        const char* labels[] = {"A","2","3","4","5","6","7","8","9","10","J","Q","K"};
        if (rank == 1) { total += 11; ++highAces; }
        else total += rank > 10 ? 10 : rank;
        while (total > 21 && highAces > 0) {
            total -= 10;
            --highAces;
        }
        std::cout << owner << " [" << labels[rank-1] << "]  Очки: " << total << '\n';
    }
};
}

void blackjack(Player& p) {
    int bet = getBet(p);
    if (!bet) return;
    std::vector<int> deck;
    for (int i = 0; i < 52; ++i) deck.push_back(i % 13 + 1);
    Hand player, dealer;
    player.draw(deck, "Вы");
    player.draw(deck, "Вы");
    dealer.draw(deck, "Дилер");
    while (player.total < 21 && input("1 — ещё карту, 0 — хватит: ", 0, 1))
        player.draw(deck, "Вы");
    if (player.total > 21) {
        std::cout << "Перебор!\n";
        settle(p, bet, 0);
        return;
    }
    while (dealer.total < 17) dealer.draw(deck, "Дилер");
    bool win = dealer.total > 21 || player.total > dealer.total;
    settle(p, bet, win ? 2 : player.total == dealer.total ? 1 : 0);
}
