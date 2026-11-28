#pragma once

enum class GameState
{
    MENU,
    LOBBY,
    GAME
};

class Game
{
public:
    void SetState(GameState newState);
    GameState GetState() const;
    void Update();
    void Draw() const;
  
private:
    GameState currentState = GameState::MENU;
    
};
