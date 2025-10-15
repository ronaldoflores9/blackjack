#include "include/GameGUI.hpp"
#include <iostream>

int main() {
  std::cout << "Bienvenido al Blackjack!\n";
  std::cout << "Ingresa tu nombre: ";
  std::string name;
  std::getline(std::cin, name);
  if (name.empty())
    name = "Jugador";

  GameGUI game(name);
  game.run();
  return 0;
}