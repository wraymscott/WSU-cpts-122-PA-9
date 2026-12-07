#include "SpaceInvadersApp.hpp"

SpaceInvadersApp::SpaceInvadersApp() {

	// Initialization of screen
	screenSize.x = SCREEN_WIDTH;
	screenSize.y = SCREEN_HEIGHT;

	gameWindow.setSize(screenSize);
    gameWindow.setFramerateLimit(FRAMERATE);

}

int SpaceInvadersApp::runApp() { 
	
	while (player->isAlive()) // Main game loop
  {

  }; 

}

