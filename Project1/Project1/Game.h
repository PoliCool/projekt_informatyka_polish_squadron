#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include "Player.h"
#include<map>
#include"Bullet.h"
#include "Enemy.h"
#include<string>
#include<sstream>

class Game
{
private:
    sf::RenderWindow* window;                 // main window

    std::map<std::string, sf::Texture*> textures; 
    std::vector<Bullet*> bullets;         
    void initGUI();                       

    Player* player;                         

    sf::RectangleShape playerHpBar;           // hp bar
    sf::RectangleShape playerHpBarBack;       // hp bar back

    float spawnTimer;                         
    float spawnTimerMax;                      
    std::vector<Enemy*> enemies;             

    sf::Text gameOverText;                    

    sf::Sprite worldBackground;               
    sf::Texture worldBackgroundTex;           

    void initWindow();                       
    void initTextures();                      
    void initSystems();                       

    void initPlayer();                        
    void initEnemies();                       
    void initWorld();                         

    sf::Font font;                            
    sf::Text pointText;                       

public:
    Game();                                   
    virtual ~Game();                          
    void run();                               // game loop

    void updateGUI();                         
    void renderGUI();                      

    unsigned points;                          // score

    void updateEnemies();                     // enemy logic
    void updateCombat();                      // combat logic
    void updatePollEvents();                  // input events
    void updateInput();                       // keyboard/mouse
    void updateBullets();                     // bullets logic
    void update();                            // update frame
    void updateWorld();                       // world update
    void updateCollision();                   // collision check
    void renderWorld();                       // draw bg
    void render();                            // full render
};
