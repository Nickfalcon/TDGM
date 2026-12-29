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

}

void StartApp()
{

}

void UpdateApp()
{
  tdgm::Application::SetWindowFlag(tdgm::WindowFlag::RESIZABLE, true);
  if(IsKeyPressed(KEY_ONE))
  {
    tdgm::Application::SetWindowFlag(tdgm::WindowFlag::BORDERLESS_WINDOWED, true);
  }
  if(IsKeyPressed(KEY_TWO))
  {
    tdgm::Application::SetWindowFlag(tdgm::WindowFlag::BORDERLESS_WINDOWED, false);
  }
  if(IsKeyPressed(KEY_THREE))
  {
    tdgm::Application::SetWindowFlag(tdgm::WindowFlag::FULLSCREEN, true);
  }
  if(IsKeyPressed(KEY_FOUR))
  {
    tdgm::Application::SetWindowFlag(tdgm::WindowFlag::FULLSCREEN, false);
  }
}

void RenderApp()
{
  // All code in this function can be deleted, just used as a test
  ClearBackground(GREEN);
  DrawRectangle(1, 1, 100, 100, BLUE);
  DrawCircle(100, 100, 40, RED);

  DrawCircleV(tdgm::display::GetScaledMousePosition(), 10, YELLOW);

  if(tdgm::gui::ButtonLight("1", {100, 100, 100, 100}, BLACK, WHITE, "fit"))
  {
    tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO);
  }
  if(tdgm::gui::ButtonLight("2", {300, 300, 100, 100}, BLACK, WHITE, "direct"))
  {
    tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::DIRECT_RENDERING);
  }
}

void RenderOutOfScaling()
{
  // DemoWindow and DrawSettingsWindow can be deleted, just used as a test
  ImGui::ShowDemoWindow();
  DrawSettingsWindow();
}

void ShutdownApp()
{
}
