#ifndef GAME_HPP
#define GAME_HPP
#include "Deck.hpp"
#include "Player.hpp"
#include <string>

struct Stats {
  unsigned long total = 0;
  unsigned long wins = 0;
  unsigned long losses = 0;
  unsigned long pushes = 0;
  double lastBankroll = 0.0;
};

class Game {
public:
  Game(const std::string &playerName);
  void run();

private:
  void loadStats();
  void saveStats() const;

  void initialDeal();
  void playerTurn();
  void dealerTurn();
  void settleBets();

  bool askPlayAgain();
  double askBet() const;

  Deck deck;
  Player player;
  Player dealer;
  Stats stats;
  std::string statsFile = "data/stats.txt";
};

#endif