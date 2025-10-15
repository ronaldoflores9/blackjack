#include "../include/Player.hpp"

Player::Player(std::string name, double bankroll)
    : name(std::move(name)), bankroll(bankroll) {}

void Player::newRound() {
  hand.clear();
  bet = 0.0;
}