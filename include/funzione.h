// Autore: Dillon Dias

#ifndef FUNZIONE_H
#define FUNZIONE_H

#include "exprtk.hpp"
#include <string>

struct Gradiente {
    double df_dx;
    double df_dy;
    bool valid;
};

class Funzione {
public:
    Funzione();

    // Vietiamo la copia: ExprTk salva gli indirizzi in memoria di x_ e y_
    Funzione(const Funzione&) = delete;
    Funzione& operator=(const Funzione&) = delete;

    // Fa il parsing dell'espressione (es. "x^2 + y^2"). Ritorna false se invalida.
    bool impostaEspressione(const std::string& espressione);

    bool eValida() const;
    std::string ultimoErrore() const;

    // Valuta f(x, y). Ritorna NaN se non valida o se il risultato non e finito.
    double valuta(double x, double y) const;

    // Calcola il gradiente numerico con regola centrata (h = 1e-5)
    Gradiente calcolaGradiente(double x, double y, double h = 1e-5) const;

private:
    // mutable permette di aggiornare x_ e y_ dentro valuta() anche se il metodo e const
    mutable double x_;
    mutable double y_;

    exprtk::symbol_table<double> symbol_table_;
    exprtk::expression<double> expression_;

    bool valida_;
    std::string errore_;
};

#endif 


