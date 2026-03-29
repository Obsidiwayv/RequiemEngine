#pragma once

#include "Export.hpp"
#include "Sound/SoundSystem.hpp"
#include <functional>
#include <vector>

template <typename T>
class REQUIEM_API REventBus 
{
public:
    void Fire(T args);
    void Push(std::function<void(T args)> func);
private:
    std::vector<std::function<void(T args)>> listeners;
};


REQUIEM_API REventBus<FSoundEvent>* GetSoundEventBus();