#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <random>

#include "Player.hpp"
#include "EnemyProjectile.hpp"
#include "FriendlyProjectile.hpp"
#include "Enemy.hpp"

constexpr unsigned int SCREEN_WIDTH = 800;
constexpr unsigned int SCREEN_HEIGHT = 800;
constexpr unsigned int FRAMERATE = 60;



class SpaceInvadersApp
{

public:
  SpaceInvadersApp(sf::RenderWindow& window); // Constructor

  int runApp(); // starts a game, when gameover returns score

private:
  
  #pragma region attributes

  // Variable relating to the screen
  sf::Vector2u screenSize;
  sf::RenderWindow& gameWindow; 

  Player player;

  // Entity Vectors
  std::vector<Enemy> enemies;
  std::vector<EnemyProjectile> enemyProjectiles;
  std::vector<FriendlyProjectile> friendlyProjectiles;

  int score;

  #pragma endregion

#pragma region methods

  void draw();

#pragma endregion
};