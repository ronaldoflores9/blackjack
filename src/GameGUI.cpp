#include "../include/GameGUI.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

GameGUI::GameGUI(const std::string &playerName)
    : window(sf::VideoMode({1200, 800}), "Blackjack Game",
             sf::Style::Titlebar | sf::Style::Close),
      player(playerName, 200.0), dealer("Dealer", 0.0),
      state(GameState::BETTING) {

  window.setFramerateLimit(60);

  // Try to load a system font
  if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
    if (!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
      std::cerr << "Warning: Could not load font. Using default.\n";
    }
  }

  deck.shuffle();
  loadStats();
}

void GameGUI::loadStats() {
  std::ifstream in(statsFile);
  if (!in)
    return;
  in >> stats.total >> stats.wins >> stats.losses >> stats.pushes >>
      stats.lastBankroll;
}

void GameGUI::saveStats() const {
  std::ofstream out(statsFile);
  if (!out)
    return;
  out << stats.total << ' ' << stats.wins << ' ' << stats.losses << ' '
      << stats.pushes << ' ' << player.getBankroll();
}

void GameGUI::run() {
  while (window.isOpen()) {
    handleEvents();
    update();
    render();
  }
}

void GameGUI::handleEvents() {
  while (const std::optional event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) {
      window.close();
    }

    if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>()) {
      if (state == GameState::BETTING && typingBet) {
        if (keyPressed->code == sf::Keyboard::Key::Backspace) {
          if (!betInput.empty()) {
            betInput.pop_back();
          }
        } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
          try {
            double bet = std::stod(betInput);
            if (bet > 0 && bet <= player.getBankroll()) {
              player.setBet(bet);
              typingBet = false;
              betInput = "";
              initialDeal();
              state = GameState::PLAYER_TURN;
            } else {
              message = "Apuesta inválida!";
              messageTimer = 2.0f;
            }
          } catch (...) {
            message = "Número inválido!";
            messageTimer = 2.0f;
          }
        } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
          typingBet = false;
          betInput = "";
        }
      }
    }

    if (const auto *textEntered = event->getIf<sf::Event::TextEntered>()) {
      if (state == GameState::BETTING && typingBet) {
        char c = static_cast<char>(textEntered->unicode);
        if ((c >= '0' && c <= '9') || c == '.') {
          betInput += c;
        }
      }
    }

    if (const auto *mouseButtonPressed =
            event->getIf<sf::Event::MouseButtonPressed>()) {
      if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
        if (state == GameState::BETTING) {
          // Bet button
          if (isMouseOverButton(500, 400, 200, 60)) {
            typingBet = true;
            betInput = "";
          }
        } else if (state == GameState::PLAYER_TURN) {
          // Hit button
          if (isMouseOverButton(400, 650, BTN_WIDTH, BTN_HEIGHT)) {
            playerHit();
          }
          // Stand button
          if (isMouseOverButton(400 + BTN_WIDTH + BTN_SPACING, 650, BTN_WIDTH,
                                BTN_HEIGHT)) {
            playerStand();
          }
        } else if (state == GameState::ROUND_END) {
          // New Round button
          if (isMouseOverButton(500, 650, 200, 60)) {
            if (player.getBankroll() > 0) {
              startNewRound();
            } else {
              state = GameState::GAME_OVER;
            }
          }
        } else if (state == GameState::GAME_OVER) {
          // Exit button
          if (isMouseOverButton(500, 650, 200, 60)) {
            window.close();
          }
        }
      }
    }
  }
}

void GameGUI::update() {
  float dt = clock.restart().asSeconds();

  if (messageTimer > 0) {
    messageTimer -= dt;
  }

  if (state == GameState::DEALER_TURN) {
    static float dealerTimer = 0.0f;
    dealerTimer += dt;

    if (dealerTimer > 1.0f) {
      dealerTimer = 0.0f;
      int v = dealer.getHand().value();
      if (v < 17 && !dealer.getHand().isBust()) {
        dealer.giveCard(deck.deal());
      } else {
        settleBets();
        state = GameState::ROUND_END;
      }
    }
  }
}

