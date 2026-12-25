//Autore: Marco Pastore

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>

#include "mesh.h"
#include "render.h"
#include "tipi.h"
#include "input_cli.h"

int main(int argc, char* argv[])
{
	Config cfg{};
	std::string errore;
	
	if(!leggiInput(argc, argv, cfg, errore))
	{
		if(errore.empty())
		{	std::cout << "Uscita richiesta dall'utente.\n";
			return 0;
		}
		
		std::cerr << "	" << errore << '\n';
		stampaUso(argv[0]);
		return 1;
	}
	
	//stampa per testare input_cli
		std::cout 
		        << "Parametri validi:\n"
	            << " espressione: " << cfg.espressione << '\n'
				<< " punto iniziale: (" << cfg.puntoIniziale.x << ", " << cfg.puntoIniziale.y << ")\n"
				<< " passo: " << cfg.passo << '\n'
				<< " soglia: " << cfg.soglia << '\n'
				<< " maxAggiornamenti: " << cfg.maxAggiornamenti << '\n'
				<< " dominio x: [" << cfg.dominio.xMin << ", " << cfg.dominio.xMax << "]\n"
				<< " dominio y: [" << cfg.dominio.yMin << ", " << cfg.dominio.yMax << "]\n";
	/*
	//test minimo di funzionamento
	
	//funzione di prova è z = sqrt(x^2 + y^2) con dominio D = [-6,6]x[6,6]
    Domain d = {-6.0, 6.0, -6.0, 6.0};
    const int Nx = 101; //punti campionati lungo gli assi x e y
    const int Ny = 101;

    std::function<double(double, double)> func = [](double x, double y) {
        return std::sqrt(x * x + y * y);
    };

    try
    {
        Mesh mesh(d, Nx, Ny, func);
        std::cout << "Triangoli generati: " << mesh.getTriangles().size() << "\n";
        std::cout << "zMin reale: " << mesh.getRealzMin() << "\n";
        std::cout << "zMax reale: " << mesh.getRealzMax() << "\n";

        Render r(mesh, d);
        r.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Errore: " << e.what() << '\n';
        return 1;
    }
	*/
    return 0;
}
