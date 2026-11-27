#include "camera.hpp"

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