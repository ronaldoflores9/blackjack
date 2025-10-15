#include "../include/Deck.hpp"
#include <algorithm>
#include <chrono>
#include <random>

Deck::Deck() { reset(); }

void Deck::reset() {
  cards.clear();
  for (int r = 1; r <= 13; r++) {
    cards.emplace_back(r, Suit::Clubs);
    cards.emplace_back(r, Suit::Diamonds);
    cards.emplace_back(r, Suit::Hearts);
    cards.emplace_back(r, Suit::Spades);
  }
  index = 0;
}

void Deck::shuffle() {
  std::mt19937 rng(static_cast<unsigned long>(
      std::chrono::high_resolution_clock::now().time_since_epoch().count()));
  std::shuffle(cards.begin(), cards.end(), rng);
  index = 0;
}

Card Deck::deal() {
    if(empty()) {
        reset();
        shuffle();
    }
    return cards[index++];
}