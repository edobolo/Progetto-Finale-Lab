#ifndef TIPI_H
#define TIPI_H

#include <string>

struct Punto
{ 
    double x;
    double y;
};

struct Punto3D
{
    double x;
    double y;
    double z;
};

struct Dominio
{
    double xMin;
    double xMax;
    double yMin;
    double yMax;
};

struct Config
{
    std::string espressione;
    Punto puntoIniziale;
    double passo;
    double soglia;
    int maxAggiornamenti;
    Dominio dominio;
};

struct Triangolo
{
    Punto3D a;
    Punto3D b;
    Punto3D c;
};

#endif
