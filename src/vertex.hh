#pragma once

struct Vertex {
    float x, y, z;
    float u, v;
    int texture_index;

    Vertex(const float x, const float y, const float z, const float u, const float v, int texture_index);
};