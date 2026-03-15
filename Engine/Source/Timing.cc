#include "Timing.hpp"
#include "Renderer.hpp"
#include <chrono>
#include <ctime>

void RTiming::UpdateDelta()
{
    std::chrono::time_point<std::chrono::system_clock> now = std::chrono::system_clock::now();
    time_t seconds = std::chrono::system_clock::to_time_t(now);
    
    if (PreviousTime == nullptr) 
    {
        PreviousTime = &seconds;
        return;
    }

    gRenderer->FramesPerSecond = (&seconds - PreviousTime) / gRenderer->FrameTimeLimit;
}