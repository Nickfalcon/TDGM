#include "TDGM/Application.h"
#include "TDGM/DisplayScaling.h"

int main()
{
    tdgm::Application game(1280, 720, "Ray Caster");
    game.Start();

    game.SetWindowFlag(tdgm::WindowFlag::RESIZABLE, true);
    tdgm::display::SetScalingResolution(1280, 720);
    tdgm::display::SetDisplayScalingMode(tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO);
    tdgm::display::SetScalingFilter(tdgm::display::ScalingFilter::BILINEAR);

    game.Enter();

    return 0;
}