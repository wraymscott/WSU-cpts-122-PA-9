#include "FriendlyProjectile.hpp"

//constructor for the friendly projectile, only needs the position
FriendlyProjectile::FriendlyProjectile(sf::Vector2f position)
//initializer list
	: Projectile({4.f, 14.f}, position, {0.f, -500.f}, true)
{
	//set color of friendly projectile to gold(pops out more with red)
	shape.setFillColor({255,215,0});


}
