#include "Map_2D.h"
#include "raylib.h"

namespace
{
  Map map = { 100, 100, 10, std::vector<int>(100 *100, 0)};
}

int GetTileData(int x, int y)
{
  return map.tileMap[y * map.width + x];
}

void SetTileData(int x, int y, int value)
{
  map.tileMap[y * map.width + x] = value;
}

const Map &GetMap()
{
  return map; 
}

void UpdateMap2D()
{
  
}

void RenderMap2D()
{
  for(int i = 0; i < map.tileMap.size(); i++)
  {
    int posX = (i % map.width) * map.titleSize;
    int posY = (i / map.width) * map.titleSize;

    Rectangle rec {(float)posX, (float)posY, (float)map.titleSize - 1, (float)map.titleSize -1};
    Color colour = (map.tileMap[i] == 0) ? BLUE : DARKGRAY;

    DrawRectangleRec(rec, colour);
  }
}