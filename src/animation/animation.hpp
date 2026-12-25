#pragma once
#include "raylib.h"

class Animation
{
public:
    void Load(Model& model);
    void Update(float dt);
    void Unload();
    void Play(const char* name);
private:
    ModelAnimation* animations = nullptr;
    int animationCount = 0;
   
    int currentAnimation = -1;
    float animationTime = 0.0f;
    Model* model = nullptr;
};