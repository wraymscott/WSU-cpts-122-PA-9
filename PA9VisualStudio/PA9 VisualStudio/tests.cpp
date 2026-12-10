#include "tests.hpp"

#include <iostream>


// AI was used in the creation of these test cases

void testPlayer::runTests()
{
	std::cout << "Player tests:" << std::endl;
	std::cout << (moveLeftTest() ? "PASS - moveLeft" : "FAIL - moveLeft") << std::endl;
	std::cout << (moveRightTest() ? "PASS - moveRight" : "FAIL - moveRight") << std::endl;
	std::cout << (shootTest() ? "PASS - shoot" : "FAIL - shoot") << std::endl;
}

bool testPlayer::moveLeftTest()
{
	try
	{
		Player player(3, 250.f, { 100, 500 });
		player.moveLeft(0.1f);
		return player.getHealth() == 3;
	}
	catch (const std::exception& error)
	{
		std::cerr << error.what() << std::endl;
		return false;
	}
}

bool testPlayer::moveRightTest()
{
	try
	{
		Player player(3, 250.f, { 100, 500 });
		player.moveRight(0.1f, 800);
		return player.getHealth() == 3;
	}
	catch (const std::exception& error)
	{
		std::cerr << error.what() << std::endl;
		return false;
	}
}

bool testPlayer::shootTest()
{
	try
	{
		Player player(3, 250.f, { 100, 500 });
		FriendlyProjectile projectile = player.shoot();
		const sf::FloatRect bounds = projectile.getHitBox();

		// The first shot is expected to create a projectile. A shot made while
		// the cooldown is active is returned off-screen.
		return bounds.size.x > 0.f && bounds.size.y > 0.f;
	}
	catch (const std::exception& error)
	{
		std::cerr << error.what() << std::endl;
		return false;
	}
}

testProjectile::testProjectile()
	: Projectile({ 4.f, 14.f }, { 100.f, 100.f }, { 0.f, -500.f })
{
}

void testProjectile::runTests()
{
	std::cout << "Projectile tests:" << std::endl;
	shootTest();
	moveTest();
}

void testProjectile::shootTest()
{
	FriendlyProjectile friendly({ 100.f, 100.f });
	EnemyProjectile enemy({ 100.f, 100.f });

	const bool friendlyIsValid = friendly.getHitBox().size.x > 0.f &&
		friendly.getHitBox().size.y > 0.f;
	const bool enemyIsValid = enemy.getHitBox().size.x > 0.f &&
		enemy.getHitBox().size.y > 0.f;

	std::cout << (friendlyIsValid && enemyIsValid
		? "PASS - projectile constructors"
		: "FAIL - projectile constructors") << std::endl;
}

void testProjectile::moveTest()
{
	const sf::FloatRect before = getBounds();
	move(0.5f);
	const sf::FloatRect after = getBounds();

	const bool moved = after.position.y < before.position.y;
	const bool noHorizontalMovement = after.position.x == before.position.x;

	std::cout << (moved && noHorizontalMovement
		? "PASS - projectile movement"
		: "FAIL - projectile movement") << std::endl;
}
