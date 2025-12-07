#define BULLET_H

#include<SFML/Graphics.hpp>
#include<iostream>

#pragma once
class Bullet
{
private:
    sf::Sprite shape;        // bullet spr
    sf::Vector2f direction;  // move dir
    float movementSpeed;    

public:
    Bullet();                
    Bullet(sf::Texture* texture, float pos_X, float pos_y,
        float dir_x, float dir_y, float movement_speed);
    virtual ~Bullet();       

    const sf::FloatRect getBounds() const; // hitbox

    void update();           
    void render(sf::RenderTarget* target); // draw
};
