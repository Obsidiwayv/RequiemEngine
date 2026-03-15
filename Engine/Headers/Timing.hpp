#pragma once

#include <ctime>

class RTiming 
{
public:
    static void UpdateDelta();
private:
    inline static time_t* PreviousTime = nullptr;
};