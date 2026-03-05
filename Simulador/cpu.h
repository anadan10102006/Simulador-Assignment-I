#ifndef CPU_H
#define CPU_H

#include "memory.h"
#include "registers.h"
#include "instruction.h"

class CPU
{

private:
    Memory *memory;
    Registers *reg;

    int getAddress(std::string d);

public:
    CPU(Memory *memory, Registers *reg);

    void execute(Instruction inst);
};

#endif