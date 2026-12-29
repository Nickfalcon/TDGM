#pragma once

#include "raylib.h"

namespace tdgm::gui
{
  void BeginFrame();
  
  bool ButtonPro(const char* nameID, Rectangle rec, Color mainColour, Color hotColour, Color activeColour, float sizeChange, Color textColour, int textSize, const char* buttonText);
  bool Button(const char* nameID, Rectangle rec, Color colour, float sizeChange, float colourChange, Color textColour, int textSize, const char* buttonText);
  bool ButtonLight(const char* nameID, Rectangle rec, Color colour, Color textColour, const char* buttonText);
}