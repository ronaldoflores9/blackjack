#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Hand.hpp"
#include <string>

class Player {
public:
  explicit Player(std::string name, double bankroll = 100.0);

  void newRound();
  void giveCard(const Card &c) { hand.add(c); }

  const Hand &getHand() const { return hand; }
  Hand &getHand() { return hand; }

  const std::string &getName() const { return name; }

  void setBet(double b) { bet = b; }
  double getBet() const { return bet; }

  double getBankroll() const { return bankroll; }
  void win(double amount) { bankroll += amount; }
  void lose(double amount) {
    bankroll -= amount;
    if (bankroll < 0)
      bankroll = 0;
  }

private:
  std::string name;
  Hand hand;
  double bankroll;
  double bet = 0.0;
};

#endif