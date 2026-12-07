#include <SFML/Graphics.hpp>
#include "MainMenu.hpp"
#include "SpaceInvadersApp.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "Space Invaders");
    window.setFramerateLimit(FRAMERATE);

    MainMenu menu(window);

    while (window.isOpen()) {
        int choice = menu.displayMenu(); 
        if (choice == 1) {
            SpaceInvadersApp gameApp(window);
            gameApp.runApp();
        }
        else if (choice == 2) {
            window.close();
        }
    }

    return 0;
}