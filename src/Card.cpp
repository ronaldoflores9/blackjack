
#include "../include/Card.hpp"
#include <sstream>

int Card::blackjackValue() const {
    if (rank >= 10) return 10; // 10, J, Q, K
    if (rank == 1) return 11;  // Ace como 11 por defecto
    return rank;               // 2..9
}

std::string Card::toString() const {
    static const char* ranks[] = {"A","2","3","4","5","6","7","8","9","10","J","Q","K"};
    static const char* suits[] = {"♣","♦","♥","♠"};
    std::stringstream ss;
    int idx = (rank==1?0:(rank-1));
    ss << ranks[idx] << suits[(int)suit];
    return ss.str();
}