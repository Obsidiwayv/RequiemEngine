#include "ECS/Entity.hpp"
#include <vcruntime_typeinfo.h>

void REntity::Push(RComponent& component)
{
    Components.push_back(&component);
}

void REntity::SetShader(RShader& shader)
{
    ActiveShader = &shader;
}
