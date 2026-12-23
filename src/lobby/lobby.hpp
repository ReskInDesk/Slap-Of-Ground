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
    Texture2D hostButton;
    Texture2D joinButton;
};