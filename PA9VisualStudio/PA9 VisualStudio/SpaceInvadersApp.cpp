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
			FriendlyProjectile newBullet = player.shoot();
			friendlyProjectiles.push_back(newBullet);
		}

		#pragma endregion

		std::vector<int> outOfBoundsBullets;
		for (int i = 0; i < friendlyProjectiles.size(); i++) { // iterate through all friendly bullets and move them
			friendlyProjectiles[i].move(deltaTime);
			if (friendlyProjectiles[i].getBounds().getCenter().y < 0) {
				outOfBoundsBullets.push_back(i);
			}
		}

		if (player.isHit(enemyProjectiles)) { // Player got hit
			outOfBoundsBullets.insert(outOfBoundsBullets.begin(), player.isHit(enemyProjectiles)); // Add the index of the bullet that hit player to get deleted
				;
		}
		
		//Delete all the out of bound bullets
		for (int i = static_cast<int>(outOfBoundsBullets.size()) - 1; i >= 0; i--) {
			friendlyProjectiles.erase(friendlyProjectiles.begin() + outOfBoundsBullets[i]);
		}


		draw();
	}
	return 0;
}

void SpaceInvadersApp::draw()
{
	gameWindow.clear();
	player.draw(gameWindow);

	for (int i = 0; i < friendlyProjectiles.size(); i++) { // loop through all bullets and draw them
		friendlyProjectiles[i].draw(gameWindow);
	}

	gameWindow.display();
}
