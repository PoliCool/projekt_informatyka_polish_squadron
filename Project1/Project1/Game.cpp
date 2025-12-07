#include "Game.h"

Game::Game() {
    this->initWindow();    
    this->initTextures(); 
    this->initWorld();     
    this->initGUI();       
    this->initPlayer();    
    this->initEnemies();  
    this->initSystems();   
}

Game::~Game()
{
    delete this->window;  
    delete this->player;   

    for (auto& i : this->textures)
        delete i.second;   // free tex

    for (auto* i : this->bullets)
        delete i;          // free bullets

    for (auto* i : this->enemies)
        delete i;          // free enemies
}

void Game::initGUI()
{
    this->font.loadFromFile("Fonts/fast.ttf"); // load font

    this->pointText.setPosition(700.f, 25.f);  // pos text
    this->pointText.setFont(this->font);       // set font
    this->pointText.setCharacterSize(18);      // text size
    this->pointText.setFillColor(sf::Color::White); // color
    this->pointText.setString("test");         // default text

    this->gameOverText.setFont(this->font);    // game over font
    this->gameOverText.setCharacterSize(100);  // size
    this->gameOverText.setFillColor(sf::Color::Red); // color
    this->gameOverText.setString("GAME OVER"); 
    this->gameOverText.setPosition(
        this->window->getSize().x / 2.f - this->gameOverText.getGlobalBounds().width / 2,
        this->window->getSize().y / 2.f - this->gameOverText.getGlobalBounds().height / 2); // center text

    this->playerHpBar.setSize(sf::Vector2f(300.f, 25.f)); // hp bar size
    this->playerHpBar.setFillColor(sf::Color::Red);       // hp bar color
    this->playerHpBar.setPosition(sf::Vector2f(20.f, 20.f)); // pos

    this->playerHpBarBack = this->playerHpBar;            // copy bar
    this->playerHpBarBack.setFillColor(sf::Color(21, 21, 21, 200)); // bg color
}

void Game::initWindow()
{
    this->window = new sf::RenderWindow(
        sf::VideoMode(800, 600), "Polish Squadron",
        sf::Style::Close | sf::Style::Titlebar);          // create win
    this->window->setFramerateLimit(144);                 // fps limit
    this->window->setVerticalSyncEnabled(false);          // vsync off
}

void Game::initTextures()
{
    this->textures["BULLET"] = new sf::Texture();         
    this->textures["BULLET"]->loadFromFile("Textures/bullet.png"); 
}

void Game::initSystems()
{
    this->points = 0; // start score
}

void Game::initPlayer()
{
    this->player = new Player(); // new player
}

void Game::initEnemies()
{
    this->spawnTimerMax = 50.f; // max timer
    this->spawnTimer = this->spawnTimerMax; // start value
}

void Game::initWorld()
{
    this->worldBackgroundTex.loadFromFile("Textures/background.jpg"); 
    this->worldBackground.setTexture(this->worldBackgroundTex);      
}

void Game::run()
{
    while (this->window->isOpen()) // main loop
    {
        this->updatePollEvents();  // handle events
        if (this->player->getHp() > 0)
            this->update();        // update game

        this->render();            // draw frame
    }
}

void Game::updateGUI()
{
    std::stringstream ss;         
    ss << " Points: " << this->points << "  ";
    this->pointText.setString(ss.str());

    float hpPercent =
        static_cast<float>(this->player->getHp()) / this->player->getHpMax(); 

    this->playerHpBar.setSize(
        sf::Vector2f(300.f * hpPercent, this->playerHpBar.getSize().y)); // scale bar
}

void Game::renderGUI()
{
    this->window->draw(this->pointText);     // draw points
    this->window->draw(this->playerHpBarBack); // bar back
    this->window->draw(this->playerHpBar);     // hp bar
}

void Game::updateCombat()
{
    for (int i = 0; i < this->enemies.size(); i++)
    {
        bool enemy_deleted = false;

        for (size_t k = 0; k < bullets.size() && enemy_deleted == false; k++)
        {
            if (this->enemies[i]->getBounds().intersects(this->bullets[k]->getBounds()))
            {
                this->points += this->enemies[i]->getPoints(); // add score

                delete this->enemies[i];                      // rm enemy
                this->enemies.erase(this->enemies.begin() + i);
                delete this->bullets[k];                      // rm bullet
                this->bullets.erase(this->bullets.begin() + k);

                enemy_deleted = true; // stop checking
            }
        }
    }
}

