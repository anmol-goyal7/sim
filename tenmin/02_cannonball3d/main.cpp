#include "raylib.h"
#include <Eigen/Dense>

struct Ball {
  double radius;
  Eigen::Vector3d pos;
  Eigen::Vector3d vel;
};

Vector3 toRaylib(const Eigen::Vector3d &v) {
  return {static_cast<float>(v(0)), static_cast<float>(v(1)),
          static_cast<float>(v(2))};
}
int main() {
  InitWindow(800, 600, "cannonball 3d");
  SetTargetFPS(60);

  Camera3D camera = {};
  camera.position = {22.0f, 16.0f, 22.0f};
  camera.target = {0.0f, 2.0f, 0.0f};
  camera.up = {0.0f, 1.0f, 0.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;
  Ball redball;
  redball.radius = 0.5;
  redball.pos(0) = -8;
  redball.pos(1) = 0.5;
  redball.pos(2) = -8;
  redball.vel(2) = 5;
  redball.vel(0) = 9;
  redball.vel(1) = 11;

  const double dt = 1.0 / 60.0;
  const Eigen::Vector3d gravity(0.0, -10.0, 0.0);
  const double halfSize = 10.0;
  while (!WindowShouldClose()) {
    UpdateCamera(&camera, CAMERA_ORBITAL);

    redball.vel += gravity * dt;
    redball.pos += redball.vel * dt;

    if (redball.pos.x() > halfSize) {
      redball.pos.x() = halfSize;
      redball.vel.x() = -redball.vel.x();
    }
    if (redball.pos.x() < -halfSize) {
      redball.pos.x() = -halfSize;
      redball.vel.x() = -redball.vel.x();
    }

    if (redball.pos.y() < 0.0) {
      redball.pos.y() = 0.0;
      redball.vel.y() = -redball.vel.y();
    }

    if (redball.pos.z() > halfSize) {
      redball.pos.z() = halfSize;
      redball.vel.z() = -redball.vel.z();
    }
    if (redball.pos.z() < -halfSize) {
      redball.pos.z() = -halfSize;
      redball.vel.z() = -redball.vel.z();
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    BeginMode3D(camera);
    DrawGrid(20, 1.0f);
    DrawCubeWires({0.0f, 5.0f, 0.0f}, 20.0f, 10.0f, 20.0f, GRAY);
    DrawSphere(toRaylib(redball.pos), static_cast<float>(redball.radius), RED);
    EndMode3D();
    EndDrawing();
  }
  CloseWindow();
}
