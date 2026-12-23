#include "raylib.h"
#include "game.hpp"
#include "../lobby/lobby.hpp"
#include "../lobby/host.hpp"

void Game::Load()
{
    lobby.Load();
    host.Load();
    join.Load();
}

void Game::Unload()
{
    lobby.Unload();
    host.Unload();
    join.Unload();
}

void Game::SetState(GameState newState)

{
    currentState = newState;
}

GameState Game::GetState() const
{
    return currentState;
}

void Game::Update()
{
    switch (currentState)
    {
        case GameState::MENU:
            break;
      
        case GameState::LOBBY:
        {
            int selection = lobby.Update();
            if (selection == 1)
            {
                SetState(GameState::HOST);
            }

            if (selection == 2)
            {
                SetState(GameState::JOIN);
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                SetState(GameState::MENU);
            }
            break;
        }

        case GameState::HOST:
            if (host.Update())
            {
                SetState(GameState::GAME);
            }
          
            if (IsKeyPressed(KEY_BACKSPACE))
            {    
                SetState(GameState::LOBBY);
            }
    break;

        case GameState::JOIN:
        {
            if (join.Update())
            {
                SetState(GameState::GAME);
            }
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                SetState(GameState::LOBBY);
            }
            break;
        }
      
        case GameState::GAME:
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                SetState(GameState::LOBBY);
            }
            break;
    }
}

void Game::Draw()
{
    switch (currentState)
    {
        case GameState::MENU:
            break;
      
        case GameState::LOBBY:
            lobby.Draw();
            break;

        case GameState::HOST:
            host.Draw();
            break;

        case GameState::JOIN:
            join.Draw();
            break;
      
        case GameState::GAME:
            break;
    }
}