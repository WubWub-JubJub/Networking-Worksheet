
#include "Game.h"
#include "Tile.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init(); 

    host_text.initialiseText("Host");
    host_text.getText()->setPosition(
        sf::Vector2f(window.getSize().x * 0.85 - host_text.getText()->getGlobalBounds().size.x * 0.85,
            window.getSize().y * 0.2 - host_text.getText()->getGlobalBounds().size.y * 0.2));

    join_text.initialiseText("Join");
    join_text.getText()->setPosition(sf::Vector2f(window.getSize().x * 0.85 - join_text.getText()->getGlobalBounds().size.x * 0.85, window.getSize().y * 0.4 - join_text.getText()->getGlobalBounds().size.y * 0.4));
    

    return true;
}

void Game::update(float dt)
{
    std::vector<Move> moves = board->update();
    if (!moves.empty())
    {
        if (server != nullptr)
        {
            sf::Packet packet = server->packData("", moves.back().origin, moves.back().destination);
            server->input(packet);
        }
        else if (client != nullptr)
        {
            sf::Packet packet = client->packData("", moves.back().origin, moves.back().destination);
            client->input(packet);
        }
    }
}

void Game::render()
{
     
    switch (state)
    {
        case MENU:
        {
            board->render();
            window.draw(*host_text.getText());
            window.draw(*join_text.getText());
            break;
        } 
        case GAMEPLAY:
        {
            board->render();
        }
       

    }
   
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
    board->mouseButtonPressed(event,player);  
    switch(state)
    {
        case GameState::MENU:
        {
            if (host_text.getText()->getGlobalBounds().contains(sf::Vector2f(event->position)))
            {
                state = GAMEPLAY;
                std::cout << "creating server" << std::endl;
                server = std::make_unique<Server>(board);
                server->init();
                server->run();
                player = 0;
            }
            else if (join_text.getText()->getGlobalBounds().contains(sf::Vector2f(event->position)))
            {
                state = GAMEPLAY;
                std::cout << "Attempting to connect to Seerver" << std::endl;
                client = std::make_unique<Client>(board);
                client->connect();
                client->run();
                player = 1;
            }
                
     
            break;
        }
    }
   
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event); 
    
  
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




