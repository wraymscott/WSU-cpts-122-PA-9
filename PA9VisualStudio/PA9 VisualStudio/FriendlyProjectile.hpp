#pragma once
#include "Projectile.hpp"


class FriendlyProjectile : public  Projectile
{

public:
    //constructor for the friendly projectile, only needs the position)

    FriendlyProjectile(sf::Vector2f position);
    
    sf::FloatRect getHitBox();

};

