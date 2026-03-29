#include "EventBus.hpp"

static REventBus<FSoundEvent>* sSoundBus = nullptr;

template <typename T>

void REventBus<T>::Push(std::function<void(T args)> func)
{
    listeners.push_back(func);
}

template <typename T>

void REventBus<T>::Fire(T args) 
{
    for (auto func : listeners)
    {
        func(args);
    }
};

REventBus<FSoundEvent>* GetSoundEventBus()
{
    if (sSoundBus == nullptr) sSoundBus = new REventBus<FSoundEvent>();
    return sSoundBus;
}