// Autore: Dillon Dias

#include "discesa.h"

#include <cmath>
#include <iostream>
#include <limits>

namespace {

// Funzioni di supporto interne a questo file
double calcolaNorma(const Gradiente& g) {
    if (!g.valid) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return std::sqrt(g.df_dx * g.df_dx + g.df_dy * g.df_dy);
}

void stampaValori(int k, double x, double y, double eval_pk, double norm) {
    std::cout << "Iterazione: " << k
              << ", p_k(" << x << ", " << y << ")"
              << ", f(p_k) = " << eval_pk
              << ", ||grad_f(p_k)|| = " << norm << "\n";
}

} 

RisultatoDiscesa eseguiDiscesa(const Funzione& f, const Config& cfg, double h) {
    RisultatoDiscesa ris;
    ris.aggiornamenti = 0;
    ris.esito = EsitoDiscesa::MaxAggiornamenti;

    double x = cfg.puntoIniziale.x;
    double y = cfg.puntoIniziale.y;
    double z = f.valuta(x, y);

    Gradiente grad = f.calcolaGradiente(x, y, h);
    double norm = calcolaNorma(grad);

    // Salviamo il punto di partenza nella traiettoria se e un vertice finito
    if (std::isfinite(x) && std::isfinite(y) && std::isfinite(z)) {
        ris.traiettoria.push_back({x, y, z, true});
    }
	
    // Flag per il for dopo
    bool continua = std::isfinite(x) && std::isfinite(y) && std::isfinite(z) &&
                    grad.valid && std::isfinite(norm) && (norm >= cfg.soglia);

    int k = 0;
    for (k = 0; k < cfg.maxAggiornamenti && continua; ++k) {
        // Stampa ogni 10 iterazioni (come nel progetto intermedio)
        if (k % 10 == 0) {
            stampaValori(k, x, y, z, norm);
        }

        // Passo nella direzione opposta al gradiente: p_{k+1} = p_k - passo * grad_f(p_k)
        x = x - cfg.passo * grad.df_dx;
        y = y - cfg.passo * grad.df_dy;

        z = f.valuta(x, y);
        grad = f.calcolaGradiente(x, y, h);
        norm = calcolaNorma(grad);

        if (std::isfinite(x) && std::isfinite(y) && std::isfinite(z)) {
            ris.traiettoria.push_back({x, y, z, true});
        }

        continua = std::isfinite(x) && std::isfinite(y) && std::isfinite(z) &&
                   grad.valid && std::isfinite(norm) && (norm >= cfg.soglia);
    }

    ris.aggiornamenti = k;

    // Stampa sempre lo stato finale (anche se k non e multiplo di 10)
    std::cout << "--- Stato finale (p_E) ---\n";
    stampaValori(k, x, y, z, norm);

    // Determina e stampa il motivo dell'arresto
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
        !grad.valid || !std::isfinite(norm)) {
        ris.esito = EsitoDiscesa::ErroreValutazione;
        std::cout << "Terminato: l'algoritmo e uscito dal dominio o e andato in divergenza (overflow/NaN).\n";
    } else if (norm < cfg.soglia) {
        ris.esito = EsitoDiscesa::SogliaRaggiunta;
        std::cout << "Terminato: la norma del gradiente e inferiore alla soglia T = " << cfg.soglia << ".\n";
    } else {
        ris.esito = EsitoDiscesa::MaxAggiornamenti;
        std::cout << "Terminato: e stato raggiunto il numero massimo di aggiornamenti N = "
                  << cfg.maxAggiornamenti << ".\n";
    }

    return ris;
}

