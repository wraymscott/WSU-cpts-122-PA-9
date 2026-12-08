#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>
#include "EnemyProjectile.hpp"
#include "FriendlyProjectile.hpp"

const std::string PLAYER_IMAGE_PATH = "assets/images/player.png";

class Player
{
	public:

	Player(int defaultHealth = 3, float defaultMoveSpeed = 250,
		sf::Vector2<int> startPosition = { 0, 0 });

	int getHealth();
	void draw(sf::RenderWindow& gameWindow);
	void moveLeft(float deltaTime);
	void moveRight(float deltaTime, int screenWidth);

	int isHit(); // TODO REQUIRES PROJECTILE CLASS
	FriendlyProjectile shoot(); // TODO REQUIRES PROJECTILE CLASS

	private:
	
	sf::Texture playerTexture;
	sf::Sprite playerSprite;
	
	sf::Clock shootTimer;

	int health;
	float moveSpeed;
	sf::Vector2<int> position;
};