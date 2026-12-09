/*
Description: this enemy class represents the invaders that move down the
			 screen toward the player. 
			 Enemies can shoot an enemy projectile from their lower center
			 and check if a friendly projectile hit them. Each enemy has
			 health and a point value, so a hit only destroys it (and gives
			 points) once its health reaches 0.

			The three types of enemies are StrongEnemy, MediumEnemy, and WeakEnemy , 
			they give different amount of points based on their heath
*/

// Used Claude to guide me through using SFML, adding visuals, and Debuging
	
#include "Enemy.hpp"
#include <map>
#include <cmath>

// loads each image file only once and shares it between all enemies of that type
static const sf::Texture& loadTexture(const std::string& path)
{
	static std::map<std::string, sf::Texture> textures;
	auto it = textures.find(path);
	if (it == textures.end())
	{
		sf::Texture tex;
		if (!tex.loadFromFile(path))
			std::cout << "could not load " << path << std::endl;
		it = textures.emplace(path, std::move(tex)).first;
	}
	return it->second;
}

Enemy::Enemy(float x, float y, int startHealth, int pointValue, const std::string& imagePath)
	: sprite(loadTexture(imagePath)), speed(10.f), health(startHealth), points(pointValue),
	elapsed(0.f), startX(x)
{
	sprite.setPosition({ x, y }); // starting position


	sf::Vector2u size = sprite.getTexture().getSize();  	// scale the image 
	if (size.x > 0 && size.y > 0)
		sprite.setScale({ 40.f / size.x, 30.f / size.y });
}

void Enemy::draw(sf::RenderWindow& window)
{
	window.draw(sprite);
}

void Enemy::move(float deltaTime)
{
	elapsed += deltaTime;
	float sway = std::sin(elapsed * 2.f) * 30.f; // swings 30 px left and right
	sprite.setPosition({ startX + sway, sprite.getPosition().y + speed * deltaTime }); // sway while moving down
}


EnemyProjectile Enemy::shoot()  // returns enemy projectile that starts at the lower center of enemy
{
	if (shootCooldown.getElapsedTime().asSeconds() > 3.0) { // Can enemy shoot
		sf::Vector2f pos = sprite.getPosition();

		shootCooldown.restart(); // shooting is back on cooldown

		return EnemyProjectile({ pos.x + 20.f, pos.y + 30.f }); // projectile only needs a position
	}
	else {
		return EnemyProjectile({ -100.f, 0.f }); // spawn bullet off screen
	}
}


int Enemy::isHit(std::vector<FriendlyProjectile>& friendlyProjectiles) // returns points if this enemy is destroyed, otherwise 0
{
	for (auto it = friendlyProjectiles.begin(); it != friendlyProjectiles.end(); ++it)
	{
		if (sprite.getGlobalBounds().findIntersection(it->getBounds()))
		{
			friendlyProjectiles.erase(it); // bullet is used up
			health--;
			if (health <= 0)
				return points; // destroyed
			return 0;          // damaged but still alive
      
		}
    
  }
	return 0;
}


void spawnWave(std::vector<Enemy>& enemies) // fills the vector with 3 rows of 8 enemies
{
	const float spacingX = 80.f;    // distance between columns
	const float spacingY = 70.f;    // distance between rows
	const float formationX = 80.f;  // left edge of the formation
	const float formationY = 40.f;  // top edge of the formation

  
	for (int col = 0; col < 8; col++)
    
	{
    
		enemies.push_back(StrongEnemy(formationX + col * spacingX, formationY));                 // top row
		enemies.push_back(MediumEnemy(formationX + col * spacingX, formationY + spacingY));      // middle row
		enemies.push_back(WeakEnemy(formationX + col * spacingX, formationY + spacingY * 2));    // bottom row
	}



  
}
