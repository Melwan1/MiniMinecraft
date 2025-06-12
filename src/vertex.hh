#pragma once

struct Vertex {
    float x, y, z;
    float u, v;
    int texture_index;
    int id;

    Vertex(float x, float y, float z, float u, float v, int texture_index, int id);
};