void GameGUI::render() {
  window.clear(sf::Color(0, 100, 50)); // Green background

  sf::Text title(font, "BLACKJACK", 48);
  title.setPosition({window.getSize().x / 2.0f - 120, 20});
  title.setFillColor(sf::Color::White);
  window.draw(title);

  // Draw player name and bankroll
  sf::Text playerInfo(font,
                      player.getName() + " - Bankroll: $" +
                          std::to_string((int)player.getBankroll()),
                      24);
  playerInfo.setPosition({50, 100});
  playerInfo.setFillColor(sf::Color::White);
  window.draw(playerInfo);

  // Draw stats
  std::stringstream statsText;
  statsText << "Partidas: " << stats.total << " | Victorias: " << stats.wins
            << " | Derrotas: " << stats.losses
            << " | Empates: " << stats.pushes;
  sf::Text statsDisplay(font, statsText.str(), 18);
  statsDisplay.setPosition({50, 140});
  statsDisplay.setFillColor(sf::Color::Yellow);
  window.draw(statsDisplay);

  if (state == GameState::BETTING) {
    sf::Text prompt(font, "Haz tu apuesta:", 32);
    prompt.setPosition({window.getSize().x / 2.0f - 150, 300});
    prompt.setFillColor(sf::Color::White);
    window.draw(prompt);

    drawButton(window, typingBet ? betInput + "_" : "Click para apostar", 500,
               400, 200, 60, isMouseOverButton(500, 400, 200, 60));

    if (typingBet) {
      sf::Text hint(font, "Enter para confirmar, Esc para cancelar", 16);
      hint.setPosition({450, 480});
      hint.setFillColor(sf::Color(200, 200, 200));
      window.draw(hint);
    }
  } else if (state != GameState::GAME_OVER) {
    // Draw dealer's hand
    sf::Text dealerLabel(font, "Dealer", 24);
    dealerLabel.setPosition({50, 200});
    dealerLabel.setFillColor(sf::Color::White);
    window.draw(dealerLabel);

    float dealerCardX = 100;
    for (size_t i = 0; i < dealer.getHand().size(); i++) {
      bool hide = (state == GameState::PLAYER_TURN && i == 0);
      drawCard(window, dealer.getHand().getCards()[i], dealerCardX, 240, hide);
      dealerCardX += 100;
    }

    if (state != GameState::PLAYER_TURN) {
      sf::Text dealerValue(
          font, "Valor: " + std::to_string(dealer.getHand().value()), 20);
      dealerValue.setPosition({50, 360});
      dealerValue.setFillColor(sf::Color::White);
      window.draw(dealerValue);
    }

    // Draw player's hand
    sf::Text playerLabel(font, player.getName(), 24);
    playerLabel.setPosition({50, 420});
    playerLabel.setFillColor(sf::Color::White);
    window.draw(playerLabel);

    float playerCardX = 100;
    for (const auto &card : player.getHand().getCards()) {
      drawCard(window, card, playerCardX, 460, false);
      playerCardX += 100;
    }

    sf::Text playerValue(
        font, "Valor: " + std::to_string(player.getHand().value()), 20);
    playerValue.setPosition({50, 580});
    playerValue.setFillColor(sf::Color::White);
    window.draw(playerValue);

    sf::Text betDisplay(
        font, "Apuesta: $" + std::to_string((int)player.getBet()), 20);
    betDisplay.setPosition({50, 610});
    betDisplay.setFillColor(sf::Color::Yellow);
    window.draw(betDisplay);

    // Draw buttons based on state
    if (state == GameState::PLAYER_TURN) {
      if (!player.getHand().isBust() && !player.getHand().isBlackJack()) {
        drawButton(window, "HIT", 400, 650, BTN_WIDTH, BTN_HEIGHT,
                   isMouseOverButton(400, 650, BTN_WIDTH, BTN_HEIGHT));
        drawButton(window, "STAND", 400 + BTN_WIDTH + BTN_SPACING, 650,
                   BTN_WIDTH, BTN_HEIGHT,
                   isMouseOverButton(400 + BTN_WIDTH + BTN_SPACING, 650,
                                     BTN_WIDTH, BTN_HEIGHT));
      }
    } else if (state == GameState::ROUND_END) {
      drawButton(window, "Nueva Ronda", 500, 650, 200, 60,
                 isMouseOverButton(500, 650, 200, 60));
    }
  }

  if (state == GameState::GAME_OVER) {
    sf::Text gameOver(font, "¡Sin dinero! Juego terminado", 40);
    gameOver.setPosition({window.getSize().x / 2.0f - 250, 350});
    gameOver.setFillColor(sf::Color::Red);
    window.draw(gameOver);

    drawButton(window, "Salir", 500, 650, 200, 60,
               isMouseOverButton(500, 650, 200, 60));
  }

  // Draw message if active
  if (messageTimer > 0 && !message.empty()) {
    sf::Text msgText(font, message, 28);
    msgText.setPosition({window.getSize().x / 2.0f - 100, 720});
    msgText.setFillColor(sf::Color::Red);
    window.draw(msgText);
  }

  window.display();
}

