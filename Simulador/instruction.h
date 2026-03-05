#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>

class Instruction
{

public:
    std::string opcode;
    std::string op1;
    std::string op2;
    std::string op3;

    Instruction();
    Instruction(std::string opcode, std::string op1, std::string op2, std::string op3);
};

#endif
