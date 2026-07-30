#pragma once
#ifndef BARISTA_ASSEMBLER_H
#define BARISTA_ASSEMBLER_H

#if 0
#include <vector>
#include <cstdint>

#include "instruction.h"

namespace barista
{

// class Instruction;

class Assembler
{
private:
    std::vector<Instruction*> instructions;

public:
    ~Assembler();

    void add(Instruction *instr);

    std::string toListing() const;
    std::vector<uint32_t> toBinary() const;
};

}  // namespace barista

#endif  // BARISTA_ASSEMBLER_H
#endif
