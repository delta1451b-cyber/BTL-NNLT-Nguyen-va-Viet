#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "GamePlay.h" 

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Snake Game Viet va Nguyen");
    window.setFramerateLimit(60);

    Menu menu(window);
    menu.displayMenu();
    
    if (menu.isExitSelected()) {
        window.close();
    }
    else if (menu.isPlaySelected()) {
        GamePlay game(window, menu.getSpeedMultiplier());
        game.startGame(); 
    }

    return 0;
}