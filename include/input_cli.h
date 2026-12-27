//Autore: Marco Pastore

#ifndef INPUT_CLI_H
#define INPUT_CLI_H

#include <string>
#include "tipi.h"

//legge e valida i parametri da stdin o da riga di comando salvandoli in cfg; restituisce true se sono validi, false altrimenti (aggiornando la stringa errore)
//se restituisce false e la stringa "errore" è vuota significa che l'utente ha deciso di uscire da stdin con il comando 'q'/'Q'
bool leggiInput(int argc, char* argv[], Config& cfg, std::string& errore);

//stampa il formato atteso degli input (in caso leggiInput dia false)
void stampaUso(const char* nomeProgramma);

#endif
