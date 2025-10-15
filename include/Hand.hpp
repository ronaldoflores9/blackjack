#ifndef HAND_HPP
#define HAND_HPP
#include "Card.hpp"
#include <string>
#include <vector>

class Hand {
public:
  void clear();
  void add(const Card &c);
  int value() const;
  bool isBlackJack() const;
  bool isBust() const { return value() > 21; }
  std::string toString(bool hideFirst = false) const;
  size_t size() const { return cards.size(); }
  const std::vector<Card> &getCards() const { return cards; }

private:
  std::vector<Card> cards;
};
#endif