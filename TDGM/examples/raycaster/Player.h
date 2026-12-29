#pragma once

#include "raylib.h"

struct Player
{
  Vector2 position = {0, 0};
  float direction = 0;
};

const Player& GetPlayer();
void UpdatePlayer();
void RenderPlayer();