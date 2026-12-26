// Autore: Dillon Dias

#ifndef DISCESA_H
#define DISCESA_H

#include <vector>

#include "funzione.h"
#include "tipi.h"

// Motivi di arresto dell'algoritmo
enum class EsitoDiscesa {
    SogliaRaggiunta,
    MaxAggiornamenti,
    ErroreValutazione
};

struct RisultatoDiscesa {
    // Primo elemento: punto di partenza
    // Elementi intermedi: tutti i passi visitati
    // Ultimo elemento: punto finale (minimo trovato o punto di arresto)
    std::vector<Vertex> traiettoria;
    int aggiornamenti;
    EsitoDiscesa esito;
};

// Esegue l'algoritmo di discesa del gradiente con i parametri in cfg,
// stampa l'output su terminale e salva tutti i vertici attraversati.
RisultatoDiscesa eseguiDiscesa(const Funzione& f, const Config& cfg, double h = 1e-5);

#endif

