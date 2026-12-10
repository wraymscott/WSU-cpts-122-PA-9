#pragma once

#include "Player.hpp"

class testPlayer : private Player
{

	public:
	void runTests();
	private:
	bool moveLeftTest();
	bool moveRightTest();
	bool shootTest();
};

class testProjectile : private Projectile
{
	public:
	testProjectile();
	void runTests();
	private:
	void shootTest();
	void moveTest();
};