//Autore: Marco Pastore
/*  N.B.: ho gestito sia l'input da stdin sia quello da riga di comando perché in punti diversi la traccia
		  fa riferimento a entrambe le modalità */
		 
#include "input_cli.h"
#include <string>
#include <stdexcept>  
#include <cmath>
#include <iostream> 
#include <cstddef>

namespace
{
	const std::string spaziBianchi = " \t\n\r\f\v";
    
	//rimuove spazi bianchi iniziali/finali da una stringa
	std::string trim(const std::string& str)
	{
		std::size_t inizio = str.find_first_not_of(spaziBianchi);
		
		if (inizio == std::string::npos)
			return "";
		
		std::size_t fine = str.find_last_not_of(spaziBianchi);
		
		return str.substr(inizio, fine - inizio + 1);
	}
	
	//legge una riga da standard input e restituisce false se l'input finisce prima (errore)
	bool leggiRiga(std::string& riga, const std::string& nome, std::string& errore)
	{
		if (!std::getline(std::cin, riga))
		{	errore = "Errore: '" + nome + "' mancante sullo Standard Input!";
			return false;
		}
		return true;
	}
	
    //restituisce false se la stringa non si può convertire in double (in tal caso aggiorna la stringa errore)
	//altrimenti converte in double e restituisce true
    bool parseDouble(const std::string& expr, double& out, std::string& errore, const std::string& nome)
    {
		std::string pulito = trim(expr);
        if (pulito.empty()) 
        {   errore = "Errore: il parametro '" + nome + "' è una stringa vuota!";
            return false;
        }
		
        std::size_t pos = 0;
		double val = 0.0;
		try {
           // std::stod converte la stringa in double e scrive in pos l'indice del primo carattere non convertito
		   // (accetta spazi iniziali, segno, punto decimale, notazione scientifica, inf/nan) 
            val = std::stod(pulito, &pos);
        }
        catch (const std::invalid_argument&)
            {   errore = "Errore: il parametro '" + nome + "' non è un numero!";
                return false;
            }
        catch (const std::out_of_range&)
            {   errore = "Errore: il parametro '" + nome + "' è un numero fuori dall'intervallo rappresentabile!";
                return false;
            }
			
		if (pos != pulito.size())
        {   errore = "Errore: il parametro '" + nome + "' usa caratteri non validi (ricorda che il separatore decimale è il punto)!";
            return false;
        }
        if (!std::isfinite(val))
        {   errore = "Errore: il parametro '" + nome + "' non è un numero finito!";
            return false;
        }
            
        out = val;
        return true;	
    }
    
    
    //restituisce false se la stringa non si può convertire in int (in tal caso aggiorna la stringa errore)
	//altrimenti converte in int e restituisce true
    bool parseInt(const std::string& expr, int& out, std::string& errore, const std::string& nome)
    {
		std::string pulito = trim(expr);
        if (pulito.empty()) 
        {   errore = "Errore: il parametro '" + nome + "' è una stringa vuota!";
            return false;
        }
		
		std::size_t pos = 0;
		int val = 0;
		
        try {
            // std::stoi converte la stringa in int e scrive in pos l'indice del primo carattere non convertito
			// (accetta spazi iniziali e segno; si ferma su punto decimale o altri caratteri non numerici)
            val = std::stoi(pulito, &pos);
        }
        catch (const std::invalid_argument&)
            {   errore = "Errore: il parametro '" + nome + "' non è un numero!";
                return false;
            }
        catch (const std::out_of_range&)
            {   errore = "Errore: il parametro '" + nome + "' è un numero troppo grande o troppo piccolo!";
                return false;
            }
			
		if (pos != pulito.size())
            {   errore = "Errore: il parametro '" + nome + "' non è un numero intero!";
                return false;
            }
            
        out = val;
        return true;
    }
	
	//Per stdin, chiede un input finché non ne viene inserito uno valido. Restituisce true se l'utente ha inserito un valore valido.
	//fa anche il controllo che il numero inserito, una volta appurato che è un numero, rispetti le condizioni di esistenza del suo parametro
	//se restituisce false e la stringa "errore" è vuota significa che l'utente ha deciso di uscire da stdin
	bool chiediDouble(const std::string& prompt, const std::string& nome, double& out, double minEscluso,
					  bool haMin, std::string& errore)
	{
		std::string riga;
		bool continua = true;
		
		//il ciclo continua finché non viene inserito un input valido
		while(continua)
		{
			std::cout << prompt;
			if (!leggiRiga(riga, nome, errore))
				return false;
			
			std::string rigaTrim = trim(riga); //tolgo spazi bianchi da riga per fare il controllo del carattere sentinella
								               //così che anche 'q'/'Q' con spazi davanti/dietro sia valido come comando di stop.
			if (rigaTrim == "q" || rigaTrim == "Q") //'q'/'Q' è un carattere sentinella che l'utente deve inserire per finire.
			{	errore.clear(); //svuoto errore così il main capisce che l'utente ha scelto di uscire
				return false;
			}
			
			if (!parseDouble(rigaTrim, out, errore, nome))
			{	std::cerr << "  " << errore << " Riprova (o scrivi 'q' per uscire).\n";
			}
			else if (haMin && out <= minEscluso) //controllo di condizioni di esistenza del parametro (se necessario ovvero se haMin è true)
			{	std::cerr << "  Errore: '" << nome << "' deve essere > " << minEscluso
					      << ". Riprova (o scrivi 'q' per uscire).\n";
			}
			else 
				continua = false;
		}
		
		errore.clear(); //se restituisce true la stringa errore deve essere vuota
		return true;
	}				  

