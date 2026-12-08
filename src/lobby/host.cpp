#include "host.hpp"
#include <cstdlib>
#include <ctime>

void Host::Load()
{
    hostGame = LoadTexture("assets/ui/hostGame.png");
    hostButton = LoadTexture("assets/ui/host.png");

    std::srand((unsigned int)std::time(nulltpr));
}

bool Host::Draw()
{
    // Background
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    ClearBackground({15, 19, 32, 255});

    DrawCircleGradient(
        w / 2, h / 2,
        h * 0.65f,
        {48, 57, 85, 100},
        {15, 19, 32, 0}
    );

    DrawRectangleGradientV(
        0, h * 0.65f,
        w, h * 0.35f,
        {10, 13, 24, 0},
        {5, 7, 14, 180}
    );

    // Responsive title
    float drawWidth = w * 0.55f;
    float drawHeight = drawWidth *
        ((float)hostGame.height / hostGame.width);

    Rectangle source = {
        0, 0,
        (float)hostGame.width,
        (float)hostGame.height
    };

    Rectangle dest = {
        (w - drawWidth) / 2.0f,
        h * 0.04f,
        drawWidth,
        drawHeight
    };

    DrawTexturePro(hostGame, source, dest, {0, 0}, 0, WHITE);

    // Responsive button
    float buttonWidth = w * 0.28f;
    float buttonHeight = buttonWidth * 0.38f;

    Rectangle button = {
        (w - buttonWidth) / 2.0f,
        h * 0.80f,
        buttonWidth,
        buttonHeight
    };

    // Hover detection
    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, button);

    if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !hosting)
    {
        const char characters[] = "QWERTYUIOPASDFGHJKLZXCVBNM1234567890";

        for (int i = 0; i < 6; i++;)
        {
            roomCode[i] = characters[std::rand() % 36];
        }
      
        roomCode[6] = '\0';
        hosting = true;
        redirectTimer = 5.0f;
              
        return true;
    }

    // Outer border
    DrawRectangleRounded(
        button, 0.25f, 12,
        hovered ? GOLD : DARKGRAY
    );

    // Inner button
    Rectangle inner = {
        button.x + 5,
        button.y + 5,
        button.width - 10,
        button.height - 10
    };

    DrawRectangleRounded(
        inner, 0.25f, 12,
        hovered ? ORANGE : Color{40, 65, 100, 255}
    );

    // Host button image
    float imageWidth = inner.width * 0.75f;
    float imageHeight = imageWidth *
        ((float)hostButton.height / hostButton.width);

    Rectangle buttonSource = {
        0, 0,
        (float)hostButton.width,
        (float)hostButton.height
    };

    Rectangle buttonDest = {
        inner.x + (inner.width - imageWidth) / 2.0f,
        inner.y + (inner.height - imageHeight) / 2.0f,
        imageWidth,
        imageHeight
    };

    DrawTexturePro(
        hostButton,
        buttonSource,
        buttonDest,
        {0, 0},
        0,
        WHITE
    );

    if (hosting)
    {
        int fontSize = h * 0.08f;

        DrawText(
            roomCode,
            (w - MeasureText(roomCode, fontSize)) / 2,
            h * 0.45f,
            fontSize,
            GOLD
        );
    }

    if (hosting)
    {
        redirectTimer -= GetFrameTime()
        if (redirectTimer <= 0)
        {
            return true
        }
    }
    return false;
}

void Host::Unload()
{
    UnloadTexture(hostGame);
    UnloadTexture(hostButton);
}
