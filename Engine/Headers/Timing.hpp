#pragma once

#include "Export.hpp"
#include <ctime>

class REQUIEM_API RTiming 
{
public:
    static void UpdateDelta();
private:
    inline static time_t* PreviousTime = nullptr;
};