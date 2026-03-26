#pragma once

#include "ECS/Entity.hpp"
#include "Export.hpp"
#include <vector>

class REQUIEM_API RNode 
{
public:
    std::vector<REntity> Entities;
};