#include "SpaceInvadersApp.hpp"

SpaceInvadersApp::SpaceInvadersApp(sf::RenderWindow& window)
: screenSize(SCREEN_WIDTH, SCREEN_HEIGHT)
, gameWindow(window)
, player(3, 300.f, sf::Vector2i(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50))
, score(0)
{
	gameWindow.setFramerateLimit(FRAMERATE);
}
int SpaceInvadersApp::runApp() {
	
	sf::Clock clock;

	while (gameWindow.isOpen() && player.getHealth()) // Main game loop
	{
	
		while (const std::optional event = gameWindow.pollEvent()) { // Did user close window?
			if (event->is<sf::Event::Closed>()) {
				gameWindow.close();
			}
		}

		float deltaTime = clock.restart().asSeconds(); // Calculate deltaTime

		#pragma region User Input

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) { // Make player go left
			player.moveLeft(deltaTime);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
			player.moveRight(deltaTime, SCREEN_WIDTH);
		}

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) { // Shoot
			// TO DO ADD SHOOTING
		}

		#pragma endregion

		draw();
	}
	return 0;
}

void SpaceInvadersApp::draw()
{
	gameWindow.clear();
	player.draw(gameWindow);

	gameWindow.display();
}
