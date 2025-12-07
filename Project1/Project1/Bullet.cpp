#include "Bullet.h"

Bullet::Bullet() {
   
}

Bullet::Bullet(sf::Texture* texture, float pos_X, float pos_y,
    float dir_x, float dir_y, float movement_speed)
{
    this->shape.setTexture(*texture);   
    this->shape.scale(0.1f, 0.1f);      

    this->shape.setPosition(pos_X, pos_y); 
    this->direction.x = dir_x;            
    this->direction.y = dir_y;            
    this->movementSpeed = movement_speed;  
}

Bullet::~Bullet() {
   
}

const sf::FloatRect Bullet::getBounds() const
{
    return this->shape.getGlobalBounds(); // hitbox
}

void Bullet::update()
{
    this->shape.move(this->movementSpeed * this->direction); // move
}

void Bullet::render(sf::RenderTarget* target)
{
    target->draw(this->shape); 
}
