#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include <Eigen/Dense>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <vector>

struct Ball {
  double mass;
  double radius;
  Eigen::Vector2d pos;
  Eigen::Vector2d vel;
};

int toScreenX(double x, double scale) { return static_cast<int>(x * scale); }

int toScreenY(double y, double scale) {
  return static_cast<int>(GetScreenHeight() - y * scale);
}

double randRange(double a, double b) {
  return a + (b - a) * (static_cast<double>(rand()) / RAND_MAX);
}

// Recording mode (BILLIARDS_DEMO=1): restitution follows a fixed timeline
// instead of the mouse, t in seconds since the first frame.
//   0-8 s 1.00, 8-13 s 1 -> 0, 13-21 s 0.00, 21-25 s 0 -> 1, then 1.00
float demoRestitution(double t) {
  auto smooth = [](double x) { return x * x * (3.0 - 2.0 * x); };
  if (t < 8.0)
    return 1.0f;
  if (t < 13.0)
    return static_cast<float>(1.0 - smooth((t - 8.0) / 5.0));
  if (t < 21.0)
    return 0.0f;
  if (t < 25.0)
    return static_cast<float>(smooth((t - 21.0) / 4.0));
  return 1.0f;
}
int main() {
  InitWindow(800, 600, "billiards 2d");
  SetTargetFPS(60);

  const double worldWidth = 20.0;
  const double scale = static_cast<double>(GetScreenWidth()) / worldWidth;
  const double worldHeight = GetScreenHeight() / scale;
  const double dt = 1.0 / 60.0;
  float e = 1.0f; // restitution, changed live by the slider (0 to 1)

  const char *demoEnv = std::getenv("BILLIARDS_DEMO");
  const bool demo = demoEnv && *demoEnv && std::strcmp(demoEnv, "0") != 0;
  if (demo) {
    GuiLock();    // the timeline drives the slider; the mouse can't
    HideCursor(); // and the pointer stays out of the recording
  }

  // slider UI: 20 px text (2x the default bitmap font, stays sharp), dark grey,
  // with the bar placed right after the measured label so nothing is clipped
  GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
  GuiSetStyle(DEFAULT, TEXT_SPACING, 2);
  GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(DARKGRAY));
  const char *label = "Restitution";
  const float labelWidth = MeasureTextEx(GuiGetFont(), label, 20, 2).x;
  const float pad = static_cast<float>(GuiGetStyle(SLIDER, TEXT_PADDING));
  const Rectangle slider = {16 + labelWidth + pad, 14, 260, 24};
  const Rectangle panel = {6, 6, slider.x + slider.width + pad + 60, 40};

  std::vector<Ball> Balls;
  srand(demo ? 42u : static_cast<unsigned>(time(nullptr)));

  for (int i = 0; i < 30; i++) {
    Ball b;
    b.radius = randRange(0.2, 0.5);
    b.mass = PI * b.radius * b.radius;
    b.pos << randRange(b.radius, worldWidth - b.radius),
        randRange(b.radius, worldHeight - b.radius);
    b.vel << randRange(-10.0, 10.0), randRange(-10.0, 10.0);
    Balls.push_back(b);
  }
  long frame = 0;
  while (!WindowShouldClose()) {
    if (demo)
      e = demoRestitution(static_cast<double>(frame) / 60.0);
    frame++;

    // move and walls
    for (Ball &ball : Balls) {
      ball.pos += ball.vel * dt;

      if (ball.pos.x() < ball.radius) {
        ball.pos.x() = ball.radius;
        ball.vel.x() = -ball.vel.x();
      }
      if (ball.pos.x() > worldWidth - ball.radius) {
        ball.pos.x() = worldWidth - ball.radius;
        ball.vel.x() = -ball.vel.x();
      }
      if (ball.pos.y() < ball.radius) {
        ball.pos.y() = ball.radius;
        ball.vel.y() = -ball.vel.y();
      }
      if (ball.pos.y() > worldHeight - ball.radius) {
        ball.pos.y() = worldHeight - ball.radius;
        ball.vel.y() = -ball.vel.y();
      }
    }

    // collisions
    for (int i = 0; i < static_cast<int>(Balls.size() - 1); i++) {
      for (int j = i + 1; j < static_cast<int>(Balls.size()); j++) {
        Ball &a = Balls[i];
        Ball &b = Balls[j];
        double d = (b.pos - a.pos).norm();
        if (d == 0 || d >= a.radius + b.radius)
          continue;

        Eigen::Vector2d dir = (b.pos - a.pos) / d;
        double overlap = b.radius + a.radius - d;
        a.pos -= dir * (overlap / 2);
        b.pos += dir * (overlap / 2);

        double v1 = a.vel.dot(dir);
        double v2 = b.vel.dot(dir);

        double newv1 = ((a.mass * v1 + b.mass * v2) - e * b.mass * (v1 - v2)) /
                       (a.mass + b.mass);
        double newv2 = ((a.mass * v1 + b.mass * v2) + e * a.mass * (v1 - v2)) /
                       (a.mass + b.mass);

        a.vel += dir * (newv1 - v1);
        b.vel += dir * (newv2 - v2);
      }
    }
    // draw only
    BeginDrawing();
    ClearBackground(RAYWHITE);
    for (const Ball &ball : Balls) {
      DrawCircle(toScreenX(ball.pos(0), scale), toScreenY(ball.pos(1), scale),
                 static_cast<float>(ball.radius * scale), RED);
    }
    // UI last, on a light panel, so balls never cover the label or value
    DrawRectangleRec(panel, Fade(RAYWHITE, 0.9f));
    DrawRectangleLinesEx(panel, 1, LIGHTGRAY);
    GuiSliderBar(slider, label, TextFormat("%.2f", e), &e, 0.0f, 1.0f);
    EndDrawing();
  }
  CloseWindow();
}
