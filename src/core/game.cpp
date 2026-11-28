#include "raylib.h"
#include "game.hpp"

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
            if (IsKeyPressed(KEY_ENTER))
            {
                SetState(GameState::GAME);
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                SetState(GameState::MENU);
            }
            break;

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