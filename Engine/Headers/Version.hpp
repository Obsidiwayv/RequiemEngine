#pragma once

#include "AK/AkWwiseSDKVersion.h"

// Required for check
#define REQUIEM_VERSION 0

// Used for plugins
#define REQUIEM_API_LEVEL 1

// Follows the year format
#define REQUIEM_ENGINE_RELEASE 26

// Re-Export of the wwise sound engine release year
#define REQUIEM_SOUND_ENGINE_RELEASE AK_WWISESDK_VERSION_MAJOR

// Engine graphical capabilities
#define REQUIEM_CAPABILITY_OPENGL 1
#define REQUIEM_CAPABILITY_VULKAN 0
#define REQUIEM_CAPABILITY_DIRECTX11 0
#define REQUIEM_CAPABILITY_DIRECTX12 0
#define REQUIEM_CAPABILITY_METAL 0
#define REQUIEM_CAPABILITY_2D 1
#define REQUIEM_CAPABILITY_3D 0

// both are disabled for the future
#define REQUIEM_HAS_NVIDIA_DLSS 0
#define REQUIEM_HAS_AMD_AGS 0

#if REQUIEM_HAS_DLSS == 1
    #define REQUIEM_DLSS_VERSION 4 // We dont have his yet 🥀
#endif

#if REQUIEM_HAS_AMD_AGS == 1
    #define REQUIEM_AMD_AGS_VERSION 6 // neither this 🥀
#endif