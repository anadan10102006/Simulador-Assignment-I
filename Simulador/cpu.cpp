#include "cpu.h"
#include <iostream>

CPU::CPU(Memory *memory, Registers *reg)
{
    this->memory = memory;
    this->reg = reg;
}

int CPU::getAddress(std::string d)
{
    if (d[0] == 'D')
        return stoi(d.substr(1));

    return -1;
}

void CPU::execute(Instruction inst)
{

    // -------- LDR --------
    // Load the value in D3 memory address and puts in accumulator register

    if (inst.opcode == "LDR")
    {
        int addr = getAddress(inst.op1);

        reg->MAR = addr;
        reg->MDR = memory->read(addr);

        reg->ACC = reg->MDR;
    }

    // -------- ADD caso 1 --------
    // ADD D1 NULL NULL

    else if (inst.opcode == "ADD" && inst.op2 == "NULL")
    {
        int addr = getAddress(inst.op1);

        reg->MAR = addr;
        reg->MDR = memory->read(addr);

        reg->ACC += reg->MDR;
    }

    // -------- ADD caso 2 --------
    // ADD D1 D3 NULL

    else if (inst.opcode == "ADD" && inst.op3 == "NULL")
    {
        int addr1 = getAddress(inst.op1);
        int addr2 = getAddress(inst.op2);

        int val1 = memory->read(addr1);
        int val2 = memory->read(addr2);

        reg->ACC = val1 + val2;
    }

    // -------- ADD caso 3 --------
    // ADD D1 D3 D4

    else if (inst.opcode == "ADD")
    {
        int addr1 = getAddress(inst.op1);
        int addr2 = getAddress(inst.op2);
        int addr3 = getAddress(inst.op3);

        int val1 = memory->read(addr1);
        int val2 = memory->read(addr2);

        int result = val1 + val2;

        memory->write(addr3, result);
    }

    // ----- INC: Es incremenetar el valor de memoria en 1. ----
    // INC D3 NULL NULL = Memory[D3] = Memory[D3] + 1

    else if (inst.opcode == "INC")
    {
        int addr = getAddress(inst.op1);

        reg->MAR = addr;
        reg->MDR = memory->read(addr);

        reg->MDR = reg->MDR + 1;

        memory->write(addr, reg->MDR);
    }

    // ---- DEC: Decrementar el valor de memoria en 1.--
    // DEC D3 NULL NULL --> Memory[D3] = Memory[D3] - 1

    else if (inst.opcode == "DEC")
    {
        int addr = getAddress(inst.op1);

        reg->MAR = addr;
        reg->MDR = memory->read(addr);

        reg->MDR = reg->MDR - 1;

        memory->write(addr, reg->MDR);
    }

    // ----- STR: Guardar el valor del acumulardor en la meoria.
    // EJ: STR D3 NULL NULL --> Memory[D3] = ACC

    else if (inst.opcode == "STR")
    {
        int addr = getAddress(inst.op1);

        reg->MAR = addr;
        reg->MDR = reg->ACC;

        memory->write(addr, reg->MDR);
    }

    // ---- SHW: Mostrar valores de memoria o de registros.
    // ---- Por ejemplo, mostrar valor de: D2, ACC, ICR, MAR, MDR, UC.

    else if (inst.opcode == "SHW")
    {
        if (inst.op1 == "ACC")
            std::cout << reg->ACC << std::endl;

        else if (inst.op1 == "ICR")
            std::cout << reg->ICR << std::endl;

        else if (inst.op1 == "MAR")
            std::cout << reg->MAR << std::endl;

        else if (inst.op1 == "MDR")
            std::cout << reg->MDR << std::endl;

        else if (inst.op1 == "UC")
            std::cout << "Control Unit Active" << std::endl;

        else
        {
            int addr = getAddress(inst.op1);
            std::cout << memory->read(addr) << std::endl;
        }
    }

    // ----- PAUSE: Detener la ejecución hasta q se presione enter.
    else if (inst.opcode == "PAUSE")
    {
        std::cout << "Execution paused. Press ENTER to continue...";
        std::cin.get();
    }
}