#ifndef MESH_H
#define MESH_H

#include <cmath>
#include <limits>
#include <vector>
//includo functional anzichè exprtk per ottimizzare
//i tempi di compilazione. Basta includerlo nel file
//in cui avviene il parsing e il calcolo del gradiente
#include <functional>
#include "tipi.h"


class Mesh {
    public:
        Mesh(Domain d, int Nx, int Ny, const std::function<double(double, double)>& func);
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
