#pragma once

enum class GameState
{
    MENU,
    LOBBY,
    HOST,
    JOIN,
    GAME
};

class Game
{
public:
    void SetState(GameState newState);
    GameState GetState() const;
    void Update();
    void Draw();
    void Load();
    void Unload();
  
private:
    GameState currentState = GameState::MENU;
    Lobby lobby;
    Host host;
};
