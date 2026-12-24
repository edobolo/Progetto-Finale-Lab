//Autore: Marco Pastore

#include "input_cli.h"
#include <string>
#include <stdexcept>  
#include <cmath>
#include <iostream> 

namespace
{
	//restituisce true se la stringa è vuota
    bool stringaVuota(const std::string& expr)
    {
        return expr.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
    }
    
    //restituisce false se la stringa non si può convertire in double (in tal caso aggiorna la stringa errore)
    bool parseDouble(const std::string& expr, double& out, std::string& errore, const std::string& nome)
    {
        if (stringaVuota(expr)) 
        {   errore = "Errore: il parametro '" + nome + "' è una stringa vuota!";
            return false;
        }
		
	//trova l'ultimo carattere che non è uno spazio
	std::size_t fine = expr.find_last_not_of(" \t\n\r\f\v");
	std::string pulito = expr.substr(0, fine + 1);
        
        try {
            //il metodo stod converte una stringa in un double
            //pos è l'indice che indica l'avanzamento di ogni carattere della stringa da convertire
            //se stod incontra nel suo percorso un carattere non numerico (ad eccezione del punto separatore) si ferma
            //e restituisce l'indice pos a cui si è fermato.
            std::size_t pos = 0;
            double val = std::stod(pulito, &pos);
            if(pos != pulito.size())
            {   errore = "Errore: il parametro '" + nome + "' è una stringa alfanumerica e non numerica!";
                return false;
            }
            if(!std::isfinite(val))
            {   errore = "Errore: il parametro '" + nome + "' non è un numero finito!";
                return false;
            }
            
            out = val;
            return true;
        }
        catch (const std::invalid_argument&)
            {   errore = "Errore: il parametro '" + nome + "' non è un numero!";
                return false;
            }
        catch (const std::out_of_range&)
            {   errore = "Errore: il parametro '" + nome + "' è un numero troppo grande o troppo piccolo!";
                return false;
            }
    }
    
    
    //restituisce false se la stringa non si può convertire in int (in tal caso aggiorna la stringa errore)
    bool parseInt(const std::string& expr, int& out, std::string& errore, const std::string& nome)
    {
        if (stringaVuota(expr)) 
        {   errore = "Errore: il parametro '" + nome + "' è una stringa vuota!";
            return false;
        }
		
	//trova l'ultimo carattere che non è uno spazio
	std::size_t fine = expr.find_last_not_of(" \t\n\r\f\v");
	std::string pulito = expr.substr(0, fine + 1);
        
        try {
            //il metodo stoi converte una stringa in un int
            //pos è l'indice che indica l'avanzamento di ogni carattere della stringa da convertire
            //se stoi incontra nel suo percorso un carattere non numerico (compreso il punto separatore) si ferma
            //e restituisce l'indice pos a cui si è fermato.
            std::size_t pos = 0;
            int val = std::stoi(pulito, &pos);
            if(pos != pulito.size())
            {   errore = "Errore: il parametro '" + nome + "' non è un numero intero!";
                return false;
            }
            
            out = val;
            return true;
        }
        catch (const std::invalid_argument&)
            {   errore = "Errore: il parametro '" + nome + "' non è un numero!";
                return false;
            }
        catch (const std::out_of_range&)
            {   errore = "Errore: il parametro '" + nome + "' è un numero troppo grande o troppo piccolo!";
                return false;
            }
    }
}

