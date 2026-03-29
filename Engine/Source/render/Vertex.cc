#include "render/Vertex.hpp"
#include "glad/gl.h"
#include <corecrt_memcpy_s.h>

RGeometry::RGeometry(int size) : Size(size), buffer(*this)
{}

float* RGeometry::GetTotalSize()
{
    float* geometry = new float[Verticies.size() + Indices.size()];
    size_t Offset = 0;

    for (auto verts : Verticies) geometry[Offset++] = verts;
    for (auto inds : Indices) geometry[Offset++] = inds;
    return geometry;
}

void RGeometry::Bind()
{
    glBindVertexArray(buffer.VAO);
}

void RGeometry::DrawArrays()
{
    glDrawArrays(GL_TRIANGLES, 0, Verticies.size() / Size);
}