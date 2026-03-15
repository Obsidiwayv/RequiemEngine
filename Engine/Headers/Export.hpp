#pragma once

#if defined(__APPLE__)
    #define REQUIEM_API __attribute__((visibility("default")))
#endif
#if defined(_WIN64)
    #define REQUIEM_API __declspec(dllexport)
#endif