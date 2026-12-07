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

int Player::isHit()
{
	return 0;
}

int Player::shoot()
{
	return 0;
}
