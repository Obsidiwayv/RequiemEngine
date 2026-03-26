#include "ECS/Entity.hpp"
#include <vcruntime_typeinfo.h>

template <typename T>
RComponent REntity::GetComponent()
{
    for (const RComponent component : Components)
    {
        if (typeid(component) == typeid(T)) 
        {
            return component;
        }
    }
}

void REntity::Push(RComponent component)
{
    Components.push_back(component);
}