void Game::updatePollEvents()
{
    sf::Event e;

    while (this->window->pollEvent(e)) // poll events
    {
        if (e.Event::type == sf::Event::Closed)
            this->window->close();    // close win

        if (e.Event::KeyPressed && e.Event::key.code == sf::Keyboard::Escape)
            this->window->close();    // esc exit
    }
}

void Game::updateInput()
{
    // movement keys
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        this->player->move(-1.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        this->player->move(1.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        this->player->move(0.f, -1.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        this->player->move(0.f, 1.f);

    if (sf::Mouse::isButtonPressed(sf::Mouse::Left) && this->player->canAttack())
    {
        // spawn bullet
        this->bullets.push_back(
            new Bullet(
                this->textures["BULLET"],
                this->player->getPos().x + this->player->getBounds().width / 2.f,
                this->player->getPos().y,
                0.f,
                -1.f,
                5.f));
    }
}

void Game::updateBullets()
{
    unsigned counter = 0;
    for (auto* bullet : this->bullets)
    {
        bullet->update(); // move bullet

        if (bullet->getBounds().top + bullet->getBounds().height < 0.f)
        {
            delete this->bullets.at(counter);           // free
            this->bullets.erase(this->bullets.begin() + counter); // remove
        }
        ++counter;
    }
}

void Game::updateEnemies()
{
    this->spawnTimer += 0.5f; // inc timer

    if (this->spawnTimer >= this->spawnTimerMax)
    {
        this->enemies.push_back(
            new Enemy(rand() % this->window->getSize().x - 20.f, -100.f)); // spawn
        this->spawnTimer = 0.f; // reset
    }

    unsigned counter = 0;
    for (auto* enemy : this->enemies)
    {
        enemy->update(); // move enemy

        if (enemy->getBounds().top > this->window->getSize().y)
        {
            delete this->enemies.at(counter);           // free
            this->enemies.erase(this->enemies.begin() + counter); // rm
        }
        else if (enemy->getBounds().intersects(this->player->getBounds()))
        {
            this->player->loseHp(this->enemies.at(counter)->getDamage()); // dmg
            delete this->enemies.at(counter); // free
            this->enemies.erase(this->enemies.begin() + counter); // rm
        }
        ++counter;
    }
}

void Game::update()
{
    this->updateInput();     
    this->player->update();  
    this->updateCollision(); 

    this->updateBullets();  
    this->updateEnemies();   
    this->updateGUI();       
    this->updateCombat();    
    this->updateWorld();     
}

void Game::updateWorld()
{
    // empty (future)
}

void Game::updateCollision()
{
    // left bound
    if (this->player->getBounds().left < 0.f)
        this->player->setPosition(0.f, this->player->getBounds().top);

    // top bound
    if (this->player->getBounds().top < 0.f)
        this->player->setPosition(player->getBounds().left, 0.f);

    // right bound
    if (this->player->getBounds().left + this->player->getBounds().width
        >= this->window->getSize().x)
    {
        this->player->setPosition(
            this->window->getSize().x - this->player->getBounds().width,
            this->player->getBounds().top);
    }

    // bottom bound
    if (this->player->getBounds().top + this->player->getBounds().height
        >= this->window->getSize().y)
    {
        this->player->setPosition(
            this->player->getBounds().left,
            this->window->getSize().y - this->player->getBounds().height);
    }
}

void Game::renderWorld()
{
    this->window->draw(this->worldBackground); // draw bg
}

void Game::render()
{
    this->window->clear(); // clear frame

    this->renderWorld();   // draw bg

    this->player->render(*this->window); // draw player

    for (auto* bullet : this->bullets)
        bullet->render(this->window);   // draw bullets

    for (auto* enemy : this->enemies)
        enemy->render(this->window);    // draw enemies

    this->renderGUI(); // draw gui

    if (this->player->getHp() <= 0)
        this->window->draw(this->gameOverText); // show game over

    this->window->display(); // swap buf
}
