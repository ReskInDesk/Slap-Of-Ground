#pragma once
#include "raylib.h"

constexpr float WORLD_STEP_UP = 0.85f;
constexpr float WORLD_FALL_Y = -26.0f;

// Highest walkable surface at (x, z) whose top is at or below maxTop.
float WorldSupportAt(float x, float z, float maxTop);

// Moves the player with map collision, gravity, jumping, jump pads and respawn.
void WorldUpdatePlayer(Vector3 &pos, float &velocityY, bool &isGrounded,
                       Vector2 movement, float moveSpeed, float gravity,
                       float jumpForce, bool jumpPressed, float dt);
