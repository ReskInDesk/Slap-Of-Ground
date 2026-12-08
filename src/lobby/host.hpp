#pragma once
#include "raylib.h"

class Host
{
public:
    void Load();
    bool Draw();
    void Unload();
    
private:
    Texture2d hostGame;
    Texture2d hostButton;
    bool hosting = false;
    float redirectTimer = 0.0f;
    char roomCode[7] = "";
}