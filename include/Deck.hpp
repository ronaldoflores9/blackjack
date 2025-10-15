#ifndef DECK_HPP
#define DECK_HPP
#include "Card.hpp"
#include <vector>
#include <random>

class Deck {
public:
  Deck();
  void reset();
  void shuffle();
  Card deal();
  bool empty() const { return index >= (int)cards.size(); }

private:
  std::vector<Card> cards;
  int index = 0;
};

#endif