	//Per stdin. Restituisce true se l'utente ha inserito un valore valido
	//fa anche il controllo che il numero inserito, una volta appurato che è un numero, rispetti le condizioni di esistenza del suo parametro
	//se restituisce false e la stringa "errore" è vuota significa che l'utente ha deciso di uscire da stdin
	bool chiediInt(const std::string& prompt, const std::string& nome, int& out, std::string& errore)
	{	
		std::string riga;
		bool continua = true;
		
		//il ciclo continua finché non viene inserito un input valido
		while(continua)
		{
			std::cout << prompt;
			if (!leggiRiga(riga, nome, errore))
				return false;
				
			std::string rigaTrim = trim(riga); //tolgo spazi bianchi da riga per fare il controllo del carattere sentinella
												  //così che anche 'q'/'Q' con spazi davanti/dietro sia valido come comando di stop.				
			if (rigaTrim == "q" || rigaTrim == "Q")//'q'/'Q' è un carattere sentinella che l'utente deve inserire per finire.
			{	errore.clear();//svuoto errore così il main capisce che l'utente ha scelto di uscire
				return false;
			}
				
			if (!parseInt(rigaTrim, out, errore, nome))
			{	std::cerr << "  " << errore << " Riprova (o scrivi 'q' per uscire).\n";
			}
			else if (out <= 0) //controllo di condizioni di esistenza del parametro 
			{	std::cerr << "  Errore: '" << nome << "' deve essere > 0. Riprova (o scrivi 'q' per uscire).\n";
			}
				
			else
				continua = false;
		}
		
		errore.clear(); //se restituisce true la stringa errore deve essere vuota
		return true;
	}	
	/*N.B.: chiediInt(...), al contrario di chiediDouble(...), non ha bisogno del parametro bool haMin (e quindi anche del numero minEscluso) 
			perché viene usato solo per controllare la validità di maxAggiornamenti e quindi deve fare sempre e solo il controllo maxAggiornamenti > 0	
	*/
}	

