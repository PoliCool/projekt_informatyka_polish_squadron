#include "Player.h"

void Player::initVeriables()
{
    this->movementSpeed = 2.f;          // move speed
    // atk cooldown max
    this->attackCooldownMax = 10.f;     // atk cooldown max
    this->attackCooldown = this->attackCooldownMax; 
    this->hpMax = 120;                  // max hp
    this->hp = this->hpMax;             // current hp
}

void Player::initTexture()
{
    // load texture
    if (!this->texture.loadFromFile("Textures/statek_final.png"))
    {
        std::cout << "ERROR::PLAYER::INITTEXTURE::Cannot load texture"; //  error
    }
}

void Player::initSprite()
{
    this->sprite.setTexture(this->texture); // set texture
    this->sprite.scale(0.1f, 0.1f);         // scale sprite
}

void Player::initGUI()
{
   
}

Player::Player() {
    this->initVeriables();  
    this->initTexture();     
    this->initSprite();     
}

Player::~Player() {
   
}

const sf::Vector2f& Player::getPos() const
{
    return this->sprite.getPosition(); 
}

const sf::FloatRect Player::getBounds() const
{
    return this->sprite.getGlobalBounds(); 
}

const int& Player::getHp() const
{
    return this->hp; 
}

const int& Player::getHpMax() const
{
    return this->hpMax; 
}

void Player::setPosition(const sf::Vector2f pos)
{
    this->sprite.setPosition(pos); 
}

void Player::setPosition(const float x, const float y)
{
    this->sprite.setPosition(x, y); 
}

void Player::setHp(const int hp)
{
    this->hp = hp; 
}

void Player::loseHp(const int value)
{
    this->hp -= value; // lose hp
    if (this->hp < 0)
        this->hp = 0;  // clamp zero
}

void Player::move(const float dirX, const float dirY)
{
    this->sprite.move(this->movementSpeed * dirX,
        this->movementSpeed * dirY); // move sprite
}

const bool Player::canAttack()
{
    if (this->attackCooldown >= this->attackCooldownMax)
    {
        this->attackCooldown = 0.f; // reset cooldown
        return true;                
    }
    return false; // cooldown not ready
}

void Player::updateAttack()
{
    if (this->attackCooldown < this->attackCooldownMax)
        this->attackCooldown += 0.5f; // regen cooldownd
}

void Player::update()
{
    this->updateAttack(); 
}

void Player::render(sf::RenderTarget& target)
{
    target.draw(this->sprite); 
}
