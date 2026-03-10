#pragma once

#if defined(__APPLE__)
    #define RE_EXPORT __attribute__((visibility("default")))
#endif