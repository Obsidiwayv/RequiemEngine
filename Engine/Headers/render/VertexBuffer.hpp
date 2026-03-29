#pragma once

#include "Export.hpp"

class RGeometry;

class REQUIEM_API RGeometryBuffer
{
public:
    RGeometryBuffer(RGeometry& geometryClass);

    unsigned int VBO;
    unsigned int VAO;
    unsigned int EBO;

    void Init();
private:
    RGeometry* geometry;
};