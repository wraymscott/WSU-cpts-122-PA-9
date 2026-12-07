/* 
Description: this main menu will show the name of the game (Space Invaders)
             which will be shown in the middle of the screen with a box under it
             inside this box there will be a green button that says "Play Game"
             and a red box under it of the same size that says "Exit Game"
*/

#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

class MainMenu
{
 public:
     //constructor
  MainMenu(sf::RenderWindow& defaultWindow);

  //since this is just a menu i shouldnt need a destructor 
  //nor a copy constructor but a getter is necessary for 
  //user choice.

  int getChoice()const;  // returns the choice made by the user (1 for play, 2 for exit)

  //function for printing the menu
  int displayMenu();

 private:

     int choice;  // used to determine which button has been selected 

//SFML has not been used much so most of this is looked up from internet
// searching "in general, what does a menu need in c++ sfml"

  sf::RenderWindow& window; //this will be the window for main menu
  sf::Font font;// this will be the font for the text

  sf::Text GameTitle; // game title text (Space Invaders)

  //now under this well add a box which will contain the play and exit buttons so 
  // it looks like a container. try and make it neon blue?
  sf::RectangleShape containerBox;  // container box for buttons

  //Play and exit buttons inside the container box
  //and its texts
  sf::RectangleShape playButton;  // play button
  sf::Text PlayButtonText;        // play button text

  sf::RectangleShape exitButton;  // exit button
  sf::Text ExitButtonText;        // exit button text

  
};