#include "menu.hpp"
#include "raylib.h"

bool Menu::Update()
{
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, playButton) &&

    IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return true;
    }
  
    return false;
}

void Menu::Draw() const
{
    DrawTexturePro(
        playButtonTexture,
        {0, 0, (float)playButtonTexture.width, (float)playButtonTexture.height},
        playButton,
        {0, 0},
        0.0f,
        WHITE
    );
}

Menu::Menu()
{
    playButtonTexture = LoadTexture("assets/ui/playButton.png");
    
}

Menu::~Menu()
{
    UnloadTexture(playButtonTexture);
}