#include <cstdio>
#include <iterator>
#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
using namespace std;

const float GAME_WIDTH = 600;
const float GAME_HEIGHT = 400;
const float G_ACCEL = 9.81f;

//------------------------------------------------------------------------------------
// Structs (local)
//------------------------------------------------------------------------------------
struct {
  Vector2 pos;
  Vector2 size; // dimensions width,height
  Vector2 velocity;
  Texture2D texture;
  Rectangle rec;
  int currentFrame;
  int framesCounter;
  int framesSpeed;

  // Color ?
} player;
struct obstacle {
  Vector2 pos;
  Vector2 size; // dimensions width,height
  Vector2 velocity;
  Texture2D texture;
  // Color ?
};
///------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------
// Module Functions Declaration (local)
//------------------------------------------------------------------------------------
static void InitGame(void);        // Initialize game
static void UpdateGame(void);      // Update game (one frame)
static void DrawGame(void);        // Draw game (one frame)
static void UnloadGame(void);      // Unload game
static void UpdateDrawFrame(void); // Update and Draw (one frame)
static void Collisions(void);
//------------------------------------------------------------------------------------
int main(int argc, char *argv[]) {
  printf("Program running");
  InitWindow(GAME_WIDTH, GAME_HEIGHT, "Frog jumper");
  SetWindowMonitor(0);
  SetExitKey(KEY_ESCAPE);
  SetTargetFPS(60);
  InitGame();
  while (!WindowShouldClose()) {
    UpdateGame();
  }
  return 0;
}
void init_player() {
  player.texture = LoadTexture("assets/player2.png");
  player.pos.x = 60;
  player.pos.y = GAME_HEIGHT - player.texture.height; // Bottom of the screen
  player.size.x = 20;
  player.size.y = player.texture.height;
  player.rec = {
      0.0f, 0.0f, -(float)player.texture.width / 6,
      (float)player.texture
          .height}; // Use negative .width to flip texture quick dirty ;)
  player.currentFrame = 0;
  player.framesCounter = 0;
  player.framesSpeed = 12;
}
static obstacle cubes[10];
void init_obstacles() {
  for (int i = 0; i < std::size(cubes); i++) {
    cubes[i].pos.x = (cubes[i].size.x * 2 + i) * 40;
    cubes[i].pos.y = GAME_HEIGHT - 20;
  }
}
void InitGame() {
  init_player();
  init_obstacles();
}
void DrawCubes() {
  for (int i = 0; i < std::size(cubes); i++) {
    DrawRectangle(cubes[i].pos.x, cubes[i].pos.y, 20, 20, GRAY);
  }
}
void DrawPlayer() {
  // Update player sprite
  player.framesCounter++;
  if (player.framesCounter >= (60 / player.framesSpeed)) {
    player.framesCounter = 0;
    player.currentFrame++;
    if (player.currentFrame > 2)
      player.currentFrame = 0;
    player.rec.x = (float)player.currentFrame * (float)player.texture.width / 7;
  }

  DrawTextureRec(player.texture, player.rec, player.pos, WHITE);
}
void UserInput() {
  if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
  }
  if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
    player.velocity.y = -20;
  } else {
    player.velocity.y = 0;
  }
}

void Collisions() {
  // Physics
  player.pos.x += player.velocity.x;
  player.pos.y += player.velocity.y; // how do you append vectors xD
  // if (GAME_HEIGHT - player.size.y > player.pos.y)
  player.pos.y += G_ACCEL;

  // Map constraint
  if (player.pos.y <= 0) { // top border
    player.pos.y = 0;
  }
  if (player.pos.y >= GAME_HEIGHT - player.size.y) { // Bottom border
    player.pos.y = GAME_HEIGHT - player.size.y;
  } // Constraint End
}
// Main loop runs on everyframe ?
void UpdateGame(void) {
  // Draw
  BeginDrawing();
  ClearBackground(BLACK);
  DrawCubes();
  DrawPlayer();
  DrawText("Hello world", 100, 100, 10, DARKGREEN);
  EndDrawing();
  // User input and physics
  Collisions();
  UserInput();
}
