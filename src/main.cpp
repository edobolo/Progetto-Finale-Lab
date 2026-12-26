//Autore: Marco Pastore

#include <cmath>
#include <exception>
#include <functional>
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "mesh.h"
#include "render.h"
#include "tipi.h"
#include "input_cli.h"
#include "funzione.h"
#include "discesa.h"

//larghezze delle prime colonne delle varie tabelle (le colonne devono essere larghe quanto la stringa più lunga)
const int W_PAR = std::string(" Max aggiornamenti: ").length(); //tabella "Parametri validi"
const int W_SUP = std::string(" Triangoli generati: ").length();//tabella "Riepilogo superficie"
const int W_GRA = std::string(" 'W A S D' ").length();		    //tabella "Interfaccia grafica"

//stampa una riga di lunghezza fissa con il titolo al centro e riempita da '=' ai lati
void stampaTitolo(const std::string& titolo, std::size_t larghezza = 70)
{
    const std::string testo = " " + titolo + " ";
    if (testo.size() >= larghezza)
    {   std::cout << '\n' << testo << '\n';
        return;
    }
    
    const std::size_t sx = (larghezza - testo.size())/2;
    const std::size_t dx = larghezza -testo.size() - sx;
    
    std::cout << '\n' << std::string(sx, '=') << testo << std::string(dx, '=') << '\n';
}

int main(int argc, char* argv[])
{
	Config cfg{};
	std::string errore;
	
	//controllo che l'input sia stato inserito correttamente
	if (!leggiInput(argc, argv, cfg, errore))
	{
		if (errore.empty())
		{	std::cout << "\nUscita richiesta dall'utente. Arrivederci!\n";
			return 0;
		}
		
		std::cerr << errore << '\n';
		stampaUso(argv[0]);
		return 1;
	}
	
	//verifica che punto iniziale appartenga al dominio scelto dall'utente
	bool puntoInDominio = cfg.puntoIniziale.x >= cfg.dominio.xMin && cfg.puntoIniziale.x <= cfg.dominio.xMax &&
					      cfg.puntoIniziale.y >= cfg.dominio.yMin && cfg.puntoIniziale.y <= cfg.dominio.yMax;  
	
	if (!puntoInDominio)//se punto iniziale non appartiene al dominio lo comunica all'utente
	{	std::cerr << "\nWarning: il punto iniziale ("
				  << cfg.puntoIniziale.x << ", " << cfg.puntoIniziale.y
			      << ") è fuori dal dominio ["
			      << cfg.dominio.xMin << ", " << cfg.dominio.xMax << "] x ["
			      << cfg.dominio.yMin << ", " << cfg.dominio.yMax << "].\n";
	}
	
	//========================== Parametri validi ==========================
	//stampa dei parametri inseriti una volta validati	 
	stampaTitolo("Parametri validi");
	std::cout << std::left
			  << std::setw(W_PAR) << " Espressione: "       << cfg.espressione << '\n'
			  << std::setw(W_PAR) << " Punto iniziale: "    << '(' << cfg.puntoIniziale.x << ", " << cfg.puntoIniziale.y << ")\n"
			  << std::setw(W_PAR) << " Passo: "             << cfg.passo << '\n'
			  << std::setw(W_PAR) << " Soglia: "            << cfg.soglia << '\n'
			  << std::setw(W_PAR) << " Max aggiornamenti: " << cfg.maxAggiornamenti << '\n'
			  << std::setw(W_PAR) << " Dominio x: "         << '[' << cfg.dominio.xMin << ", " << cfg.dominio.xMax << "]\n"
			  << std::setw(W_PAR) << " Dominio y: "         << '[' << cfg.dominio.yMin << ", " << cfg.dominio.yMax << "]\n\n";

	//creazione di Funzione f e controllo di validità
	Funzione f;
	if (!f.impostaEspressione(cfg.espressione))
	{	std::cerr << f.ultimoErrore() << '\n';
		return 1;
	}
	
	//controllo del valore che assume la funzione nel punto iniziale
	if (!std::isfinite(f.valuta(cfg.puntoIniziale.x, cfg.puntoIniziale.y)))
    {	std::cerr << "Errore: la funzione è non definita/non finita nel punto iniziale.\n";
		return 1;
	}
	
	//======================== Discesa del gradiente =======================
	stampaTitolo("Discesa del gradiente");
	RisultatoDiscesa ris = eseguiDiscesa(f, cfg); //la funzione stampa anche la tabella e lo stato finale della discesa
	
    //stampa interfaccia grafica
    const int Nx = 101; //punti campionati lungo gli assi x e y
    const int Ny = 101;

    std::function<double(double, double)> func = [&f](double x, double y)
	{	return f.valuta(x,y);
    };

    try
    {
    //==================== Riepilogo superficie (Mesh) =====================
        std::cout << '\n';
        stampaTitolo("Riepilogo superficie (Mesh)");
        Mesh mesh(cfg.dominio, Nx, Ny, func);
		std::cout << std::left
                  << std::setw(W_SUP) << " Triangoli generati: " << mesh.getTriangles().size() << "\n"
                  << std::setw(W_SUP) << " zMin reale: "         << mesh.getRealzMin() << "\n"
                  << std::setw(W_SUP) << " zMax reale: "         << mesh.getRealzMax() << "\n";
       
        std::cout << '\n';
        
    //======================== Interfaccia grafica =========================
        stampaTitolo("Interfaccia grafica");
		std::cout << "Comandi da usare: \n"
				  << std::left
		          << std::setw(W_GRA) << " 'W A S D' " << "--> ruota visuale;\n"
		          << std::setw(W_GRA) << " 'I'"        << "--> zoom in;\n"
		          << std::setw(W_GRA) << " 'O'"        << "--> zoom out;\n"
		          << std::setw(W_GRA) << " Frecce"     << "--> trasla la vista; \n"
		          << std::setw(W_GRA) << " 'T'"        << "--> mostra/toglie la traiettoria;\n"
		          << std::setw(W_GRA) << " 'R'"        << "--> ripristina la visuale;\n"
		          << " Chiudi la finestra grafica per terminare il programma\n";
        std::cout << "\nPremi Invio per aprire la finestra grafica.\n\n";
        std::cin.get();
        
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
