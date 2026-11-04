#ifndef MESH_H
#define MESH_H
#include vector

class Mesh {
    public:
        std::vector<float> vertices;
        std::vector<int> faces;

        Color diff;
        Color spec;
        float reflection;

        Mesh(std::vector<float> vertices, std::vector<int> faces) : vertices(vertices), faces(faces) {}
};



#endif