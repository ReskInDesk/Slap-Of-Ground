#pragma once
#include "raylib.h"

class Host
{
public:
    void Load();
    bool Update();
    void Draw();
    void Unload();
    
private:
    Texture2D hostGame;
    Texture2D hostButton;
    bool hosting = false;
    float redirectTimer = 0.0f;
    char roomCode[7] = "";
};