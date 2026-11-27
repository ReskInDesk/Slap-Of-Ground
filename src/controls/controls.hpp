#pragma once
#include "raylib.h"

class Controls
{
public:
    void Update();

    Vector2 GetMovement() const;
    bool IsJumpPressed() const;
    bool IsAttackPressed() const;

private:
    Vector2 movement = {};
    bool jumpPressed = false;
    bool attackPressed = false;
};
