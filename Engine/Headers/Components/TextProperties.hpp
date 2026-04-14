#pragma once

#include "ECS/Component.hpp"
#include "Export.hpp"

class REQUIEM_API RTextProperties : public RComponent
{
public:
    float Kerning;
    
    RTextProperties();
};