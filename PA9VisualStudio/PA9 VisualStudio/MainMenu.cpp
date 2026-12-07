#include "MainMenu.hpp"

using std::cout;
using std::endl;

MainMenu::MainMenu()
    // USED CLAUDE TO DEBUG
    // kept getting errors shown below:
    // no default constructor exists for class "sf::Text"
    // call of an object of a class type without appropriate operator()
    // or conversion functions to pointer-to-function type
    // couldnt figure this out asked claude and it said to put it
    // above the body insted of inside the body
    : choice(0), 
      window(sf::VideoMode({800, 600}), "Space Invaders"),
// makes a window size 800x600 with title Space Invaders
      GameTitle(font),
      PlayButtonText(font),
      ExitButtonText(font)
{ 
    //Used Claude to generate pseudocode to follow while building the constructors body
    if (!font.openFromFile("assets/bitcount.ttf"))
    {
     cout << "could not load this font" << endl;
    }

    // now we have to set up the the game title
    //this will say Space Invaders
    GameTitle.setString("Space Invaders"); //is the title that should appear
    GameTitle.setCharacterSize(50); //experimenting with sizes
    GameTitle.setFillColor(sf::Color(248, 59, 58)); //punch red according to colorcodefinder.io
    GameTitle.setPosition({200.f, 50.f});//the.f means float according to google

    //now we have to set up the COntainer Box
    containerBox.setSize({400.f, 300.f});  // size of the box
    containerBox.setPosition({200.f, 170.f});  // position of the box
    containerBox.setFillColor(sf::Color(24, 24, 28, 200));  // dark transparent gotten 
    containerBox.setOutlineColor(sf::Color(249, 241,16));  // allows us to make it Yellow/gold
    containerBox.setOutlineThickness(4.f);  // thickness of the outline
     
//now we have to work on the play button
    playButton.setSize({280.f, 70.f});  // size of the button)
    playButton.setPosition({260.f, 230.f});  // position of the button
    playButton.setFillColor(sf::Color(50, 50, 50));  // dark color
    playButton.setOutlineColor(sf::Color(57, 255, 20));  // green outline
    playButton.setOutlineThickness(3.f);  // thickness of the outline
    PlayButtonText.setString("1.) Play Game"); //text inside this button
    PlayButtonText.setCharacterSize(30); //texts size
    PlayButtonText.setFillColor(sf::Color(255, 255, 255));  // white text
    PlayButtonText.setPosition({290.f, 245.f});  // position of the text inside the button
        

//now we have to work on the exit button
    exitButton.setSize({280.f, 70.f});               // size of the button)
    exitButton.setPosition({260.f, 340.f});          // position of the button
    exitButton.setFillColor(sf::Color(50, 50, 50));  // dark color
    exitButton.setOutlineColor(sf::Color(255, 57, 57));  // red outline
    exitButton.setOutlineThickness(3.f);  // thickness of the outline
    ExitButtonText.setString("2.) Exit Game");  // text inside this button
    ExitButtonText.setCharacterSize(30);        // text size
    ExitButtonText.setFillColor(sf::Color(255, 255, 255));  // white text
    ExitButtonText.setPosition({290.f, 355.f});  // position of the text inside the button
}

int MainMenu::getChoice() const 
{ 
	return choice; 
}

void MainMenu::displayMenu() 
{ 
    while (window.isOpen())
    {
      while (const std::optional user = window.pollEvent())
      {
          if (user->is<sf::Event::Closed>()) //if the window gets closed all together
          {
            choice = 2;
            window.close();
          }

          //if 1 of the 2 options gets chosen
          if (const auto* key = user->getIf<sf::Event::KeyPressed>())
          {
              //if 1 gets pressed
            if (key->code == sf::Keyboard::Key::Num1)
            {
              //so if they choose 1
              choice = 1;
              window.close();
            }

            //else if 2 gets clicked
            else if (key->code == sf::Keyboard::Key::Num2)
            {
                //if they choose exit or 2
              choice = 2;
              window.close();
            }
          }
      }

      window.clear(sf::Color::Black);//makes the window black

      window.draw(containerBox);
      window.draw(GameTitle);
      window.draw(playButton);
      window.draw(PlayButtonText);
      window.draw(exitButton);
      window.draw(ExitButtonText);

      window.display();
    }
}
