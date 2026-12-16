#include "Si.hh"

#include <utility>
#include <iostream>

Si::Si(ExpressionPtr si, InstructionPtr sinon, InstructionPtr alors)
    : _si(std::move(si))
    , _sinon(std::move(sinon))
    , _alors(std::move(alors))
{}

void Si::executer(Contexte& contexte) const {
    const double si = _si->calculer(contexte);
    if(si>0) {
        _alors->executer(contexte);
    } else {
        _sinon->executer(contexte);
    }
}
