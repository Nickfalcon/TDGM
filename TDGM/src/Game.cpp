#include "TDGM/ApplicationLoop.h"
#include "TDGM/Application.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"
#include "rlImGui.h"
#include "imgui.h"
#include "TDGM/GUI.h"

static void DrawSettingsWindow() // Another test function, can be removed
{
  ImGui::Begin("TDGM Settings");

  static int windowSize[2] = {GetScreenWidth(), GetScreenHeight()};
  if (IsWindowResized())
  {
    windowSize[0] = GetScreenWidth();
    windowSize[1] = GetScreenHeight();
  }

  ImGui::InputInt2("Window size", windowSize);
  if (ImGui::Button("Apply window size") && windowSize[0] > 0 && windowSize[1] > 0)
  {
    SetWindowSize(windowSize[0], windowSize[1]);
  }

  auto current = tdgm::display::GetScalingResolution();
  static int resolution[2] = {current.width, current.height};
  ImGui::InputInt2("Scaling size", resolution);
  if (ImGui::Button("Apply scaling size") && resolution[0] > 0 && resolution[1] > 0)
  {
    tdgm::display::SetScalingResolution(resolution[0], resolution[1]);
  }

  int mode = static_cast<int>(tdgm::display::GetDisplayScalingMode());
  if (ImGui::Combo("Mode", &mode, "Direct\0Fit\0Stretch\0Fill and crop\0Integer\0"))
  {
    tdgm::display::SetDisplayScalingMode(static_cast<tdgm::display::DisplayScalingMode>(mode));
  }

  int filter = static_cast<int>(tdgm::display::GetScalingFilter());
  if (ImGui::Combo("Filter", &filter, "Point\0Bilinear\0"))
  {
    tdgm::display::SetScalingFilter(static_cast<tdgm::display::ScalingFilter>(filter));
  }

   ImGui::Text("Window: %dx%d  FPS: %d", GetScreenWidth(), GetScreenHeight(), GetFPS());

  ImGui::End();
}

namespace
{
  bool showSecondButton = false;  
  bool showThirdButton = false;

  Image image;
  Image image2;
}

void StartApp()
{
  image = LoadImage(RESOURCES_PATH "blob.png");
  image2 = LoadImage(RESOURCES_PATH "image.png");

  ImageResize(&image2, (int)(image2.width / 4), (int)(image2.height / 4));
}

void UpdateApp()
{

}

void RenderApp()
{
  // All code in this function can be deleted, just used as a test
  ClearBackground(GREEN);
  DrawRectangle(1, 1, 100, 100, BLUE);
  DrawCircle(100, 100, 40, RED);

  DrawCircleV(tdgm::display::GetScaledMousePosition(), 10, YELLOW);

  if (tdgm::gui::ButtonPro("Test Button", {500, 500, 100, 100}, {33, 39, 39, 225}, {60, 81, 72, 255}, {120, 141, 102, 255}, 4, {213, 221, 223, 255}, 10, "TEST BUTTON"))
  {
    showSecondButton = !showSecondButton;
  }

  if (showSecondButton)
  {
    if(tdgm::gui::Button("Test Button 2 ", {700, 700, 200, 200}, {33, 39, 39, 225}, 5, 0.1, {213, 221, 223, 255}, 15, "TEST BUTTON 2!"))
    {
      showThirdButton = !showThirdButton;
    }
  }

  if (showThirdButton)
  {
    tdgm::gui::ButtonLight("testbutton3", {900, 900, 200, 200}, {34, 40, 40, 255}, {214, 222, 224, 255}, "Test Button 3!");
  }

  tdgm::gui::ButtonImage("image button", {100, 100}, image);
  tdgm::gui::ButtonImagePro("ImageButton2", {900, 400}, 0.1, 2, image2);
}

void RenderOutOfScaling()
{
  // DemoWindow and DrawSettingsWindow can be deleted, just used as a test
  ImGui::ShowDemoWindow();
  DrawSettingsWindow();
}

void ShutdownApp()
{
  tdgm::gui::Shutdown();
}
