#include "TDGM/ApplicationLoop.h"
#include "raylib.h"
#include "Raycaster.h"
#include "Map_2D.h"
#include "Player.h"

namespace
{
  enum GameState
  {
    MAIN_MENU,
    RAYCASTER,
    MAP_2D,
    END_SCREEN
  };

  GameState gameState = MAP_2D;
}

void StartApp()
{
  SetTileData(0, 0, 1);
  SetTileData(9, 9, 1);
}

void UpdateApp()
{
  if(gameState == MAP_2D || gameState == RAYCASTER)
  {
    UpdateMap2D();
    UpdateRaycaster();
    UpdatePlayer();
  }
}

void RenderApp()
{
  if(gameState == MAP_2D)
  {
    RenderMap2D();
    RenderPlayer();
  }
  if(gameState == RAYCASTER)
  {
    RenderRaycaster();
    RenderPlayer();
  }
}

void RenderOutOfScaling()
{
}

void ShutdownApp()
{
}