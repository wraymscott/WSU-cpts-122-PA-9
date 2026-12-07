#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

constexpr unsigned int SCREEN_WIDTH = 500;
constexpr unsigned int SCREEN_HEIGHT = 500;
constexpr unsigned int FRAMERATE = 60;

class Player;
class Invader;
class FriendlyProjectile;
class InvaderProjectile;

class SpaceInvadersApp
{

public:
  SpaceInvadersApp(); // Constructor

  int runApp(); // starts a game, when gameover returns score

private:
  
  #pragma region attributes

  // Variable relating to the screen
  sf::Vector2u screenSize;
  sf::RenderWindow gameWindow; 

  Player* player;

  // Entity Vectors
  std::vector<Invader> enemies;
  std::vector<InvaderProjectile> enemyProjectiles;
  std::vector<FriendlyProjectile> friendlyProjectiles;

  int score;

  #pragma endregion

#pragma region methods

  void draw();

#pragma endregion
};