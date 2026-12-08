#pragma once
#include "Projectile.hpp"


class EnemyProjectile : public  Projectile
{
public:
	// constructor for the enemy projectile, only needs the position

	EnemyProjectile(sf::Vector2f position);

	sf::FloatRect getHitBox();
};