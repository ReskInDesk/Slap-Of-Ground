#include "host.hpp"
#include <cstdlib>
#include <ctime>

void Host::Load()
{
    hostGame = LoadTexture("assets/ui/hostGame.png");
    hostButton = LoadTexture("assets/ui/hostButton.png");

    std::srand((unsigned int)std::time(nullptr));
}

bool Host::Update()
{
    if (!hosting)
    {
        int w = GetScreenWidth();
        int h = GetScreenHeight();

        float buttonWidth = w * 0.28f;
        float buttonHeight = buttonWidth * 0.38f;

        Rectangle button = {
            (w - buttonWidth) / 2.0f,
            h * 0.80f,
            buttonWidth,
            buttonHeight
        };

        Vector2 mouse = GetMousePosition();
        bool hovered = CheckCollisionPointRec(mouse, button);

        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            const char characters[] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

            for (int i = 0; i < 6; i++)
                roomCode[i] = characters[std::rand() % 36];

            roomCode[6] = '\0';

            hosting = true;
            redirectTimer = 5.0f;
        }
    }

    if (hosting)
    {
        redirectTimer -= GetFrameTime();

        if (redirectTimer <= 0.0f)
            return true;
    }

    return false;
}

void Host::Draw()
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    ClearBackground({15, 19, 32, 255});

    DrawCircleGradient(
        {(float)(w / 2.0f), (float)(h / 2.0f)},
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

    // Title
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

    // Host button (hidden after hosting starts)
    if (!hosting)
    {
        float buttonWidth = w * 0.28f;
        float buttonHeight = buttonWidth * 0.38f;

        Rectangle button = {
            (w - buttonWidth) / 2.0f,
            h * 0.80f,
            buttonWidth,
            buttonHeight
        };

        Vector2 mouse = GetMousePosition();
        bool hovered = CheckCollisionPointRec(mouse, button);

        DrawRectangleRounded(
            button, 0.25f, 12,
            hovered ? GOLD : DARKGRAY
        );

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
    }

    // Room code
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
}

void Host::Unload()
{
    UnloadTexture(hostGame);
    UnloadTexture(hostButton);
}
