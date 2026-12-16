#pragma once

#include "contexte.hh"
#include "instruction.hh"

class Driver {
public:
    void initProgram(InstructionPtr programme);
    void executer();

private:
    Contexte _variables;
    InstructionPtr _programme;
};