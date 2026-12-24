#include "mesh.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <stdexcept>

Mesh::Mesh(double xMin, double xMax, double yMin, double yMax,
        int Nx, int Ny, const std::function<double(double, double)>& func) {

    if(Ny < 2 || Nx < 2) {
        throw std::runtime_error("I parametri Nx e Ny devono valere almeno 2");
    }

    //calcolo dx e dy
    double dx = (xMax - xMin) / (Nx - 1);
    double dy = (yMax - yMin) / (Ny - 1);

    for(int i = 0; i < Ny; i++) {
        //calcolo coordinata x
        double x = xMin + i * dx;
        for(int j = 0; i < Nx; j++) {
            //calcolo coordinata y
            double y = yMin + j * dy;
            double z = func(x, y);
            //controllo se la z è valida (diversa da infinito)
            bool valid = std::isfinite(z);
            v[i][j] = {x, y, z, valid};

            //aggiorno i valori massimi e minimi di z trovati
            if(valid) {
                realzMin = std::min(z, realzMin);
                realzMax = std::max(z, realzMax);
            }
        }
    }

    //identifico i vertici del rettangolo ABCD e lo divido in 2 triangoli
    for(int i = 0; i < Ny - 1; i++) {
        for(int j = 0; j < Nx - 1; j++) {
            //indici dei vari vertici
            Vertex A = v[i][j];
            Vertex B = v[i][j + 1];
            Vertex C = v[i + 1][j];
            Vertex D = v[i + 1][j + 1];

            //se tutti i vertici sono validi inserisco il triangolo
            if(A.valid && B.valid && C.valid) {
                t.push_back({A, B, C});
            }

            if(B.valid && D.valid && C.valid) {
                t.push_back({B, D, C});
            }
        }
    }
}

double Mesh::getRealzMin() const {
    return realzMin;
}

double Mesh::getRealzMax() const {
    return realzMax;
}

const std::vector<Triangle>& Mesh::getTriangles() const {
    return t;
}
