/* Autore: Edoardo Bolognini
 * File: mesh.h
 * Dichiarazione della classe Mesh per il campionamento
 * della funzione z = f(x, y). Genera una griglia regolare
 * sul dominio specificato, valuta la funzione tramite
 * std::function e costruisce i triangoli scartando i vertici
 * non validi.
 * Nota: supporta solo superfici esplicite z = f(x, y): per funzioni
 * con radice quadrata viene solo campionata la calotta superiore
 * con z >= 0 e i bordi con derivate verticali possono presentare
 * delle seghettature (dipendenti da Nx e Ny)
*/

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
        double realzMin = std::numeric_limits<double>::infinity();
        double realzMax = -std::numeric_limits<double>::infinity();
        std::vector<std::vector<Vertex>> v {};
        std::vector<Triangle> t {};
};

#endif
