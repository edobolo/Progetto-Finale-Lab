//Autore: Marco Pastore

#ifndef TIPI_H
#define TIPI_H

#include <string>

struct Point
{ 
    double x;
    double y;
};

struct Vertex
{
    double x;
    double y;
    double z;
    bool valid;
};

struct Domain
{
    double xMin;
    double xMax;
    double yMin;
    double yMax;
};

struct Config
{
    std::string espressione;
    Point puntoIniziale;
    double passo;
    double soglia;
    int maxAggiornamenti;
    Domain dominio;
};

struct Triangle
{
    Vertex a;
    Vertex b;
    Vertex c;
};

#endif
