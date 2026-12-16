#include "expressionBinaire.hh"
#include <cmath>

ExpressionBinaire::ExpressionBinaire(ExpressionPtr gauche, ExpressionPtr droite, OperateurBinaire op):
    _gauche(gauche), _droite(droite), _op(op) {

}

double ExpressionBinaire::calculer(const Contexte& contexte) const {
    double gauche = _gauche->calculer(contexte), droite = _droite->calculer(contexte);
    switch (_op) {
        case OperateurBinaire::plus: return gauche + droite;
        case OperateurBinaire::moins: return gauche - droite;
        case OperateurBinaire::divise:
            if (droite == 0.0) {
                throw std::domain_error("division par zéro");
            }
            return gauche / droite;
        case OperateurBinaire::multiplie: return gauche * droite;
        case OperateurBinaire::pow: return std::pow(gauche, droite);
        case OperateurBinaire::AND : return gauche && droite;
        case OperateurBinaire::OR : return gauche || droite;
        case OperateurBinaire::XOR : return (bool)gauche ^ (bool)droite;
        case OperateurBinaire::LESS : return gauche < droite;
        case OperateurBinaire::GREATER : return gauche > droite;
        case OperateurBinaire::LESS_EQUAL : return gauche <= droite;
        case OperateurBinaire::GREATER_EQUAL : return gauche >= droite;
        case OperateurBinaire::EQUAL : return gauche == droite;
        case OperateurBinaire::NOT_EQUAL : return gauche != droite;
        default: return 0;
    }
}
