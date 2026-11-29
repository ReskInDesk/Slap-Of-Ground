#include "raylib.h"
#pragma once

class Menu
{
public:
    Menu();
    ~Menu();
    bool Update();
    void Draw() const;
  
private:
    Texture2D playButtonTexture;    
    Texture2D logoTexture;
    Rectangle logo;
    Rectangle playButton;
    float underlineProgress = 0.0f;
};