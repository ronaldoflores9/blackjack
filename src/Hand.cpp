#include "../include/Hand.hpp"
#include <sstream>

void Hand::clear() { cards.clear(); }

void Hand::add(const Card &c) { cards.push_back(c); }

int Hand::value() const {
  int total = 0;
  int aces = 0;
  for (const auto &c : cards) {
    int v = c.blackjackValue();
    if (v == 11)
      ++aces;
    total += v;
  }

  while (total > 21 && aces > 0) {
    total -= 10;
    --aces;
  }
  return total;
}

bool Hand::isBlackJack() const {
  if (cards.size() != 2)
    return false;
  bool hasAce = false;
  bool hasTen = false;

  for (const auto &c : cards) {
    if (c.rank == 1)
      hasAce = true;
    if (c.blackjackValue() == 10)
      hasTen = true;
  }
  return hasAce && hasTen;
}

std::string Hand::toString(bool hideFirst) const {
  std::stringstream ss;
  for (size_t i = 0; i < cards.size(); ++i) {
    if (i == 0 && hideFirst)
      ss << "[??]";
    else
      ss << cards[i].toString();
    if (i + 1 < cards.size())
      ss << " ";
  }
  return ss.str();
}