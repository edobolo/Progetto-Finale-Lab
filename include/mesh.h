#ifndef MESH_H
#define MESH_H

#include <vector>

struct Vertex {
    double x;
    double y;
    double z;
    bool valid;
};

struct Triangle {
    double Vertex1;
    double Vertex2;
    double Vertex3;
};

class Mesh {
    public:
        Mesh(double xMin, double xMax, double yMin, double yMax, double Nx, double Ny, exptr::parser<double> &f);
        double getRealzMin();
        double getRealzMax();
        std::vector<std::vector<Triangle>> getTriangles();

    private:
        double realzMin;
        double realzMax;
        std::vector<std::vector<Vertex>> v {};
        std::vector<Triangle> t {};
};

#endif
