#pragma once

#include <vector>

struct Map
{
  int width = 0;
  int height = 0;
  int titleSize = 0;

  std::vector<int> tileMap;
};

int GetTileData(int x, int y);
void SetTileData(int x, int y, int value);

const Map& GetMap();

void UpdateMap2D();
void RenderMap2D();