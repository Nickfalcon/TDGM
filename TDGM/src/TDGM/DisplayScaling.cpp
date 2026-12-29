#include <algorithm>
#include <format>
#include "TDGM/Log.h"
#include "TDGM/Debug.h"
#include "TDGM/DisplayScaling.h"
#include "raylib.h"

namespace tdgm::display
{
    namespace
    {
        RenderTexture2D displayRenderTexture = {};
        tdgm::display::ScalingResolution scalingResolution = {1, 1};
        tdgm::display::DisplayScalingMode currentDisplayScalingMode = tdgm::display::DisplayScalingMode::DIRECT_RENDERING;
        tdgm::display::ScalingFilter currentScalingFilter = tdgm::display::ScalingFilter::POINT;

        tdgm::display::DisplayScalingMode requestedDisplayScalingMode = tdgm::display::DisplayScalingMode::DIRECT_RENDERING;
        tdgm::display::ScalingResolution requestedScalingResolution = {1, 1};

        const char *ModeName(tdgm::display::DisplayScalingMode mode)
        {
            using enum tdgm::display::DisplayScalingMode;

            switch (mode)
            {
            case DIRECT_RENDERING:
                return "DIRECT_RENDERING";

            case FIT_ASPECT_RATIO:
                return "FIT_ASPECT_RATIO";

            case STRETCH_TO_FILL:
                return "STRETCH_TO_FILL";

            case FILL_AND_CROP:
                return "FILL_AND_CROP";

            case INTEGER_SCALING:
                return "INTEGER_SCALING";
            }

            return "UNKNOWN";
        }

        // Rectangles for the scaling of the render texture
        Rectangle sourceRec = {};
        Rectangle destRec = {};
    }
}

void tdgm::display::SetDisplayScalingMode(DisplayScalingMode mode)
{
    TDGM_ASSERT(IsWindowReady(), "Window is not ready");
    requestedDisplayScalingMode = mode;
}

tdgm::display::DisplayScalingMode tdgm::display::GetDisplayScalingMode()
{
    return currentDisplayScalingMode;
}

void tdgm::display::SetScalingResolution(int width, int height)
{
    TDGM_ASSERT(width > 0 && height > 0, "Scaling resolution must be greater than zero");
    requestedScalingResolution = {width, height};
}

tdgm::display::ScalingResolution tdgm::display::GetScalingResolution()
{
    return scalingResolution;
}

void tdgm::display::SetScalingFilter(ScalingFilter filter)
{
    tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("Scaling filter set to {}", filter == ScalingFilter::POINT ? "POINT" : "BILINEAR"));
    currentScalingFilter = filter;

    if (displayRenderTexture.id == 0)
    {
        return;
    }

    switch (filter)
    {
    case ScalingFilter::POINT:
        SetTextureFilter(displayRenderTexture.texture, TEXTURE_FILTER_POINT);
        break;

    case ScalingFilter::BILINEAR:
        SetTextureFilter(displayRenderTexture.texture, TEXTURE_FILTER_BILINEAR);
        break;
    }
}

tdgm::display::ScalingFilter tdgm::display::GetScalingFilter()
{
    return currentScalingFilter;
}

namespace tdgm::display
{
    namespace
    {
        void ApplyDisplayScalingMode()
    {
        auto mode = requestedDisplayScalingMode;

        if (currentDisplayScalingMode == mode)
        {
            return;
        }

        if (mode == DisplayScalingMode::DIRECT_RENDERING)
        {
            if (displayRenderTexture.id != 0)
            {
                UnloadRenderTexture(displayRenderTexture);
                displayRenderTexture = {};
            }

            currentDisplayScalingMode = mode;

            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, "Display scaling mode set to DIRECT_RENDERING");

            return;
        }

        // Switching from direct to other scaling mode
        if (currentDisplayScalingMode == DisplayScalingMode::DIRECT_RENDERING)
        {
            displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);

            if (!IsRenderTextureValid(displayRenderTexture))
            {
                tdgm::log::CallLog(tdgm::log::LogLevel::ERROR, "Failed to create render texture, staying in DIRECT_RENDERING mode");
                displayRenderTexture = {};
                requestedDisplayScalingMode = currentDisplayScalingMode;
                return;
            }

            SetScalingFilter(currentScalingFilter);

            if (scalingResolution.width <= 1 || scalingResolution.height <= 1)
            {
                tdgm::log::CallLog(tdgm::log::LogLevel::WARNING, std::format("Render texture is only {}x{}, call SetScalingResolution first", scalingResolution.width, scalingResolution.height));
            }
        }

        // Update the scaling mode and recalculate scaling
        currentDisplayScalingMode = mode;

        tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("Display scaling mode set to {}", ModeName(mode)));

    }
        void ApplyScalingResolution()
        {
            auto [width, height] = requestedScalingResolution;

            if (scalingResolution.width == width && scalingResolution.height == height)
            {
                return;
            }
            scalingResolution.width = width;
            scalingResolution.height = height;

            tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, std::format("Scaling resolution set to: {}x{}", width, height));

            if (displayRenderTexture.id != 0)
            {
                UnloadRenderTexture(displayRenderTexture);
                displayRenderTexture = {};
                displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);

                if (!IsRenderTextureValid(displayRenderTexture))
                {
                    tdgm::log::CallLog(tdgm::log::LogLevel::ERROR, "Display render texture invalid, falling back to DIRECT_RENDERING mode");
                    
                    currentDisplayScalingMode = DisplayScalingMode::DIRECT_RENDERING;
                    requestedDisplayScalingMode = DisplayScalingMode::DIRECT_RENDERING;
                    displayRenderTexture = {};
                    requestedDisplayScalingMode = currentDisplayScalingMode;
                    return;
                }

                SetScalingFilter(currentScalingFilter);
                tdgm::log::CallLog(tdgm::log::LogLevel::DEBUG, "Display render texture unloaded and reloaded");
            }
        }
    }
}

void tdgm::display::UpdateScaling(bool forceUpdate)
{
    bool resolutionChanged = requestedScalingResolution.width != scalingResolution.width || requestedScalingResolution.height != scalingResolution.height;
    bool modeChanged = requestedDisplayScalingMode != currentDisplayScalingMode;

    if (resolutionChanged)
    {
        ApplyScalingResolution();
    }
    if (modeChanged)
    {
        ApplyDisplayScalingMode();
    }

    if (resolutionChanged || modeChanged)
    {
        forceUpdate = true;
    }

    if (IsWindowResized() || forceUpdate) // Only update when resized to optimize performance
    {
        sourceRec = {0, 0, static_cast<float>(displayRenderTexture.texture.width), -static_cast<float>(displayRenderTexture.texture.height)};
        switch (currentDisplayScalingMode)
        {
        case tdgm::display::DisplayScalingMode::DIRECT_RENDERING: // Renders directly to the window (the default option)
        {
        }
        break;

        case tdgm::display::DisplayScalingMode::FILL_AND_CROP: // Fills the window, cropping excess content
        {

            float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
            float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

            float maxScale = std::max(scaleX, scaleY);

            destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * maxScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * maxScale) / 2, static_cast<float>(displayRenderTexture.texture.width * maxScale), static_cast<float>(displayRenderTexture.texture.height * maxScale)};
        }
        break;

        case tdgm::display::DisplayScalingMode::FIT_ASPECT_RATIO: // Fits the image while preserving aspect ratio (letterboxing)
        {
            float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
            float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

            float minScale = std::min(scaleX, scaleY);

            destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * minScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * minScale) / 2, static_cast<float>(displayRenderTexture.texture.width * minScale), static_cast<float>(displayRenderTexture.texture.height * minScale)};
        }
        break;

        case tdgm::display::DisplayScalingMode::INTEGER_SCALING: // Scales using whole-number multipliers
        {
            float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
            float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

            int minScale = std::max(1, static_cast<int>(std::min(scaleX, scaleY)));

            destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * minScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * minScale) / 2, static_cast<float>(displayRenderTexture.texture.width * minScale), static_cast<float>(displayRenderTexture.texture.height * minScale)};
        }
        break;

        case tdgm::display::DisplayScalingMode::STRETCH_TO_FILL: // Stretches the image to fill the window
        {
            destRec = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
        }
        break;
        }
    }
    else
    {
        return;
    }
}

void tdgm::display::BeginScaling()
{
    if (currentDisplayScalingMode == tdgm::display::DisplayScalingMode::DIRECT_RENDERING)
    {
        return;
    }

    BeginTextureMode(displayRenderTexture);
    ClearBackground(BLANK);
}

void tdgm::display::EndScaling()
{
    if (currentDisplayScalingMode == tdgm::display::DisplayScalingMode::DIRECT_RENDERING)
    {
        return;
    }

    EndTextureMode();
    DrawTexturePro(displayRenderTexture.texture, sourceRec, destRec, {0, 0}, 0.0f, WHITE);
}

void tdgm::display::ShutdownScaling()
{
    if (displayRenderTexture.id != 0)
    {
        UnloadRenderTexture(displayRenderTexture);
        displayRenderTexture = {};
    }
}

Vector2 tdgm::display::GetScaledMousePosition()
{
    Vector2 mouse = GetMousePosition();

    if (currentDisplayScalingMode == DisplayScalingMode::DIRECT_RENDERING || destRec.width <= 0 || destRec.height <= 0)
    {
        return mouse;
    }

    return {(mouse.x - destRec.x) * displayRenderTexture.texture.width / destRec.width, (mouse.y - destRec.y) * displayRenderTexture.texture.height / destRec.height};
}