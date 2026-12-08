#include "EnemyProjectile.hpp"

EnemyProjectile::EnemyProjectile(sf::Vector2f position)
	: Projectile({ 4.f, 14.f }, position, {0.f, 250.f}, false)
{
	shape.setFillColor({ 200,0,0 });
		//sets color to red "Punch red" specifally

}
