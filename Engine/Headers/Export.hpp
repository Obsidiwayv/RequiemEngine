#pragma once

#if defined(__APPLE__)
    #define REQUIEM_API __attribute__((visibility("default")))
#endif