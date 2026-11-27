#include "controls.hpp"
#include "raymath.h"

void Controls::Update()
{
    movement = { 0, 0 };

    if (IsKeyDown(KEY_W)) movement.y -= 1;
    if (IsKeyDown(KEY_S)) movement.y += 1;
    if (IsKeyDown(KEY_A)) movement.x -= 1;
    if (IsKeyDown(KEY_D)) movement.x += 1;

    if (Vector2Length(movement) > 1.0f)
        movement = Vector2Normalize(movement);

    jumpPressed = IsKeyPressed(KEY_SPACE);
    attackPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

Vector2 Controls::GetMovement() const
{
    return movement;
}

bool Controls::IsJumpPressed() const
{
    return jumpPressed;
}

bool Controls::IsAttackPressed() const
{
    return attackPressed;
}
