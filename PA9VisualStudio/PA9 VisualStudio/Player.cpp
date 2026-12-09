#include "Player.hpp"

Player::Player(int defaultHealth, float defaultMoveSpeed, sf::Vector2<int> startPosition)
: health(defaultHealth)
, moveSpeed(defaultMoveSpeed)
, position(startPosition)
, playerTexture()
, playerSprite(playerTexture)
{
	
	if (!playerTexture.loadFromFile(PLAYER_IMAGE_PATH)) {
		throw std::runtime_error(
			"Failed to load player.png from " + PLAYER_IMAGE_PATH
		);
	}

	playerSprite.setTexture(playerTexture, true);
	playerSprite.setPosition(sf::Vector2f(position));
}

int Player::getHealth()
{
	return health;
}


void Player::draw(sf::RenderWindow& gameWindow)
{
	gameWindow.draw(playerSprite);
}

void Player::moveLeft(float deltaTime)
{
	if (position.x > 0) {
		position.x -= moveSpeed * deltaTime;
		playerSprite.setPosition(sf::Vector2f(position));
	}
}

void Player::moveRight(float deltaTime, int screenWidth)
{
	if (position.x >= screenWidth - playerSprite.getTextureRect().size.x) {
		return;
	}
	else {
		position.x += moveSpeed * deltaTime;
		playerSprite.setPosition(sf::Vector2f(position));
	}
}

int Player::isHit(std::vector<EnemyProjectile>& invaderProjectiles)
{
	for (int i = 0; i < invaderProjectiles.size(); i++) {
		sf::FloatRect enemyHitbox = invaderProjectiles[i].getHitBox();
		sf::FloatRect playerHitbox = playerSprite.getGlobalBounds();
		if (playerHitbox.findIntersection(enemyHitbox).has_value()) {
			if (invincibleTimer.getElapsedTime().asSeconds() > 1.f) {
				// Hit
				health -= 1;
				invincibleTimer.restart();

				return i; 
			}
		}
	}

	return 0;
}

FriendlyProjectile Player::shoot()
{
	if (shootTimer.getElapsedTime().asSeconds() > .5) { // player can shoot
		sf::Vector2f playerCenter(position);
		playerCenter.x += playerSprite.getTextureRect().size.x / 2; // Adds half of the players size so bullet shoots from the center of the player

		FriendlyProjectile firedBullet{ sf::Vector2f(playerCenter) };

		shootTimer.restart(); // shooting is back on cooldown

		return firedBullet;
	}
	
	FriendlyProjectile firedBullet{ sf::Vector2f(0, -500) }; // Spawn bullet off screen
 	return firedBullet;
}
