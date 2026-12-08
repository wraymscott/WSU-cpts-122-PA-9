#include "FriendlyProjectile.hpp"

//constructor for the friendly projectile, only needs the position
FriendlyProjectile::FriendlyProjectile(sf::Vector2f position)
//initializer list
: Projectile({ 4.f, 14.f }, position, { 0.f, 250.f })
{
	//set color of friendly projectile to gold(pops out more with red)
	shape.setFillColor({255,215,0});

	// Projectile goes up 
	velocity.x = 0;
	velocity.y = -500;
}

sf::FloatRect FriendlyProjectile::getHitBox()
{
	return shape.getGlobalBounds();
}
