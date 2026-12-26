// Autore: Dillon Dias

#include "discesa.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

namespace {

// Larghezze fisse delle 5 colonne (totale = 66 caratteri)
const int W_K = 6;
const int W_X = 14;
const int W_Y = 14;
const int W_F = 16;
const int W_NORM = 16;
const int LARGHEZZA_TABELLA = W_K + W_X + W_Y + W_F + W_NORM + 4; //+4 per gli spazi tra le colonne

double calcolaNorma(const Gradiente& g) {
    if (!g.valid) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return std::sqrt(g.df_dx * g.df_dx + g.df_dy * g.df_dy);
}

void stampaIntestazione() {
    std::cout << std::right
              << std::setw(W_K) << "k" << " "
              << std::setw(W_X) << "x" << " "
              << std::setw(W_Y) << "y" << " "
              << std::setw(W_F) << "f(p_k)" << " "
              << std::setw(W_NORM) << "||grad_f||" << "\n"
              << std::string(LARGHEZZA_TABELLA, '-') << "\n";
}

void stampaValori(int k, double x, double y, double eval_pk, double norm) {
    // std::defaultfloat usa formato normale per numeri normali
    // e passa da solo alla notazione scientifica per numeri molto grandi/piccoli
	std::cout << std::right << std::defaultfloat << std::setprecision(6)
              << std::setw(W_K) << k << " "
              << std::setw(W_X) << x << " "
              << std::setw(W_Y) << y << " "
              << std::setw(W_F) << eval_pk << " "
              << std::setw(W_NORM) << norm << "\n";
}

} 

RisultatoDiscesa eseguiDiscesa(const Funzione& f, const Config& cfg, double h) {
    RisultatoDiscesa ris;
    ris.aggiornamenti = 0;
    ris.esito = EsitoDiscesa::MaxAggiornamenti;

    // Salviamo lo stato iniziale di std::cout per ripristinarlo a fine tabella
    const std::ios::fmtflags vecchiFlag = std::cout.flags();
    const std::streamsize vecchiaPrecisione = std::cout.precision();

    double x = cfg.puntoIniziale.x;
    double y = cfg.puntoIniziale.y;
    double z = f.valuta(x, y);

    Gradiente grad = f.calcolaGradiente(x, y, h);
    double norm = calcolaNorma(grad);

    if (std::isfinite(x) && std::isfinite(y) && std::isfinite(z)) {
        ris.traiettoria.push_back({x, y, z, true});
    }

    stampaIntestazione();
    
    //flag per il for dopo
    bool continua = std::isfinite(x) && std::isfinite(y) && std::isfinite(z) &&
                    grad.valid && std::isfinite(norm) && (norm >= cfg.soglia);

    int k = 0;
    for (k = 0; k < cfg.maxAggiornamenti && continua; ++k) {
        if (k % 10 == 0) {
            stampaValori(k, x, y, z, norm);
        }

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

    // Riga di separazione e stampa dello stato finale p_E
    std::cout << std::string(LARGHEZZA_TABELLA, '-') << "\n";
    std::cout << "Stato finale (p_E):\n";
    stampaValori(k, x, y, z, norm);
    std::cout << std::string(LARGHEZZA_TABELLA, '-') << "\n";

    // Ripristiniamo la formattazione standard di std::cout prima dei messaggi testuali
    std::cout.flags(vecchiFlag);
    std::cout.precision(vecchiaPrecisione);

    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z) ||
        !grad.valid || !std::isfinite(norm)) {
        ris.esito = EsitoDiscesa::ErroreValutazione;
        std::cout << "Terminato: l'algoritmo è uscito dal dominio o è andato in divergenza (overflow/NaN).\n";
    } else if (norm < cfg.soglia) {
        ris.esito = EsitoDiscesa::SogliaRaggiunta;
        std::cout << "Terminato: la norma del gradiente è inferiore alla soglia T = " << cfg.soglia << ".\n";
    } else {
        ris.esito = EsitoDiscesa::MaxAggiornamenti;
        std::cout << "Terminato: è stato raggiunto il numero massimo di aggiornamenti N = "
                  << cfg.maxAggiornamenti << ".\n";
    }

    return ris;
}

