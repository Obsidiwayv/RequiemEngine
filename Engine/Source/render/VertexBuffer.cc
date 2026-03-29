#include "render/VertexBuffer.hpp"
#include "glad/gl.h"
#include "render/Vertex.hpp"
#include <vector>

RGeometryBuffer::RGeometryBuffer(RGeometry& geometryClass) : geometry(&geometryClass)
{}

void RGeometryBuffer::Init()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 
        geometry->Verticies.size() * sizeof(float), 
        geometry->Verticies.data(), 
        GL_STATIC_DRAW);
    
    if (!geometry->Indices.empty())
    {
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, 
            geometry->Indices.size() * sizeof(unsigned int), 
            geometry->Indices.data(), 
            GL_STATIC_DRAW);
    }

    glVertexAttribPointer(
        0, 
        geometry->Size, 
        GL_FLOAT, 
        GL_FALSE, 
        geometry->Size * sizeof(float),
        (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}