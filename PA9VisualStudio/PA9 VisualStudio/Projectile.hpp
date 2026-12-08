#pragma once
#include <SFML/Graphics.hpp>

class Projectile
{
public:
	Projectile(sf::Vector2f size, sf::Vector2f position, sf::Vector2f vel, bool friendlyflagger); //constructor for the projectile

	Projectile(const Projectile & copy); //copy constructor for the projectile

	virtual ~Projectile(); //destructor for the projectile

	virtual void move(float deltaTime); //made virtual so it can be used by the child classes and override

	void draw(sf::RenderWindow& window)const; //draws the projectile to the window)

	sf::FloatRect getBounds()const; //gets the bounds of the projectile

	bool isFriendly()const; //returns if the projectile is friendly or not
	bool isOffScreen()const; //returns if the projectile is off the screen or not


protected:
	sf::RectangleShape shape; //picture for the projectile
	sf::Vector2f velocity; //speed of the projectile
	bool friendly; //is the projectile friendly or not


};

