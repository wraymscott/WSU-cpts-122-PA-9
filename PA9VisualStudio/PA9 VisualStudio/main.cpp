#include <SFML/Graphics.hpp>

// DISCAIMER THIS TEST USED AI TOO GENERATE

int main()
{
  sf::RenderWindow window(sf::VideoMode({800u, 600u}), "SFML 3 Test");
  window.setFramerateLimit(60);

  constexpr float radius = 60.f;
  sf::CircleShape circle(radius);
  circle.setFillColor(sf::Color(100, 180, 250));
  circle.setOrigin({radius, radius});
  circle.setPosition({400.f, 300.f});

  while (window.isOpen())
  {
    while (const auto event = window.pollEvent())
    {
      if (event->is<sf::Event::Closed>())
      {
        window.close();
      }
      else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
      {
        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
        {
          window.close();
        }
      }
    }

    window.clear(sf::Color(24, 24, 28));
    window.draw(circle);
    window.display();
  }

  return 0;
}