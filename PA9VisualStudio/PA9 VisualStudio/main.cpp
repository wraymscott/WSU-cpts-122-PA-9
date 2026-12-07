#include <SFML/Graphics.hpp>
#include "MainMenu.hpp"


int main()
{

  MainMenu menu;
  menu.getChoice();
  
  while (menu.getChoice() != 2) { // Menu Loop
    menu.displayMenu();
    if (menu.getChoice() == 1) { // Run App
        //TODO
    }
  }

  return 0;
}