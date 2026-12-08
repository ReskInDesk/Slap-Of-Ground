#include "join.hpp"

void Join::Load()
{
    joinGame = LoadTexture("assets/ui/joinGame.png");
    enterButton = LoadTexture("assets/ui/enterButton.jpg");

    inputBox = {
        (GetScreenWidth() - 300) / 2.0f,
        (GetScreenHeight() - 60) / 2.0f,
        300,
        60
    };

    enterButtonBox = {
        (GetScreenWidth() - enterButton.width) / 2.0f,
        (float)GetScreenHeight() - enterButton.height - 40,
        (float)enterButton.width,
        (float)enterButton.height
    };
}

bool Join::Update()
{
    bool mouseInside = CheckCollisionPointRec(
        GetMousePosition(), inputBox
    );

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        inputActive = mouseInside;
    }

    if (inputActive)
    {
        int key;

        while ((key = GetCharPressed()) > 0)
        {
            char character = (char)key;

            if (codeLength < 6)
            {
                roomCode[codeLength] = character;
                codeLength++;
                roomCode[codeLength] = '\0';
            }
        }

        if (IsKeyPressed(KEY_BACKSPACE) && codeLength > 0)
        {
            codeLength--;
            roomCode[codeLength] = '\0';
        }
    }

    bool buttonClicked =
        CheckCollisionPointRec(GetMousePosition(), enterButtonBox) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    if (buttonClicked && codeLength == 6)
    {
        return true;
    }

    return false;
}

void Join::Draw()
{
    DrawTexture(
        joinGame,
        (GetScreenWidth() - joinGame.width) / 2,
        35,
        WHITE
    );

    DrawRectangleRec(inputBox, DARKGRAY);

    DrawRectangleLinesEx(
        inputBox, 2, inputActive ? GREEN : WHITE
    );

    DrawText(
        roomCode,
        (int)inputBox.x + 15,
        (int)(inputBox.y + (inputBox.height - 30) / 2),
        30,
        WHITE
    );

    DrawTexture(
        enterButton,
        (int)enterButtonBox.x,
        (int)enterButtonBox.y,
        WHITE
    );
}

void Join::Unload()
{
    UnloadTexture(joinGame);
    UnloadTexture(enterButton);
}
