#include "menu.hpp"
#include "raylib.h"
#include "raymath.h"

bool Menu::Update()
{
    Vector2 mouse = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mouse, playButton);

    if (isHovered)
    {
        underlineProgress += 4.0f * GetFrameTime();
    }
    else 
    {
        underlineProgress -= 4.0f * GetFrameTime();
    }

    underlineProgress = Clamp(underlineProgress, 0.0f, 1.0f);
  
    if (isHovered &&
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

    DrawTexturePro(
        logoTexture,
        {0, 0, (float)logoTexture.width, (float)logoTexture.height},
        logo,
        {0, 0},
        0.0f,
        WHITE
    );

    DrawRectangle(
        playButton.x,
        playButton.y + playButton.height + 5,
        playButton.width * underlineProgress,
        4,
        WHITE
    );
}

Menu::Menu()
{
    playButtonTexture = LoadTexture("assets/ui/playButton.png");
    playButton = {
        GetScreenWidth() / 2.0f - 150,
        GetScreenHeight() / 2.0f - 50,
        300,
        100
    };

    logoTexture = LoadTexture("assets/ui/logo.png");
    float logoWidth = 500.0f;
    float logoHeight = logoWidth * logoTexture.height / logoTexture.width;

    logo = {
        GetScreenWidth() / 2.0f - logoWidth / 2.0f,
        playButton.y - logoHeight - 30,
        logoWidth,
        logoHeight
};

}

Menu::~Menu()
{
    UnloadTexture(playButtonTexture);
    UnloadTexture(logoTexture);
}