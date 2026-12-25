#include "animation.hpp"
#include <cstring>

void Animation::Play(const char* name)
{
    for (int i = 0; i < animationCount; i++)
    {
        if (std::strcmp(animations[i].name, name) == 0)
        {
            if (currentAnimation != (int)i)
            {
                currentAnimation = (int)i;
                animationTime = 0.0f;
            }

            return;
        }
    }
}

void Animation::Update(float dt)
{
    if (currentAnimation < 0)
        return;

    animationTime += dt;

    int frame = (int)(animationTime * 30.0f);

    frame %= animations[currentAnimation].keyframeCount;

    UpdateModelAnimation(
        *model,
        animations[currentAnimation],
        frame
    );
}

void Animation::Load(Model& model)
{
    this->model = &model;

    animations = LoadModelAnimations(
        "assets/player.glb",
        &animationCount
    );

    TraceLog(LOG_INFO, "Loaded %d animations", animationCount);

    for (int i = 0; i < animationCount; i++)
    {
        TraceLog(LOG_INFO, "Animation %d: %s",
                 i, animations[i].name);
    }
}

void Animation::Unload()
{
    if (animations != nullptr)
    {
        UnloadModelAnimations(animations, animationCount);
        animations = nullptr;
        animationCount = 0;
    }

    currentAnimation = -1;
}
