#include "raylib.h"
#include "network/client.hpp"
#include "core/camera.hpp"
#include "core/game.hpp"
#include "controls/controls.hpp"
#include "world/world.hpp"
#include <cstring>
#include "menu/menu.hpp"

int main()
{
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
  
    int screenWidth = GetMonitorWidth(GetCurrentMonitor());
    int screenHeight = GetMonitorHeight(GetCurrentMonitor());
  
    InitWindow(screenWidth, screenHeight, "");

    SetWindowPosition(0, 0);
    SetTargetFPS(60);

    Model map = LoadModel("assets/slaparena-map.glb");
    Model player = LoadModel("assets/player.glb");

    Game game;
    game.Load();
    Controls controls;
    Client client;
    Menu menu;

    Vector3 playerPosition = {0, 0, 6};

    float playerRotation = 0.0f;
   
    float velocityY = 0.0f;
    float gravity = 20.0f;
    float jumpForce = 8.0f;
    float moveSpeed = 5.0f;
    bool isGrounded = true;

    int idleAnim = -1;
    for (int i = 0; i < player.animCount; i++)
    {
        if (std::strcmp(player.anims[i].name, "Man_Idle") == 0)
        {
            idleAnim = i;
            break;
        }
    }
    float animTime = 0.0f;
    const float playerScale = 0.38f;

    Camera3D camera = {0};
    InitThirdPersonCamera(camera, playerPosition);

    client.Start();
    client.Connect();
  
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        client.Update();
      
        AdaptCamera(camera);

        game.Update();
        if (game.GetState() == GameState::MENU)
        {   
            if (menu.Update())
            {
                game.SetState(GameState::LOBBY);
            }
        }

        BeginDrawing(); 

        switch (game.GetState())
        {
            case GameState::MENU:
            DrawRectangleGradientV(
                0, 0,
                GetScreenWidth(),
                GetScreenHeight(),
                {35, 12, 16, 255},
                {12, 12, 16, 255}
            );
            break;

            case GameState::LOBBY:
            ClearBackground({20, 20, 24, 255});
            break;

            case GameState::GAME:
            ClearBackground(SKYBLUE);
            break;
        }
      
        if (game.GetState() == GameState::MENU)
        {
            menu.Draw();
        }
        else
        {
            game.Draw();
        }

        if (game.GetState() == GameState::GAME)
        {
            controls.Update();
          
            DisableCursor();

            // Movement, collision, gravity, jumping, jump pads and falling off the map
            WorldUpdatePlayer(playerPosition, velocityY, isGrounded,
                              controls.GetMovement(), moveSpeed, gravity,
                              jumpForce, controls.IsJumpPressed(), dt);

            UpdateCameraRotation(camera, playerPosition, playerRotation, dt); 
 
            if (idleAnim >= 0 && player.anims[idleAnim].frameCount > 0)
            {
                animTime += dt;
                int frame = (int)(animTime * 30.0f) % player.anims[idleAnim].frameCount;
                UpdateModelAnimation(player, player.anims[idleAnim], frame);
            }

            client.SendPosition(playerPosition);

            // Attack test
            if (controls.IsAttackPressed())
            {
                TraceLog(LOG_INFO, "ATTACK PRESSED!");
            }

            BeginMode3D(camera);

            DrawModelEx(
                player,
                playerPosition,
                {0, 1, 0},
                playerRotation,
                {playerScale, playerScale, playerScale},
                WHITE
            );
           
            for (const auto& remote : client.GetRemotePlayers())
            {
                DrawModel(player, remote.second, playerScale, RED);
            }
          
            DrawModel(map, {0, 0, 0}, 1.0f, WHITE);

            EndMode3D();
        }

        EndDrawing();
    }
  
    UnloadModel(player);  
    UnloadModel(map);
    game.Unload();
  
    CloseWindow();

    return 0;
}