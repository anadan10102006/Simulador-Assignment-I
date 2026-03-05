#include "instruction.h"

Instruction::Instruction()
{
    opcode = "";
    op1 = "";
    op2 = "";
    op3 = "";
}

Instruction::Instruction(std::string opcode, std::string op1, std::string op2, std::string op3)
{
    this->opcode = opcode;
    this->op1 = op1;
    this->op2 = op2;
    this->op3 = op3;
}