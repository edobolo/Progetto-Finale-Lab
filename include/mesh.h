#ifndef MESH_H
#define MESH_H

#include <vector>
#include "exprtk.hpp"

struct Vertex {
    double x;
    double y;
    double z;
    bool valid;
};

struct Triangle {
    Vertex a;
    Vertex b;
    Vertex c;
};

class Mesh {
    public:
        Mesh(double xMin, double xMax, double yMin, double yMax,
                int Nx, int Ny, exprtk::expression<double> &f);
        double getRealzMin() const;
        double getRealzMax() const;
        std::vector<Triangle>& getTriangles() const;

    private:
        double realzMin;
        double realzMax;
        std::vector<std::vector<Vertex>> v {};
        std::vector<Triangle> t {};
};

#endif
