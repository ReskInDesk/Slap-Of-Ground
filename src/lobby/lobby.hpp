#pragma once
#include "raylib.h"

class Lobby
{
public:
    void Load();
    int Update();
    void Draw();
    void Unload();
  
private:
    Texture2d hostButton;
    Texture2d joinButton;
};