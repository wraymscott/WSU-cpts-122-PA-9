#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "EnemyProjectile.hpp"
#include "FriendlyProjectile.hpp"
#include <iostream>

class Enemy
{
public:
	Enemy(float x, float y, int startHealth = 1, int pointValue = 10,
		const std::string& imagePath = "assets/images/enemy_weak.png"); // takes the starting position of the enemy

	void draw(sf::RenderWindow& window); // draws the enemy to the window App

	void move(float deltaTime); // moves the enemy based on the time that has passed since the last frame

	EnemyProjectile shoot();

	
	int isHit(std::vector<FriendlyProjectile>& friendlyProjectiles); // removes the bullet that hit, returns points only when health reaches 0

private:

	sf::Sprite sprite; // image of the enemy's body (also its hitbox)
	sf::Clock shootCooldown;

	float speed; // pixels per second
	int health;
	int points;
	float elapsed; // total time this enemy has been alive
	float startX;  // x position it started at

};


class StrongEnemy : public Enemy // toughest enemy, worth the most points
{
public:
	StrongEnemy(float x, float y) : Enemy(x, y, 3, 30, "assets/images/enemy_strong.png") {}
};


class MediumEnemy : public Enemy  // middle row
{
public:
	MediumEnemy(float x, float y) : Enemy(x, y, 2, 20, "assets/images/enemy_medium.png") {}
};


class WeakEnemy : public Enemy // WEakest enemy dies in one hit
{
public:
	WeakEnemy(float x, float y) : Enemy(x, y, 1, 10, "assets/images/enemy_weak.png") {}
};


void spawnWave(std::vector<Enemy>& enemies); // fills the vector with a full formation of enemies 3 rows of 8

