#include "raylib.h"
#include "game.hpp"
#include "lobby.hpp"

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
            int selection = lobby.Draw();
            if (selection == 1)
            {
                SetState(GameState::HOST)
            }

            if (selection == 2)
            {
                SetState(GameState::JOIN)
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                SetState(GameState::MENH)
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

void Game::Draw() const
{
    switch (currentState)
    {
        case GameState::MENU:
            break;
      
        case GameState::LOBBY:
            DrawText("Multiplayer LOBBY press enter to start", 100,100,40, WHITE);
            break;
      
        case GameState::GAME:
            break;
    }
}