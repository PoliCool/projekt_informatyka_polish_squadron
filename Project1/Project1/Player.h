#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Player
{
private:
    sf::Sprite sprite;     // player sprite
    sf::Texture texture;   // player tex

    float movementSpeed;   // move speed

    float attackCooldown;      // atk cd
    float attackCooldownMax;   // atk cd max

    void initVeriables();  
    void initTexture();    
    void initSprite();     

    int hp;                // current hp
    int hpMax;             // max hp

    void initGUI();        // init gui

public:
    Player();              
    virtual ~Player();     

    const sf::Vector2f& getPos() const;      // get pos
    const sf::FloatRect getBounds() const;   // hitbox
    const int& getHp() const;                // get hp
    const int& getHpMax() const;             // get hp max

    void setPosition(const sf::Vector2f pos); // set pos
    void setPosition(const float x, const float y); // set pos xy
    void setHp(const int hp);                // set hp
    void loseHp(const int value);            // dec hp

    void move(const float dirX, const float dirY); // move
    const bool canAttack();                  // atk ready?
    void updateAttack();                     // cd update
    void update();                           
    void render(sf::RenderTarget& target);   // draw spr
};
