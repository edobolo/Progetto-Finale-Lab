//Autore: Marco Pastore

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <vector>
#include <string>

#include "mesh.h"
#include "render.h"
#include "tipi.h"
#include "input_cli.h"
#include "funzione.h"
#include "discesa.h"

int main(int argc, char* argv[])
{
	Config cfg{};
	std::string errore;
	
	//controllo che l'input sia stato bene inserito
	if (!leggiInput(argc, argv, cfg, errore))
	{
		if (errore.empty())
		{	std::cout << "Uscita richiesta dall'utente.\n";
			return 0;
		}
		
		std::cerr << errore << '\n';
		stampaUso(argv[0]);
		return 1;
	}
	
	//verifica che punto iniziale appartenga al dominio della funzione
	bool puntoInDominio = cfg.puntoIniziale.x >= cfg.dominio.xMin && cfg.puntoIniziale.x <= cfg.dominio.xMax &&
					      cfg.puntoIniziale.y >= cfg.dominio.yMin && cfg.puntoIniziale.y <= cfg.dominio.yMax;  
	
	if (!puntoInDominio)//se punto iniziale non appartiene al dominio lo comunica all'utente
	{	std::cerr << "Warning: il punto iniziale ("
				  << cfg.puntoIniziale.x << ", " << cfg.puntoIniziale.y
			      << ") è fuori dal dominio ["
			      << cfg.dominio.xMin << ", " << cfg.dominio.xMax << "] x ["
			      << cfg.dominio.yMin << ", " << cfg.dominio.yMax << "].\n";
	}
	
	//stampa dei parametri inseriti una volta validati
		std::cout 
		        << "\nParametri validi:\n"
	            << " espressione: " << cfg.espressione << '\n'
				<< " punto iniziale: (" << cfg.puntoIniziale.x << ", " << cfg.puntoIniziale.y << ")\n"
				<< " passo: " << cfg.passo << '\n'
				<< " soglia: " << cfg.soglia << '\n'
				<< " maxAggiornamenti: " << cfg.maxAggiornamenti << '\n'
				<< " dominio x: [" << cfg.dominio.xMin << ", " << cfg.dominio.xMax << "]\n"
				<< " dominio y: [" << cfg.dominio.yMin << ", " << cfg.dominio.yMax << "]\n";

	//creazione di Funzione f e controllo di validità
	Funzione f;
	if(!f.impostaEspressione(cfg.espressione))
	{	std::cerr << f.ultimoErrore() << '\n';
		return 1;
	}
	
	//controllo del valore che assume la funzione nel punto iniziale
	if(!std::isfinite(f.valuta(cfg.puntoIniziale.x, cfg.puntoIniziale.y)))
    {	std::cerr << "Errore: la funzione è non definita/non finita nel punto iniziale.\n";
		return 1;
	}
	
	//algoritmo di discesa del gradiente
	RisultatoDiscesa ris = eseguiDiscesa(f, cfg); //il metodo stampa anche l'algortimo di discesa del gradiente.
	
    //stampa interfaccia grafica
    const int Nx = 101; //punti campionati lungo gli assi x e y
    const int Ny = 101;

    std::function<double(double, double)> func = [&f](double x, double y)
	{	return f.valuta(x,y);
    };

    try
    {
        Mesh mesh(cfg.dominio, Nx, Ny, func);
        std::cout << "Triangoli generati: " << mesh.getTriangles().size() << "\n";
        std::cout << "zMin reale: " << mesh.getRealzMin() << "\n";
        std::cout << "zMax reale: " << mesh.getRealzMax() << "\n";
       

        Render r(mesh, cfg.dominio, ris.traiettoria);
        r.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Errore: " << e.what() << '\n';
        return 1;
    }
	
	return 0;
	
}



/*test minimo di funzionamento
	
	//funzione di prova è z = sqrt(x^2 + y^2) con dominio D = [-3,3]x[-3,3]
    Domain d = {-3.0, 3.0, -3.0, 3.0};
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
        
        std::vector<Vertex> v;

        Render r(mesh, d, v);
        r.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Errore: " << e.what() << '\n';
        return 1;
    }
	*/
