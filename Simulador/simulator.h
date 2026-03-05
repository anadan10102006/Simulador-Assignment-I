#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <vector>
#include <string>

#include "memory.h"
#include "registers.h"
#include "cpu.h"
#include "instruction.h"

class Simulator
{

private:
    Memory memory;
    Registers registers;
    CPU cpu;

    std::vector<Instruction> program;

public:
    Simulator();

    void loadProgram(std::string filename);
    void run();
};

#endif