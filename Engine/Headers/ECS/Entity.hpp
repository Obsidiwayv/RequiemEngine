#pragma once

#include "Component.hpp"
#include "Export.hpp"
#include <vector>

class REQUIEM_API REntity 
{
public:
    std::vector<RComponent> Components;

    template<typename T = RComponent>
    T GetComponent();

    void Push(RComponent component);
};