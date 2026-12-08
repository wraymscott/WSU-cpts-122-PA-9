#include "EnemyProjectile.hpp"

EnemyProjectile::EnemyProjectile(sf::Vector2f position)
	: Projectile({ 4.f, 14.f }, position, {0.f, 250.f})
{
	shape.setFillColor({ 200,0,0 });
		//sets color to red "Punch red" specifally
	
	// Projectile goes in the down direction
	velocity.x = 0;
	velocity.y = 500;
}

sf::FloatRect EnemyProjectile::getHitBox()
{
	return shape.getGlobalBounds();
}
