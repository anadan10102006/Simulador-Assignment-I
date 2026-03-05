#include "simulator.h"
#include <fstream>
#include <sstream>

Simulator::Simulator() : cpu(&memory, &registers)
{
}


void Simulator::loadProgram(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) return; 

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string op, a, b, c;
        ss >> op >> a >> b >> c;

        if (op == "SET")
        {
            int addr = std::stoi(a.substr(1));
            int value = std::stoi(b);
            memory.write(addr, value);
        }
        else if (op == "END")
        {
            program.push_back(Instruction(op, "", "", "")); 
        }
        else if (!op.empty())
        {
            program.push_back(Instruction(op, a, b, c));
        }
    }
}

void Simulator::run()
{

    while (registers.ICR < program.size())
    {

        Instruction inst = program[registers.ICR];

        cpu.execute(inst);

        registers.ICR++;
    }
}