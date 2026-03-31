#pragma once

#include "Component.hpp"
#include "Components/Transform.hpp"
#include "Export.hpp"
#include "Math/Matrix4.hpp"
#include "render/Shader.hpp"
#include "render/Vertex.hpp"
#include <vector>

class REQUIEM_API REntity 
{
public:
    std::vector<RComponent*> Components;

    REntity(bool bDisableTranslation = false);

    RShader* ActiveShader = nullptr;
    RGeometry* Geometry = nullptr;
    bool bEntityActive;

    template<typename T>
    T* GetComponent()
    {
        for (auto& component : Components)
        {
            if (T* result = dynamic_cast<T*>(component)) 
            {
                return dynamic_cast<T*>(component);
            }
        }
        return nullptr;
    }

    void Push(RComponent& component);
    void SetShader(RShader& shader);

    void Draw();

    inline bool GetMatrixModel(RMatrix4& matrixOut) 
    {
        RTransformComponent* transform = GetComponent<RTransformComponent>();
        if (transform != nullptr) 
        {
            matrixOut = RMatrix4::CreateScale(transform->Scale)
                * RMatrix4::CreateRotationX(transform->Rotation.X)
                * RMatrix4::CreateRotationY(transform->Rotation.Y)
                * RMatrix4::CreateRotationZ(transform->Rotation.Z)
                * RMatrix4::CreateTranslation(transform->Position);
            return true;
        }
        return false;
    }
};

class REQUIEM_API REntityPrimative 
{
public:
    static void CreatePlane(REntity& ent);
};