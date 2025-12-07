#include "Enemy.h"

void Enemy::initVariables()
{
    this->pointCount = rand() % 8 + 3;            // random points
    this->speed = static_cast<float>(this->pointCount / 3); // fall speed
    this->type = 0;                                // enemy type
    this->hp = this->hpMax;                        // hp start
    this->hpMax = static_cast<int>(this->pointCount); // max hp
    this->damage = this->pointCount;              // dmg value
    this->points = this->pointCount;              // score value
}

void Enemy::initShape()
{
    this->shape.setRadius(this->pointCount * 5);          // size
    this->shape.setPointCount(this->pointCount);          
    this->shape.setFillColor(sf::Color(
        rand() % 255 + 1,
        rand() % 255 + 1,
        rand() % 255 + 1,
        255));                                            
}

Enemy::Enemy(float pos_x, float pos_y)
{
    this->initVariables();          
    this->initShape();               
    this->shape.setPosition(pos_x, pos_y); 
}

Enemy::~Enemy()
{
    // empty
}

const sf::FloatRect Enemy::getBounds() const
{
    return this->shape.getGlobalBounds(); 
}

const int& Enemy::getPoints() const
{
    return this->points; 
}

const int& Enemy::getDamage() const
{
    return this->damage; 
}

void Enemy::update()
{
    this->shape.move(0.f, this->speed); 
}

void Enemy::render(sf::RenderTarget* target)
{
    target->draw(this->shape); 
}