//restituisce true se i parametri da stdin o da riga di comando sono validi (false altrimenti)
bool leggiInput(int argc, char* argv[], Config& cfg, std::string& errore)
{
    /*CONTROLLO DI int argc
        se argc==1 significa che prende da stdin; sennò se prende da riga di comando
        devono per forza esserci 11 parametri.*/
    if (argc != 1 && argc != 11)
    {   errore = "Errore: numero di elementi nella riga di comando errato!";
        return false;
    }
    
    //CONTROLLO DI char* argv[]
    if (argc == 1) // <--> se prende da stdin
    {   
        std::string riga;
		
		//controllo la funzione
		if(!std::getline(std::cin, riga) || stringaVuota(riga))
		{	errore = "Errore: espressione mancante o vuota sullo Standard Input!";
			return false;
		}
		cfg.espressione = riga;
		
		//controllo x del punto iniziale
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'x0' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.puntoIniziale.x, errore, "x0"))
            return false;
            
        //controllo y del punto iniziale
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'y0' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.puntoIniziale.y, errore, "y0"))
            return false;
       
        //controllo passo
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'passo' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.passo, errore, "passo"))
            return false;
		if(cfg.passo <= 0) //non è accettato un passo negativo
		{	errore = "Errore: è stato inserito un passo negativo o nullo!";	
			return false;
        }   
		
        //controllo soglia sulla norma del gradiente
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'soglia' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.soglia, errore, "soglia")) 
            return false;    
		if(cfg.soglia <= 0) //non è accettata una soglia negativa
		{	errore = "Errore: è stata inserita una soglia sulla norma del gradiente negativa o nulla!";	
			return false;
        } 
        
        //controllo il numero massimo di aggiornamenti
	    if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'maxAggiornamenti' mancante sullo Standard Input!";
			return false;
		}
        if (!parseInt(riga, cfg.maxAggiornamenti, errore, "maxAggiornamenti"))
			return false;
		if(cfg.maxAggiornamenti <= 0)
		{	errore = "Errore: il numero massimo di aggiornamenti è negativo o nullo!";
			return false;
        } 
            
		//controlla xMin del dominio
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'xMin del dominio' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.dominio.xMin, errore, "xMin del dominio"))
            return false;
            
        //controlla xMax del dominio
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'xMax del dominio' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.dominio.xMax, errore, "xMax del dominio"))
            return false;  
		if(cfg.dominio.xMin >= cfg.dominio.xMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate x del dominio deve essere minore del destro!";
			return false;
		}
            
        //controlla yMin del dominio
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'yMin del dominio' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.dominio.yMin, errore, "yMin del dominio"))
            return false;
            
        //controlla yMax del dominio
		if(!std::getline(std::cin, riga))
		{	errore = "Errore: 'yMax del dominio' mancante sullo Standard Input!";
			return false;
		}
        if (!parseDouble(riga, cfg.dominio.yMax, errore, "yMax del dominio"))
            return false; 
		if(cfg.dominio.yMin >= cfg.dominio.yMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate y del dominio deve essere minore del destro!";
			return false;
		}
    }
    
    else if (argc == 11) // <--> se prende da riga di comando
    {
        //controllo la funzione
        if (stringaVuota(argv[1]))
        {   errore = "Errore: la funzione inserita è una stringa vuota!";
            return false;
        }
        cfg.espressione = argv[1];
        
        //controllo x del punto iniziale
        if (!parseDouble(argv[2], cfg.puntoIniziale.x, errore, "x0"))
            return false;
            
        //controllo y del punto iniziale
        if (!parseDouble(argv[3], cfg.puntoIniziale.y, errore, "y0"))
            return false;
       
        //controllo passo
        if (!parseDouble(argv[4], cfg.passo, errore, "passo"))
            return false;
		if(cfg.passo <= 0) //non è accettato un passo negativo
		{	errore = "Errore: è stato inserito un passo negativo o nullo!";	
			return false;
        }   
		
        //controllo soglia sulla norma del gradiente
        if (!parseDouble(argv[5], cfg.soglia, errore, "soglia")) 
            return false;    
		if(cfg.soglia <= 0) //non è accettata una soglia negativa
		{	errore = "Errore: è stata inserita una soglia sulla norma del gradiente negativa o nulla!";	
			return false;
        } 
        
       //controllo il numero massimo di aggiornamenti
        if (!parseInt(argv[6], cfg.maxAggiornamenti, errore, "maxAggiornamenti"))
			return false;
		if(cfg.maxAggiornamenti <= 0)
		{	errore = "Errore: il numero massimo di aggiornamenti è negativo o nullo!";
			return false;
        } 
            
		//controlla xMin del dominio
        if (!parseDouble(argv[7], cfg.dominio.xMin, errore, "xMin del dominio"))
            return false;
            
        //controlla xMax del dominio
        if (!parseDouble(argv[8], cfg.dominio.xMax, errore, "xMax del dominio"))
            return false;  
		if(cfg.dominio.xMin >= cfg.dominio.xMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate x del dominio deve essere minore del destro!";
			return false;
		}
            
        //controlla yMin del dominio
        if (!parseDouble(argv[9], cfg.dominio.yMin, errore, "yMin del dominio"))
            return false;
            
        //controlla yMax del dominio
        if (!parseDouble(argv[10], cfg.dominio.yMax, errore, "yMax del dominio"))
            return false; 
		if(cfg.dominio.yMin >= cfg.dominio.yMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate y del dominio deve essere minore del destro!";
			return false;
		}
    }
    
    
    return true;
}

//stampa il formato atteso degli input (in caso leggiInput dia false)
void stampaUso(const char* nomeProgramma)
{

}


