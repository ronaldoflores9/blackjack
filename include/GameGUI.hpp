#ifndef GAMEGUI_HPP
#define GAMEGUI_HPP

#include "Deck.hpp"
#include "Player.hpp"
#include <SFML/Graphics.hpp>
#include <string>

struct Stats {
  unsigned long total = 0;
  unsigned long wins = 0;
  unsigned long losses = 0;
  unsigned long pushes = 0;
  double lastBankroll = 0.0;
};

class GameGUI {
public:
  GameGUI(const std::string &playerName);
  void run();

private:
  enum class GameState {
    BETTING,
    PLAYER_TURN,
    DEALER_TURN,
    ROUND_END,
    GAME_OVER
  };

  void loadStats();
  void saveStats() const;

  void handleEvents();
  void update();
  void render();

  void initialDeal();
  void playerHit();
  void playerStand();
  void dealerTurn();
  void settleBets();
  void startNewRound();

  void drawCard(sf::RenderWindow &window, const Card &card, float x, float y,
                bool hidden = false);
  void drawButton(sf::RenderWindow &window, const std::string &text, float x,
                  float y, float width, float height, bool hover = false);
  bool isMouseOverButton(float x, float y, float width, float height);

  sf::RenderWindow window;
  sf::Font font;

  Deck deck;
  Player player;
  Player dealer;
  Stats stats;

  GameState state;
  std::string statsFile = "data/stats.txt";
  std::string message;
  float messageTimer = 0.0f;

  // Input handling
  std::string betInput = "";
  bool typingBet = false;

  // Button positions
  const float BTN_WIDTH = 120.0f;
  const float BTN_HEIGHT = 50.0f;
  const float BTN_SPACING = 20.0f;

  sf::Clock clock;
};

#endif
