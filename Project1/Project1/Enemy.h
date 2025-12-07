#ifndef ENEMY_H
#define ENEMY_H

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Enemy
{
private:
    unsigned pointCount;        
    sf::CircleShape shape;       
    float speed;                
    int type;                   
    int hp;                      
    int hpMax;                   
    int damage;                 
    int points;                  

    void initVariables();        
    void initShape();            

public:
    Enemy(float pos_x, float pos_y); 
    virtual ~Enemy();                

    const sf::FloatRect getBounds() const; // hitbox

    const int& getPoints() const;    
    const int& getDamage() const;   

    void update();                   
    void render(sf::RenderTarget* target); 
};

#endif
