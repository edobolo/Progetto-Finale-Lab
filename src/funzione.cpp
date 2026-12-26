// Autore: Dillon Dias

#include "funzione.h"

#include <cmath>
#include <limits>

Funzione::Funzione()
    : x_(0.0), y_(0.0), valida_(false), errore_() {
    // Registriamo le variabili indipendenti x e y nella symbol table di ExprTk
    symbol_table_.add_variable("x", x_);
    symbol_table_.add_variable("y", y_);
    // Abilitiamo anche le costanti standard (es. pi)
    symbol_table_.add_constants();

    // Colleghiamo la symbol table all'oggetto expression
    expression_.register_symbol_table(symbol_table_);
}

bool Funzione::impostaEspressione(const std::string& espressione) {
    if (espressione.empty()) {
        valida_ = false;
        errore_ = "Espressione vuota.";
        return false;
    }

    exprtk::parser<double> parser;
    if (!parser.compile(espressione, expression_)) {
        valida_ = false;
        errore_ = parser.error();
        return false;
    }

    valida_ = true;
    errore_.clear();
    return true;
}

bool Funzione::eValida() const {
    return valida_;
}

std::string Funzione::ultimoErrore() const {
    return errore_;
}

double Funzione::valuta(double x, double y) const {
    const double nan = std::numeric_limits<double>::quiet_NaN();

    if (!valida_ || !std::isfinite(x) || !std::isfinite(y)) {
        return nan;
    }

    // Aggiorniamo x_ e y_ (mutable): ExprTk legge i valori da questi indirizzi
    x_ = x;
    y_ = y;

    const double risultato = expression_.value();
    if (!std::isfinite(risultato)) {
        return nan;
    }

    return risultato;
}

Gradiente Funzione::calcolaGradiente(double x, double y, double h) const {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const Gradiente invalido = {nan, nan, false};

    if (!valida_ || !std::isfinite(x) || !std::isfinite(y) ||
        !std::isfinite(h) || h <= 0.0) {
        return invalido;
    }

    //differenza centrata:
    // df/dx ~= (f(x+h, y) - f(x-h, y)) / (2h)
    // df/dy ~= (f(x, y+h) - f(x, y-h)) / (2h)
    const double f_x_piu  = valuta(x + h, y);
    const double f_x_meno = valuta(x - h, y);
    const double f_y_piu  = valuta(x, y + h);
    const double f_y_meno = valuta(x, y - h);

    if (!std::isfinite(f_x_piu) || !std::isfinite(f_x_meno) ||
        !std::isfinite(f_y_piu) || !std::isfinite(f_y_meno)) {
        return invalido;
    }

    const double df_dx = (f_x_piu - f_x_meno) / (2.0 * h);
    const double df_dy = (f_y_piu - f_y_meno) / (2.0 * h);

    if (!std::isfinite(df_dx) || !std::isfinite(df_dy)) {
        return invalido;
    }

    return {df_dx, df_dy, true};
}

