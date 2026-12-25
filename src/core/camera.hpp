#pragma once

#include "raylib.h"

void AdaptCamera(Camera3D &camera);

void InitThirdPersonCamera(Camera3D& camera, Vector3 playerPosition);

void UpdateThirdPersonCamera(Camera3D& camera, Vector3 playerPosition, float dt);

void UpdateCameraRotation(Camera3D& camera, Vector3 playerPosition, float& playerRotation, float dt);