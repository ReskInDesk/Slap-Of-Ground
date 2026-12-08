#include "raylib.h"
#include "network/client.hpp"
#include "core/camera.hpp"
#include "core/game.hpp"
#include "controls/controls.hpp"
#include "menu/menu.hpp"

int main()
{
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
  
    int screenWidth = GetMonitorWidth(GetCurrentMonitor());
    int screenHeight = GetMonitorHeight(GetCurrentMonitor());
  
    InitWindow(screenWidth, screenHeight, "");

    SetWindowPosition(0, 0);
    SetTargetFPS(60);

    Model player = LoadModel("assets/player.glb"); 
    Model map = LoadModel("assets/arena-map.glb");

    Game game;
    game.Load();
    Controls controls;
    Client client;
    Menu menu;

    Vector3 playerPosition = {0, 1, 0};
    const float groundY = 1.0f;

    float velocityY = 0.0f;
    float gravity = 20.0f;
    float jumpForce = 8.0f;
    float moveSpeed = 5.0f;
    bool isGrounded = true;

    Camera3D camera = {0};
    camera.position = {12, 8, 12};
    camera.target = {0, 0, 0};
    camera.up = {0, 1, 0};
    camera.fovy = 60;
    camera.projection = CAMERA_PERSPECTIVE;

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

            // Movement
            Vector2 movement = controls.GetMovement();

            playerPosition.x += movement.x * moveSpeed * dt;
            playerPosition.z += movement.y * moveSpeed * dt;

            // Jump
            if (controls.IsJumpPressed())
            {
                if (isGrounded)
                {
                    velocityY = jumpForce;
                    isGrounded = false;
                }
            }

            // Gravity 
            velocityY -= gravity * dt;
            playerPosition.y += velocityY * dt;

            if (playerPosition.y <= groundY)
            {
                playerPosition.y = groundY;
                velocityY = 0;
                isGrounded = true;
            }

            client.SendPosition(playerPosition);

            // Attack test
            if (controls.IsAttackPressed())
            {
                TraceLog(LOG_INFO, "ATTACK PRESSED!");
            }

            BeginMode3D(camera);

            DrawModel(player, playerPosition, 1.0f, WHITE);
           
            for (const auto& remote : client.GetRemotePlayers())
            {
                DrawModel(player, remote.second, 1.0f, RED);
            }
          
            DrawModelEx(map, {0, 0, 0}, {0, 1, 0}, 45, {1, 1, 1}, WHITE);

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