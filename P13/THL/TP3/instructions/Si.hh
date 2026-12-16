#pragma once

#include <string>

#include "expression.hh"
#include "instruction.hh"

class Si : public Instruction {
public:
    Si(ExpressionPtr si, InstructionPtr sinon, InstructionPtr alors);
    void executer(Contexte& contexte) const override;

private:
    ExpressionPtr _si;
    InstructionPtr _sinon;
    InstructionPtr _alors;
};
