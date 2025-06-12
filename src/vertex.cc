#include "vertex.hh"

Vertex::Vertex(const float x, const float y, const float z, const float u, const float v, const int texture_index, const int id) :
    x(x), y(y), z(z), u(u), v(v), texture_index(texture_index), id(id) {}
