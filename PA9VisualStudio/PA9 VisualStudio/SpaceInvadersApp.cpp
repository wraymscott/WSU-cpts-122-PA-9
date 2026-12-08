#include "SpaceInvadersApp.hpp"

SpaceInvadersApp::SpaceInvadersApp(sf::RenderWindow& window)
: screenSize(SCREEN_WIDTH, SCREEN_HEIGHT)
, gameWindow(window)
, player(3, 300.f, sf::Vector2i(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50))
, score(0)
{
	gameWindow.setFramerateLimit(FRAMERATE);
	spawnWave(enemies);
}
int SpaceInvadersApp::runApp() {
	
	sf::Clock clock;
	std::srand(sf::Mouse::getPosition(gameWindow).x); // Seed random using the cursor position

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

		// Enemy firing
		float fireChance = std::min((score / 200.0f) * 0.002f, 0.0002f); // Magic numbers, jist is that fire rate scales off score, to a max of .002% per enemy
		for (int i = 0; i < enemies.size(); i++) {
			if ((std::rand() % 100) / 100.0f < fireChance) {
				enemyProjectiles.push_back(enemies[i].shoot());
			}
		}


		std::vector<int> outOfBoundsBullets;
		for (int i = 0; i < friendlyProjectiles.size(); i++) { // iterate through all friendly bullets and move them
			friendlyProjectiles[i].move(deltaTime);
			if (friendlyProjectiles[i].getBounds().getCenter().y < 0) {
				outOfBoundsBullets.push_back(i);
			}
		}
		
		for (int i = enemies.size() - 1; i >= 0; i--) {
			int points = enemies[i].isHit(friendlyProjectiles);
			if (points > 0) {
				score += points;
				enemies.erase(enemies.begin() + i);
			}
		}

		// Move bullets and check if they are out of bounds
		for (int i = enemyProjectiles.size() - 1; i >= 0; i--) {
			enemyProjectiles[i].move(deltaTime);
			if (enemyProjectiles[i].getBounds().getCenter().y > SCREEN_HEIGHT) {
				enemyProjectiles.erase(enemyProjectiles.begin() + i);
			}
		}

		//Move all enemies
		for (int i = 0; i < enemies.size(); i++) {
			enemies[i].move(deltaTime);
		}

		// Respawn enemies
		if (enemies.size() == 0) {
			spawnWave(enemies);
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

	for (int i = 0; i < enemyProjectiles.size(); i++) {
		enemyProjectiles[i].draw(gameWindow);
	}

	for (int i = 0; i < enemies.size(); i++) {
		enemies[i].draw(gameWindow);
	}

	gameWindow.display();
}
