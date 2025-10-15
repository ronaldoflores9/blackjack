#include "include/Game.hpp"
#include <iostream>

int main() {
    std::cout << "Ingresa tu nombre: ";
    std::string name; 
    std::getline(std::cin, name);
    if (name.empty()) name = "Jugador";

    Game game(name);
    game.run();
    return 0;
}