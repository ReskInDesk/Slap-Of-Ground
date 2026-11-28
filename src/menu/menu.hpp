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
    Rectangle playButton = {300, 400, 200, 60};
};