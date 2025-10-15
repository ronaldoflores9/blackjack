#include "../include/Game.hpp"
#include <fstream>
#include <iostream>
#include <limits>

Game::Game(const std::string &playerName)
    : player(playerName, 200.0), dealer("Dealer", 0.0) {
  deck.shuffle();
  loadStats();
}

void Game::loadStats() {
  std::ifstream in(statsFile);
  if (!in)
    return;
  in >> stats.total >> stats.wins >> stats.losses >> stats.pushes >>
      stats.lastBankroll;
}

void Game::saveStats() const {
  std::ofstream out(statsFile);
  if (!out)
    return;
  out << stats.total << ' ' << stats.wins << ' ' << stats.losses << ' '
      << stats.pushes << ' ' << player.getBankroll();
}

void Game::initialDeal() {
  player.newRound();
  dealer.newRound();
  if (deck.empty())
    deck.shuffle();
  player.giveCard(deck.deal());
  dealer.giveCard(deck.deal());
  player.giveCard(deck.deal());
  dealer.giveCard(deck.deal());
}

void Game::playerTurn() {
  while (true) {
    std::cout << "\nTus cartas: " << player.getHand().toString() << " ("
              << player.getHand().value() << ")\n";
    std::cout << "Dealer: " << dealer.getHand().toString(true) << "\n";

    if (player.getHand().isBlackJack()) {
      std::cout << "\n¡Blackjack!\n";
      break;
    }
    if (player.getHand().isBust()) {
      std::cout << "\nTe pasaste de 21 (Bust).\n";
      break;
    }

    std::cout << "\n( H )it | ( S )tand ? ";
    char c;
    std::cin >> c;
    c = std::tolower(c);

    if (c == 'h') {
      player.giveCard(deck.deal());
    } else if (c == 's') {
      break;
    } else {
      std::cout << "Entrada inválida.\n";
    }
  }
}

void Game::dealerTurn() {
  std::cout << "\nCartas del dealer: " << dealer.getHand().toString(false)
            << " (" << dealer.getHand().value() << ")\n";

  while (true) {
    int v = dealer.getHand().value();
    if (v < 17) {
      dealer.giveCard(deck.deal());
      std::cout << "Dealer roba: " << dealer.getHand().toString(false) << " ("
                << dealer.getHand().value() << ")\n";
    } else {
      break;
    }
  }
}

void Game::settleBets() {
  int playerVal = player.getHand().value();
  int dealerVal = dealer.getHand().value();

  std::cout << "\nResultado - Tú: " << playerVal << " | Dealer: " << dealerVal
            << "\n";

  bool playerBJ = player.getHand().isBlackJack();
  bool dealerBJ = dealer.getHand().isBlackJack();

  double b = player.getBet();

  if (player.getHand().isBust()) {
    std::cout << "Pierdes la apuesta.\n";
    player.lose(b);
    stats.losses++;
  } else if (dealer.getHand().isBust()) {
    std::cout << "Dealer burst - Ganas!\n";
    player.win(b);
    stats.wins++;
  } else if (playerBJ && !dealerBJ) {
    std::cout << "Blackjack paga 3:2 — ¡Ganas!\n";
    player.win(b * 1.5);
    stats.wins++;
  } else if (dealerBJ && !playerBJ) {
    std::cout << "Dealer blackjack — pierdes.\n";
    player.lose(b);
    stats.losses++;
  } else if (playerVal > dealerVal) {
    std::cout << "Tienes más alto — ¡Ganas!\n";
    player.win(b);
    stats.wins++;
  } else if (playerVal < dealerVal) {
    std::cout << "Dealer más alto — pierdes.\n";
    player.lose(b);
    stats.losses++;
  } else {
    std::cout << "Empate — se devuelve la apuesta.\n";
    stats.pushes++;
  }

  stats.total++;
  saveStats();
}

bool Game::askPlayAgain() {
  std::cout << "\n¿Jugar otra ronda? (s/n): ";
  char c;
  std::cin >> c;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  return (std::tolower(c) == 's');
}

double Game::askBet() const {
  double b;
  while (true) {
    std::cout << "\nBankroll: $" << player.getBankroll() << "\n";
    std::cout << "Ingresa tu apuesta (o 0 para salir): $";
    std::cin >> b;

    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Entrada inválida.\n";
      continue;
    }

    if (b == 0)
      return 0;
    if (b < 0) {
      std::cout << "La apuesta debe ser positiva.\n";
      continue;
    }
    if (b > player.getBankroll()) {
      std::cout << "No tienes suficiente dinero.\n";
      continue;
    }
    return b;
  }
}

void Game::run() {
  std::cout << "\n=== BLACKJACK ===\n";
  std::cout << "Bienvenido, " << player.getName() << "!\n";

  if (stats.total > 0) {
    std::cout << "\nEstadísticas anteriores:\n";
    std::cout << "  Total de manos: " << stats.total << "\n";
    std::cout << "  Victorias: " << stats.wins << "\n";
    std::cout << "  Derrotas: " << stats.losses << "\n";
    std::cout << "  Empates: " << stats.pushes << "\n";
    if (stats.total > 0) {
      double winRate = 100.0 * stats.wins / stats.total;
      std::cout << "  Tasa de victoria: " << winRate << "%\n";
    }
    std::cout << "  Último bankroll: $" << stats.lastBankroll << "\n";
  }

  while (player.getBankroll() > 0) {
    double bet = askBet();
    if (bet == 0) {
      std::cout << "\nGracias por jugar!\n";
      break;
    }

    player.setBet(bet);
    initialDeal();

    std::cout << "\n--- Nueva ronda ---\n";
    playerTurn();

    if (!player.getHand().isBust()) {
      dealerTurn();
    }

    settleBets();

    std::cout << "\nBankroll actual: $" << player.getBankroll() << "\n";

    if (player.getBankroll() <= 0) {
      std::cout << "\n¡Te has quedado sin dinero!\n";
      break;
    }
  }

  std::cout << "\n=== Resumen final ===\n";
  std::cout << "Manos jugadas en esta sesión: " << stats.total << "\n";
  std::cout << "Bankroll final: $" << player.getBankroll() << "\n";
  std::cout << "\n¡Hasta la próxima!\n";
}