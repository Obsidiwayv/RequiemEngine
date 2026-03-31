#pragma once

#include "Export.hpp"
#include <chrono>
#include <ctime>

class REQUIEM_API RTiming 
{
public:
    static void UpdateDelta();
private:
    inline static std::chrono::time_point<std::chrono::system_clock> PreviousTime;
    inline static bool bFirstFrame = false;
};