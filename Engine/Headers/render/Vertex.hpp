#pragma once

#include "Export.hpp"
#include "VertexBuffer.hpp"
#include <vector>

class REQUIEM_API RGeometry 
{
public:
    RGeometry(int size);
    std::vector<float> Verticies;
    std::vector<unsigned int> Indices;

    int Size;

    RGeometryBuffer buffer;

    float* GetTotalSize();
    void Bind();
    void DrawArrays();
};