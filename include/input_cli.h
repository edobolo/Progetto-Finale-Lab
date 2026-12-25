//Autore: Marco Pastore

#ifndef INPUT_CLI_H
#define INPUT_CLI_H

#include <string>
#include "tipi.h"

//legge e valida i parametri da stdin o da riga di comando salvandoli in cfg; 
//restituisce true se sono validi, false altrimenti (aggiornando la stringa errore)
bool leggiInput(int argc, char* argv[], Config& cgf, std::string& errore);

//stampa il formato atteso degli input (in caso leggiInput dia false)
void stampaUso(const char* nomeProgramma);

#endif
