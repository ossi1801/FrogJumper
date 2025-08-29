#include <cstdio>
#include <iterator>
#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
using namespace std;

const float GAME_WIDTH = 600;
const float GAME_HEIGHT = 400;

//------------------------------------------------------------------------------------
// Structs (local)
//------------------------------------------------------------------------------------
struct {
  Vector2 pos;
  Vector2 dim; // dimensions width,height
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
  Vector2 dim; // dimensions width,height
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
  InitWindow(GAME_WIDTH, GAME_HEIGHT, "Test app");
  SetWindowMonitor(0);
  SetExitKey(KEY_ESCAPE);
  SetTargetFPS(60);
  InitGame();
  while (!WindowShouldClose()) {
    // check_user_input();
    UpdateGame();
    Collisions();
  }
  return 0;
}
void init_player() {
  // Rectangle frameRec = {0, 0, player.dim.x / 3, player.dim.y};Vector2
  // position = { 350.0f, 280.0f };

  player.texture = LoadTexture("assets/player2.png");
  player.pos.x = GAME_WIDTH / 2;
  player.pos.y = GAME_HEIGHT / 2;
  player.rec = {0.0f, 0.0f, (float)player.texture.width / 6,
                (float)player.texture.height};
  player.currentFrame = 0;
  player.framesCounter = 0;
  player.framesSpeed = 12;
  // player.dim.x = 20;
  // player.dim.y = 20;
}
static obstacle cubes[10];
void init_obstacles() {
  for (int i = 0; i < std::size(cubes); i++) {
    cubes[i].pos.x = 0 + i * 10;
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
// Main loop runs on everyframe ?
void UpdateGame(void) {
  BeginDrawing();
  ClearBackground(BLACK);
  DrawCubes();
  DrawPlayer();
  DrawText("Hello world", 100, 100, 10, DARKGREEN);
  EndDrawing();
}
void check_user_input() {
  if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
    // player.pos.x -= player.velocity.;
  }
  if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
    // player.pos.x += player.speed;
  }
  if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
    // player.pos.y += player.speed;
  }
  if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
    // player.pos.y -= player.speed;
  }
}

void Collisions() {
  // TODO: use
  // CheckCollisionRecs(Rectangle rec1, Rectangle rec2)

  if (player.pos.x <= 0) {
    player.pos.x = 0;
  }
  if (player.pos.x >= GAME_WIDTH - player.dim.x) {
    player.pos.x = GAME_WIDTH - player.dim.x;
  }
  if (player.pos.y <= 0) {
    player.pos.y = 0;
  }
  if (player.pos.y >= GAME_HEIGHT - player.dim.y) {
    player.pos.y = GAME_HEIGHT - player.dim.y;
  }
}
