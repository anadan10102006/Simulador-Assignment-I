#include "memory.h"

Memory::Memory()
{

    for (int i = 0; i < 100; i++)
        mem[i] = 0;
}

void Memory::write(int address, int value)
{

    mem[address] = value;
}

int Memory::read(int address)
{

    return mem[address];
}