//legge e valida i parametri da stdin o da riga di comando salvandoli in cfg; restituisce true se sono validi, false altrimenti (aggiornando la stringa errore)
//se restituisce false e la stringa "errore" è vuota significa che l'utente ha deciso di uscire da stdin con il comando 'q'/'Q'
bool leggiInput(int argc, char* argv[], Config& cfg, std::string& errore)
{
	errore.clear();
	
    /*CONTROLLO DI int argc
       se argc==1 significa che prende da stdin; sennò se prende da riga di comando
       devono per forza esserci 11 elementi.*/
    if (argc != 1 && argc != 11)
    {   errore = "Errore: numero di elementi nella riga di comando errato!\nAttesi 10 argomenti, oppure 0 per la modalità interattiva.";
        return false;
    }
    
    if (argc == 1) // <--> prende da stdin
    {   
        std::cout << "Modalità interattiva (inserisci 'q' per uscire).\n";
		std::string riga;
		
		//controllo l'espressione
		bool continua = true;
		while (continua) //il ciclo continua finché non viene inserito un input valido
		{
			std::cout << "Inserisci l'espressione: ";
			if (!leggiRiga(riga, "espressione", errore))
				return false;
			
			std::string rigaTrim = trim(riga);
			if (rigaTrim == "q" || rigaTrim == "Q")//'q'/'Q' è un carattere sentinella che l'utente deve inserire per finire.
			{	errore.clear();//svuoto errore così il main capisce che l'utente ha scelto di uscire
				return false;
			}
			else if (rigaTrim.empty())
			{	std::cerr << "  Errore: 'espressione' vuota! Riprova (o scrivi 'q' per uscire).\n";
			}
			else 
			{	cfg.espressione = rigaTrim;
				continua = false;
			}
		}
		
		//controllo x punto iniziale
		if (!chiediDouble("x0: ", "x0", cfg.puntoIniziale.x, 0.0, false, errore)) 
			return false;
		
		//controllo y punto iniziale
		if (!chiediDouble("y0: ", "y0", cfg.puntoIniziale.y, 0.0, false, errore)) 
			return false;
		
		//controllo passo
		if (!chiediDouble("passo (> 0): ", "passo", cfg.passo, 0.0, true, errore)) 
			return false;
		
		//controllo soglia
		if (!chiediDouble("soglia (> 0): ", "soglia", cfg.soglia, 0.0, true, errore)) 
			return false;
		
		//controllo maxAggiornamenti
		if (!chiediInt("maxAggiornamenti (> 0): ", "maxAggiornamenti", cfg.maxAggiornamenti, errore)) 
			return false;
		
		//Dominio x (richiede xMin < xMax)
		if (!chiediDouble("xMin del dominio: ", "xMin del dominio", cfg.dominio.xMin, 0.0, false, errore)) 
			return false;
		if (!chiediDouble("xMax del dominio (> xMin): ", "xMax del dominio", cfg.dominio.xMax, cfg.dominio.xMin, true, errore)) 
			return false;

		//Dominio y (richiede yMin < yMax)
		if (!chiediDouble("yMin del dominio: ", "yMin del dominio", cfg.dominio.yMin, 0.0, false, errore)) 
			return false;
		if (!chiediDouble("yMax del dominio (> yMin): ", "yMax del dominio", cfg.dominio.yMax, cfg.dominio.yMin, true, errore)) 
			return false;
    }
    
    else // caso in cui argc==11 e quindi prende da riga di comando
    {
        //controllo la funzione
		std::string trimFunzione = trim(argv[1]);
        if (trimFunzione.empty())
        {   errore = "Errore: la funzione inserita è una stringa vuota!";
            return false;
        }
        cfg.espressione = trimFunzione;
        
        //controllo x del punto iniziale
        if (!parseDouble(argv[2], cfg.puntoIniziale.x, errore, "x0"))
            return false;
            
        //controllo y del punto iniziale
        if (!parseDouble(argv[3], cfg.puntoIniziale.y, errore, "y0"))
            return false;
       
        //controllo passo
        if (!parseDouble(argv[4], cfg.passo, errore, "passo"))
            return false;
		if (cfg.passo <= 0.0) 
		{	errore = "Errore: è stato inserito un passo negativo o nullo!";	
			return false;
        }   
		
        //controllo soglia sulla norma del gradiente
        if (!parseDouble(argv[5], cfg.soglia, errore, "soglia")) 
            return false;    
		if (cfg.soglia <= 0.0) 
		{	errore = "Errore: è stata inserita una soglia sulla norma del gradiente negativa o nulla!";	
			return false;
        } 
        
       //controllo il numero massimo di aggiornamenti
        if (!parseInt(argv[6], cfg.maxAggiornamenti, errore, "maxAggiornamenti"))
			return false;
		if (cfg.maxAggiornamenti <= 0)
		{	errore = "Errore: il numero massimo di aggiornamenti è negativo o nullo!";
			return false;
        } 
            
		//controllo xMin del dominio
        if (!parseDouble(argv[7], cfg.dominio.xMin, errore, "xMin del dominio"))
            return false;
            
        //controllo xMax del dominio
        if (!parseDouble(argv[8], cfg.dominio.xMax, errore, "xMax del dominio"))
            return false;  
		if (cfg.dominio.xMin >= cfg.dominio.xMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate x del dominio deve essere minore del destro!";
			return false;
		}
            
        //controllo yMin del dominio
        if (!parseDouble(argv[9], cfg.dominio.yMin, errore, "yMin del dominio"))
            return false;
            
        //controllo yMax del dominio
        if (!parseDouble(argv[10], cfg.dominio.yMax, errore, "yMax del dominio"))
            return false; 
		if (cfg.dominio.yMin >= cfg.dominio.yMax)
		{	errore = "Errore: l'estremo sinistro delle coordinate y del dominio deve essere minore del destro!";
			return false;
		}
    }  
    
    return true;
}

//stampa il formato atteso degli input (in caso leggiInput dia false con errore non vuoto)
void stampaUso(const char* nomeProgramma)
{
    std::cerr << "Uso:\n"
              << "  " << nomeProgramma << " \"<expr>\" <x0> <y0> <passo> <soglia> <maxAggiornamenti> <xMin> <xMax> <yMin> <yMax>\n"
			  << "(Nota: racchiudi l'espresisone tra virgolette o tra apici singoli.)\n"
              << "  	oppure\n"
              << "  " << nomeProgramma << "  (legge i 10 parametri uno per riga da stdin)\n";
}

/* N.B.: avrei potuto mettere le condizioni di esistenza dei vari parametri - una volta appurato che sono int/double - in un'unica funzione
		 dentro il namespace anonimo per evitare ripetizioni di codice. Tuttavia, qualora l'utente usasse stdin, prima della segnalazione 
		 dell'errore dovrebbe scrivere tutti i campi, anche se magari il campo sbagliato è uno dei primi.
*/
