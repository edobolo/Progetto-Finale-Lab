//Autore: Marco Pastore

#ifndef INPUT_CLI_H
#define INPUT_CLI_H

#include <string>
#include "tipi.h"

//restituisce true se i parametri da stdin o da riga di comando sono validi (false altrimenti)
bool leggiInput(int argc, char* argv[], Config& cgf, std::string& errore);

//stampa il formato atteso degli input (in caso leggiInput dia false)
void stampaUso(const char* nomeProgramma);

#endif
