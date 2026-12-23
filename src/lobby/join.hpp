#pragma once
#include "raylib.h"

class Join
{
public:
    void Load();
    bool Update();
    void Draw();
    void Unload();

private:
    int codeLength = 0;
    char roomCode[7] = "";

    bool inputActive = false;

    Rectangle inputBox;
    Rectangle enterButtonBox;
};
