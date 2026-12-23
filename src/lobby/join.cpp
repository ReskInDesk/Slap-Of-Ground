#include "join.hpp"

void Join::Load()
{
    inputBox = {
        (GetScreenWidth() - 300) / 2.0f,
        (GetScreenHeight() - 60) / 2.0f,
        300,
        60
    };

    float buttonWidth = 250;
    float buttonHeight = 65;

    enterButtonBox = {
        (GetScreenWidth() - buttonWidth) / 2.0f,
        (float)GetScreenHeight() - buttonHeight - 40,
        buttonWidth,
        buttonHeight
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
    ClearBackground({15, 19, 32, 255});

    const char* title = "JOIN ROOM";
    int titleSize = 42;

    DrawText(
        title,
        (GetScreenWidth() - MeasureText(title, titleSize)) / 2,
        35,
        titleSize,
        WHITE
    );

    const char* label = "ROOM CODE";

    DrawText(
        label,
        inputBox.x,
        inputBox.y - 35,
        20,
        LIGHTGRAY
    );

    DrawRectangleRounded(
        inputBox,
        0.18f,
        12,
        {25, 35, 55, 255}
    );

    DrawRectangleRoundedLinesEx(
        inputBox,
        0.18f,
        12,
        2,
        inputActive ? SKYBLUE : DARKGRAY
    );

    const char* displayText =
        codeLength == 0 ? "Enter 6-digit code" : roomCode;

    int textSize = 24;
    int textWidth = MeasureText(displayText, textSize);

    DrawText(
        displayText,
        inputBox.x + (inputBox.width - textWidth) / 2,
        inputBox.y + (inputBox.height - textSize) / 2,
        textSize,
        codeLength == 0 ? GRAY : WHITE
    );

    Vector2 mouse = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mouse, enterButtonBox);
    bool enabled = codeLength == 6;

    Color buttonColor = !enabled ? DARKGRAY :
                        hovered ? ORANGE : GOLD;

    DrawRectangleRounded(
        enterButtonBox,
        0.2f,
        12,
        buttonColor
    );

    const char* buttonText = "JOIN GAME";
    int fontSize = 26;

    DrawText(
        buttonText,
        enterButtonBox.x +
            (enterButtonBox.width - MeasureText(buttonText, fontSize)) / 2,
        enterButtonBox.y +
            (enterButtonBox.height - fontSize) / 2,
        fontSize,
        enabled ? WHITE : LIGHTGRAY
    );
}

void Join::Unload()
{
  
}