void GameGUI::drawCard(sf::RenderWindow &window, const Card &card, float x,
                       float y, bool hidden) {
  sf::RectangleShape cardRect({sf::Vector2f(80, 110)});
  cardRect.setPosition({x, y});
  cardRect.setFillColor(sf::Color::White);
  cardRect.setOutlineThickness(2);
  cardRect.setOutlineColor(sf::Color::Black);
  window.draw(cardRect);

  if (hidden) {
    sf::Text backText(font, "?", 60);
    backText.setPosition({x + 25, y + 20});
    backText.setFillColor(sf::Color::Blue);
    window.draw(backText);
  } else {
    sf::Text cardText(font, card.toString(), 28);
    cardText.setPosition({x + 10, y + 35});

    // Color based on suit
    if (card.suit == Suit::Hearts || card.suit == Suit::Diamonds) {
      cardText.setFillColor(sf::Color::Red);
    } else {
      cardText.setFillColor(sf::Color::Black);
    }
    window.draw(cardText);
  }
}

void GameGUI::drawButton(sf::RenderWindow &window, const std::string &text,
                         float x, float y, float width, float height,
                         bool hover) {
  sf::RectangleShape button({sf::Vector2f(width, height)});
  button.setPosition({x, y});
  button.setFillColor(hover ? sf::Color(100, 150, 255)
                            : sf::Color(70, 130, 220));
  button.setOutlineThickness(2);
  button.setOutlineColor(sf::Color::White);
  window.draw(button);

  sf::Text buttonText(font, text, 20);
  sf::FloatRect textBounds = buttonText.getLocalBounds();
  buttonText.setPosition({x + width / 2 - textBounds.size.x / 2,
                          y + height / 2 - textBounds.size.y / 2 - 5});
  buttonText.setFillColor(sf::Color::White);
  window.draw(buttonText);
}

bool GameGUI::isMouseOverButton(float x, float y, float width, float height) {
  sf::Vector2f mousePos = window.mapPixelToCoords(
      sf::Mouse::getPosition(window), window.getDefaultView());
  return mousePos.x >= x && mousePos.x <= x + width && mousePos.y >= y &&
         mousePos.y <= y + height;
}

void GameGUI::initialDeal() {
  player.newRound();
  dealer.newRound();
  if (deck.empty())
    deck.shuffle();
  player.giveCard(deck.deal());
  dealer.giveCard(deck.deal());
  player.giveCard(deck.deal());
  dealer.giveCard(deck.deal());

  if (player.getHand().isBlackJack()) {
    message = "¡Blackjack!";
    messageTimer = 3.0f;
    dealerTurn();
    settleBets();
    state = GameState::ROUND_END;
  }
}

void GameGUI::playerHit() {
  player.giveCard(deck.deal());
  if (player.getHand().isBust()) {
    message = "¡Te pasaste! (Bust)";
    messageTimer = 3.0f;
    settleBets();
    state = GameState::ROUND_END;
  }
}

void GameGUI::playerStand() { state = GameState::DEALER_TURN; }

void GameGUI::dealerTurn() {
  while (dealer.getHand().value() < 17) {
    dealer.giveCard(deck.deal());
  }
}

void GameGUI::settleBets() {
  int playerVal = player.getHand().value();
  int dealerVal = dealer.getHand().value();

  bool playerBJ = player.getHand().isBlackJack();
  bool dealerBJ = dealer.getHand().isBlackJack();

  double b = player.getBet();

  if (player.getHand().isBust()) {
    message = "Pierdes: $" + std::to_string((int)b);
    player.lose(b);
    stats.losses++;
  } else if (dealer.getHand().isBust()) {
    message = "¡Dealer burst! Ganas: $" + std::to_string((int)b);
    player.win(b);
    stats.wins++;
  } else if (playerBJ && !dealerBJ) {
    message = "¡Blackjack! Ganas: $" + std::to_string((int)(b * 1.5));
    player.win(b * 1.5);
    stats.wins++;
  } else if (dealerBJ && !playerBJ) {
    message = "Dealer blackjack. Pierdes: $" + std::to_string((int)b);
    player.lose(b);
    stats.losses++;
  } else if (playerVal > dealerVal) {
    message = "¡Ganas! +$" + std::to_string((int)b);
    player.win(b);
    stats.wins++;
  } else if (playerVal < dealerVal) {
    message = "Pierdes: $" + std::to_string((int)b);
    player.lose(b);
    stats.losses++;
  } else {
    message = "Empate - Se devuelve tu apuesta";
    stats.pushes++;
  }

  messageTimer = 5.0f;
  stats.total++;
  saveStats();
}

void GameGUI::startNewRound() {
  message = "";
  state = GameState::BETTING;
  typingBet = false;
  betInput = "";
}
