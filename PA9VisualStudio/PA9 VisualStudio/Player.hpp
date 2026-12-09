#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <stdexcept>
#include <vector>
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

	int isHit(std::vector<EnemyProjectile>& invaderProjectiles);
	FriendlyProjectile shoot(); 

	private:
	
	sf::Texture playerTexture;
	sf::Sprite playerSprite;
	
	sf::Clock shootTimer;
	sf::Clock invincibleTimer;

	int health;
	float moveSpeed;
	sf::Vector2<int> position;
};