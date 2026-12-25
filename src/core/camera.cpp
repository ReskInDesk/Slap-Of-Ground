#include "camera.hpp"
#include <cmath>

void AdaptCamera(Camera3D &camera)
{
    float width = (float)GetScreenWidth();
    float height = (float)GetScreenHeight();

    float aspectRatio = width / height;

    if (aspectRatio < 1.0f)
    {
        camera.fovy = 45.0f + (1.0f - aspectRatio) * 20.0f;
    }
    else
    {
        camera.fovy = 45.0f;
    }
}

void InitThirdPersonCamera(Camera3D& camera, Vector3 playerPosition)
{
    camera.position = {
        playerPosition.x,
        playerPosition.y + 3.0f,
        playerPosition.z + 7.0f
    };

    camera.target = {
        playerPosition.x,
        playerPosition.y + 1.2f,
        playerPosition.z
    };

    camera.up = {0, 1, 0};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void UpdateThirdPersonCamera(Camera3D& camera, Vector3 playerPosition, float dt)
{
    Vector3 desiredPosition = {
        playerPosition.x,
        playerPosition.y + 3.0f,
        playerPosition.z - 7.0f
    };

    Vector3 desiredTarget = {
        playerPosition.x,
        playerPosition.y + 1.2f,
        playerPosition.z
    };

    float followSpeed = 8.0f;
    float t = followSpeed * dt;

    if (t > 1.0f)
        t = 1.0f;

    camera.position.x += (desiredPosition.x - camera.position.x) * t;
    camera.position.y += (desiredPosition.y - camera.position.y) * t;
    camera.position.z += (desiredPosition.z - camera.position.z) * t;

    camera.target.x += (desiredTarget.x - camera.target.x) * t;
    camera.target.y += (desiredTarget.y - camera.target.y) * t;
    camera.target.z += (desiredTarget.z - camera.target.z) * t;
}

static float cameraYaw = 0.0f;
static float cameraPitch = 15.0f;
static float cameraDistance = 7.0f;

void UpdateCameraRotation(Camera3D& camera, Vector3 playerPosition, float& playerRotation, float dt)
{
    Vector2 mouseDelta = GetMouseDelta();

    cameraYaw += mouseDelta.x * 0.15f;

    playerRotation = cameraYaw;
  
    cameraPitch -= mouseDelta.y * 0.15f;

    if (cameraPitch > 60.0f)
    {
        cameraPitch = 60.0f;
    }

    if (cameraPitch < -20.0f)
    {
        cameraPitch = -20.0f;
    }

    float yaw = cameraYaw * DEG2RAD;
    float pitch = cameraPitch * DEG2RAD;

    Vector3 offset = {
        sinf(yaw) * cosf(pitch) * cameraDistance,
        sinf(pitch) * cameraDistance,
        -cosf(yaw) * cosf(pitch) * cameraDistance
    };

    camera.position = {
        playerPosition.x + offset.x,
        playerPosition.y + offset.y + 1.2f,
        playerPosition.z + offset.z
    };

    camera.target =  {
        playerPosition.x,
        playerPosition.y + 1.2f,
        playerPosition.z
    };
}