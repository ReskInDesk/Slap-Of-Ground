#include "lobby.hpp"

void Lobby::Load()
{
    hostButton = LoadTexture("assets/ui/hostGame.png");
    joinButton = LoadTexture("assets/ui/joinGame.png");
}

int Lobby::Update()
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();

    float buttonWidth = w * 0.32f;
    float buttonHeight = buttonWidth * 0.38f;

    Rectangle hostRect = {
        (w - buttonWidth) / 2.0f,
        h * 0.40f,
        buttonWidth,
        buttonHeight
    };

    Rectangle joinRect = {
        (w - buttonWidth) / 2.0f,
        h * 0.62f,
        buttonWidth,
        buttonHeight
    };

    Vector2 mouse = GetMousePosition();

    bool hostHover = CheckCollisionPointRec(mouse, hostRect);
    bool joinHover = CheckCollisionPointRec(mouse, joinRect);

    if (hostHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return 1;
    }

    if (joinHover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return 2;
    }

    return 0;
}

void Lobby::Draw()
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

    float buttonWidth = w * 0.32f;
    float buttonHeight = buttonWidth * 0.38f;

    Rectangle hostRect = {
        (w - buttonWidth) / 2.0f,
        h * 0.40f,
        buttonWidth,
        buttonHeight
    };
    hostRect.y -= 10;

    Rectangle joinRect = {
        (w - buttonWidth) / 2.0f,
        h * 0.62f,
        buttonWidth,
        buttonHeight
    };

    Vector2 mouse = GetMousePosition();

    bool hostHover = CheckCollisionPointRec(mouse, hostRect);
    bool joinHover = CheckCollisionPointRec(mouse, joinRect);

    DrawRectangleRounded(
        hostRect, 0.25f, 12,
        hostHover ? GOLD : DARKGRAY
    );

    DrawRectangleRounded(
        {hostRect.x + 5, hostRect.y + 5,
         hostRect.width - 10, hostRect.height - 10},
        0.25f, 12,
        hostHover ? ORANGE : Color{40, 65, 100, 255}
    );

    DrawRectangleRounded(
        joinRect, 0.25f, 12,
        joinHover ? GOLD : DARKGRAY
    );

    DrawRectangleRounded(
        {joinRect.x + 5, joinRect.y + 5,
         joinRect.width - 10, joinRect.height - 10},
        0.25f, 12,
        joinHover ? ORANGE : Color{40, 65, 100, 255}
    );

    // Host button Imagge
    DrawTexturePro(
        hostButton,
        {0, 0, (float)hostButton.width, (float)hostButton.height},
        {hostRect.x + 10, hostRect.y + 10,
         hostRect.width - 20, hostRect.height - 20},
        {0, 0}, 0, WHITE
    );

    // Join button Imagge
    DrawTexturePro(
        joinButton,
        {0, 0, (float)joinButton.width, (float)joinButton.height},
        {joinRect.x + 10, joinRect.y + 10,
         joinRect.width - 20, joinRect.height - 20},
        {0, 0}, 0, WHITE
    );
}

void Lobby::Unload()
{
    UnloadTexture(hostButton);
    UnloadTexture(joinButton);
}