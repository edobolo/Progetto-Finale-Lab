#ifndef MESH_H
#define MESH_H

#include <cmath>
#include <limits>
#include <vector>
//includo functional anzichè exprtk per ottimizzare
//i tempi di compilazione. Basta includerlo nel file
//in cui avviene il parsing e il calcolo del gradiente
#include <functional>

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
                int Nx, int Ny, const std::function<double(double, double)>& func);
        double getRealzMin() const;
        double getRealzMax() const;
        const std::vector<Triangle>& getTriangles() const;

    private:
        double realzMin = -std::numeric_limits<double>::infinity();
        double realzMax = std::numeric_limits<double>::infinity();
        std::vector<std::vector<Vertex>> v {};
        std::vector<Triangle> t {};
};

#endif
