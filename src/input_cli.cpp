//Autore: Marco Pastore

#include "input_cli.h"

bool stringaVuota(char* expr)
{
    if (!expr) return true;
    return std::string_view(expr).find_first_not_of(" \t\n\r\f\v") == std::string_view::npos;
}

//restituisce true se i parametri da stdin o da riga di comando sono validi (false altrimenti)
bool leggiInput(int argc, char* argv[], Config& cfg, std::string& errore)
{
    /*CONTROLLO DI int agrc
        se argc==1 significa che prende da stdin; sennò se prende da riga di comando
        devono per forza esserci 11 parametri.*/
    if (argc != 1 && argc != 11))
    {   errore = "Numero elementi nella riga di comando errato!";
        return false;
    }
    
    //CONTROLLO DI char* argv[]
    if (argc == 1) // <--> se prende da stdin
    {   
        
    }
    
    else if (argc == 11) // <--> se prende da riga di comando
    {
        //controllo la funzione
        if (stringaVuota(argv[1])
        {   errore = "la funzione inserita è una stringa vuota!";
            return false;
        }
        
        //controllo x del punto iniziale
        
    }
    
    
    return false;
}

//stampa il formato atteso degli input (in caso leggiInput dia false)
void stampaUso(const char* nomeProgramma)
{

}


