#include "TDGM/GUI.h"
#include "TDGM/DisplayScaling.h"
#include "TDGM/Log.h"

#include <cstddef>
#include <string_view>
#include <functional>
#include <string>
#include <format>

namespace tdgm::gui
{
  namespace
  {
    size_t hotID = 0; // The button the mouse is over, decided previous frame
    size_t nextHotID = 0; // The button the mouse is over, worked out current frame
    size_t activeID = 0; // The button you pressed on and haven't released yet

    bool ButtonBehaviour(std::size_t id, bool hovered)
    {
      bool clicked = false;

      if (hovered)
      {
        nextHotID = id;
      }

      if (id == activeID)
      {
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
          clicked = hovered && id == hotID;
          activeID = 0;
        }
      }
      else if(hovered && id == hotID && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      {
        activeID = id;
      }

      return clicked;
    }
  }

  void BeginFrame()
  {
    hotID = nextHotID;
    nextHotID = 0;

    if(!IsMouseButtonDown(MOUSE_LEFT_BUTTON) && !IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
    {
      activeID = 0;
    }
  }

  bool ButtonPro(const char *nameID, Rectangle rec, Color mainColour, Color hotColour, Color activeColour, float sizeChange, Color textColour, int textSize, const char *buttonText)
  {
    size_t id = std::hash<std::string_view>{}(nameID);
    
    bool hovered = CheckCollisionPointRec(tdgm::display::GetScaledMousePosition(), rec);
    bool clicked = ButtonBehaviour(id, hovered);

    Color colour = mainColour;
    if (id == activeID)
    {
      colour = activeColour;

      rec.width -= sizeChange;
      rec.height -= sizeChange;
      rec.x += sizeChange / 2;
      rec.y += sizeChange /2;

      textSize -= (int)(sizeChange / 2); // devided by 2 to make the size change of the text more suttle
    }
    else if (id == hotID)
    {
      colour = hotColour;
    }
    
    DrawRectangleRec(rec, colour);
    DrawText(buttonText, (int)((rec.width - MeasureText(buttonText, textSize)) / 2 + rec.x), (int)((rec.height - textSize) / 2 + rec.y), textSize, textColour);

    if (clicked)
    {
      tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("Button pressed, NameID: {}, text: {}", nameID, buttonText));
    }

    return clicked;
  }
  bool Button(const char *nameID, Rectangle rec, Color colour, float sizeChange, float colourChange, Color textColour, int textSize, const char *buttonText)
  {
    Color hotColour = ColorBrightness(colour, colourChange);
    Color activeColour = ColorBrightness(colour, colourChange * 1.5);

    return ButtonPro(nameID, rec, colour, hotColour, activeColour, sizeChange, textColour, textSize, buttonText);
  }
  bool ButtonLight(const char *nameID, Rectangle rec, Color colour, Color textColour, const char *buttonText)
  {
    int textSize = (int)(rec.height * 0.1f);

    return Button(nameID, rec, colour, 4.0f, 0.1, textColour, textSize, buttonText);
  }
}