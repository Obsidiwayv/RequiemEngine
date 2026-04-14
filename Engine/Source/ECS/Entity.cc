#include "ECS/Entity.hpp"
#include "Components/Transform.hpp"
#include "Components/TextProperties.hpp"
#include "render/Vertex.hpp"
#include <vcruntime_typeinfo.h>

void REntity::Push(RComponent& component)
{
    Components.push_back(&component);
}

void REntity::SetShader(RShader& shader)
{
    ActiveShader = &shader;
}

REntity::REntity(bool bDisableTranslation)
{
    if (!bDisableTranslation)
    {
        // this component is required unless disabled
        Push(*new RTransformComponent());
    }
}

void REntity::Draw()
{
    ActiveShader->SetAsDefault();
    Geometry->Bind();
    Geometry->DrawArrays();
}

void REntity::SetEntityType(EEntityType type)
{
    Type = type;
}

void REntityPrimative::CreatePlane(REntity& ent)
{
    RGeometry* geometry = new RGeometry(3);
    geometry->Verticies = {
        0.5f,  0.5f, 0.0f,  // top right
        0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  // bottom left
        -0.5f,  0.5f, 0.0f   // top left 
    };
    geometry->Indices = {
        0, 1, 3,  // first Triangle
        1, 2, 3   // second Triangle
    };
    geometry->buffer.Init();
    ent.Geometry = geometry;
}

bool REntity::UsesModel()
{
    return Type == EEntityType::TYPE_GEOMETRY;
}

RTextEntity::RTextEntity()
{
    Push(*new RTextProperties());
}