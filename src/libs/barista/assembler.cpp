#if 0
#include "assembler.h"

#include "instruction.h"

namespace barista
{

Assembler::~Assembler()
{
    for (auto *instr : instructions)
        delete instr;
}

void Assembler::add(Instruction *instr)
{
    instructions.push_back(instr);
}

std::string Assembler::toListing() const
{
    std::ostringstream oss;
    for (auto *instr : instructions)
    {
        oss << instr->toString() << "\n";
    }
    return oss.str();
}

std::vector<uint32_t> Assembler::toBinary() const
{
    std::vector<uint32_t> result;
    result.reserve(instructions.size());
    for (auto *instr : instructions)
    {
        result.push_back(instr->encode());
    }
    return result;
}

}  // namespace barista
#endif
