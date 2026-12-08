#include "Projectile.hpp"

Projectile::Projectile(sf::Vector2f size, sf::Vector2f position, sf::Vector2f vel, bool friendlyflagger)
//this will be a be an initializer list that will initialize the shape, velocity, and friendly variables
	: shape(size),velocity(vel), friendly(friendlyflagger)
{
	//set the origin of the bullet at its center
	//using float since the brackets dont allow for a double
	float centerX = size.x / 2.f;
	float centerY = size.y / 2.f;
	shape.setOrigin({centerX, centerY});

	//now set the position of the bullet to the position that was passed in
	shape.setPosition(position);

	//set to a white as default, children will override
	shape.setFillColor(sf::Color::White);

}

//copy constructor for the projectile
Projectile::Projectile(const Projectile & copy)
{
	shape = copy.shape;
	velocity = copy.velocity;
	friendly = copy.friendly;
}

//destructor for the projectile
Projectile::~Projectile()
{
	//left empty since there is no dynamic memory allocation in this class
}

//how the projectile will move, this will be overridden by the child classes
void Projectile::move(float deltaTime)
{
	shape.move(velocity * deltaTime);
	//moves projectile based off the velocity and change in time
	//this is default and will change in child classes
}

//draws the projectile to the window
void Projectile::draw(sf::RenderWindow & window) const
{
	window.draw(shape);
	//draws projectile to the window
}

//gets the bounds of the projectile
sf::FloatRect Projectile::getBounds() const
{
	return shape.getGlobalBounds();
}

//returns if the projectile is friendly or not
bool Projectile::isFriendly() const
{
	return friendly;
}

//returns if the projectile is off the screen or not
bool Projectile::isOffScreen() const
{
	//top edge of bounds
	float gBoundsTop = shape.getGlobalBounds().position.y;

	//bottom edge of bounds
	float gBoundsBotttom = shape.getGlobalBounds().position.y +
		shape.getGlobalBounds().size.y;

	//left edge of bounds
	float gBoundsLeft = shape.getGlobalBounds().position.x;

	//right edge of bounds
	float gBoundsRight = shape.getGlobalBounds().position.x +
		shape.getGlobalBounds().size.x;

	if (gBoundsBotttom < 0) //left through the top
	{
		return true;
	}

	if (gBoundsTop > 600) //left through the bottom
	{
		return true;
	}

	if (gBoundsRight < 0) //left through the left side
	{
		return true;
	}

	if (gBoundsLeft > 800) //left through the right side
	{
		return true;
	}
	
	else
	{
		return false;
	}
}