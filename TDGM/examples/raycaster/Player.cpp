#include "Player.h"

namespace
{
  Player player = {{20, 20}, 0};
}

const Player &GetPlayer()
{
  return player;
}

void UpdatePlayer()
{
  if (IsKeyDown(KEY_W))
  {
    player.position.y -= 4 * GetFrameTime() * 1000;
  }
  if (IsKeyDown(KEY_S))
  {
    player.position.y += 4 * GetFrameTime() * 1000;
  }
  if (IsKeyDown(KEY_A))
  {
    player.position.y -= 4 * GetFrameTime() * 1000;
  }
  if (IsKeyDown(KEY_D))
  {
    player.position.y += 4 * GetFrameTime() * 1000;
  }
}

void RenderPlayer()
{
  DrawRectangle(player.position.x, player.position.y, 20, 20, YELLOW);
}
