#include "Timing.hpp"
#include "Renderer.hpp"
#include <chrono>

void RTiming::UpdateDelta()
{
    std::chrono::time_point<std::chrono::system_clock> now = std::chrono::system_clock::now();
    if (!bFirstFrame) 
    {
        std::chrono::duration<float> delta = now - PreviousTime;
        RRenderer::Get()->fDeltaTime = delta.count();
    }
    PreviousTime = now;
    bFirstFrame = false;
}