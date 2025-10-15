#ifndef CARD_HPP
#define CARD_HPP

#include <string>

enum class Suit { Clubs, Diamonds, Hearts, Spades };


struct Card {
    int rank; 
    Suit suit;

    Card(int r = 1, Suit s = Suit::Clubs) : rank(r), suit(s) {}

    int blackjackValue() const;
    std::string toString() const;
};

#endif