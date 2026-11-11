#include "raylib.h"

int main()
{
  InitWindow(720, 1600, "");
  SetWindowPosition(0, 0);
  
  SetTargetFPS(60);

  Model player = LoadModel("../assets/player.glb");
  Model map = LoadModel("../assets/arena-map.glb");

  Camera3D camera = {0};
  camera.position = {12, 8, 12};
  camera.target = {0, 0, 0};
  camera.up = {0, 1, 0};
  camera.fovy = 60;
  camera.projection = CAMERA_PERSPECTIVE;
  
  while (!WindowShouldClose())
    {
      BeginDrawing();
      ClearBackground(SKYBLUE);
      BeginMode3D(camera);
      
      DrawModel(player, {0, 4, 0}, 1.0f, WHITE);
      DrawModelEx(map, {0, 0, 0}, {0, 1, 0}, 45, {1, 1, 1}, WHITE);
      
      EndMode3D();
      EndDrawing();
    }

  UnloadModel(player);
  UnloadModel(map);
  
  CloseWindow();
  return 0;
}