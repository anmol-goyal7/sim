#include "raylib.h"
#include <Eigen/Dense>

struct Ball {
  double radius;
  Eigen::Vector2d pos;
  Eigen::Vector2d vel;
};

int toScreenX(double x, double scale) { return static_cast<int>(x * scale); }

int toScreenY(double y, double scale) {
  return static_cast<int>(GetScreenHeight() - y * scale);
}

int main() {
  InitWindow(800, 600, "cannonball");
  SetTargetFPS(60);

  Ball redball;
  redball.radius = 0.2;
  redball.pos(0) = 5;
  redball.pos(1) = 5;
  redball.vel(0) = 10;
  redball.vel(1) = 10;
  const double worldWidth = 20.0;
  const double scale = static_cast<double>(GetScreenWidth()) / worldWidth;
  const double dt = 1.0 / 60.0;
  const Eigen::Vector2d gravity(0.0, -10.0);

  while (!WindowShouldClose()) {
    redball.vel += gravity * dt;
    redball.pos += redball.vel * dt;

    if (redball.pos.x() < 0.0) {
      redball.pos.x() = 0.0;
      redball.vel.x() = -redball.vel.x();
    }
    if (redball.pos.x() > worldWidth) {
      redball.pos.x() = worldWidth;
      redball.vel.x() = -redball.vel.x();
    }
    if (redball.pos.y() < 0.0) {
      redball.pos.y() = 0.0;
      redball.vel.y() = -redball.vel.y();
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawCircle(toScreenX(redball.pos(0), scale),
               toScreenY(redball.pos(1), scale),
               static_cast<float>(redball.radius * scale), RED);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
