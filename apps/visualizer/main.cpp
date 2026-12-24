#include "scenes/oscillator_scene.h"
#include "utils/fixed_timestep.h"
#include "utils/world_transform.h"

#include <raylib.h>

int main()
{
  using namespace visualizer;

  constexpr int screenWidth = 1280;
  constexpr int screenHeight = 800;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);

  InitWindow(screenWidth, screenHeight, "PhyZKL");

  SetTargetFPS(60);

  OscillatorScene scene;
  FixedTimestep clock;
  // clock.dt = 0.1; // Experimental timestep
  WorldTransform transform;

  transform.pixelsPerMeter = 150.0;

  bool paused = false;

  while (!WindowShouldClose()) {
    transform.origin = {static_cast<float>(GetScreenWidth()) * 0.5f,
                        static_cast<float>(GetScreenHeight()) * 0.5f};

    // Playback controls
    if (IsKeyPressed(KEY_SPACE)) paused = !paused;

    if (IsKeyPressed(KEY_R)) {
      scene.reset();
      clock.reset();
    } else if (paused) {
      if (IsKeyPressed(KEY_RIGHT)) scene.step(clock.dt);
    } else {
      clock.advance(GetFrameTime(), [&](double dt) { scene.step(dt); });
    }

    BeginDrawing();

    ClearBackground(Color{18, 20, 28, 255});

    DrawText("INTEGRATOR SHOWDOWN", 30, 25, 28, RAYWHITE);

    scene.drawWorld(transform);

    DrawFPS(GetScreenWidth() - 100, 25);

    DrawText("SPACE: Play/Pause    R: Reset    RIGHT: Single Step", 30,
             GetScreenHeight() - 40, 18, GRAY);

    if (paused) DrawText("PAUSED", 30, 65, 20, YELLOW);

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
