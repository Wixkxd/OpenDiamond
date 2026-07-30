#pragma once
#ifndef BARISTA_INSTRUCTION_H
#define BARISTA_INSTRUCTION_H

#include <string>
#include <sstream>
#include <type_traits>

#include "operand.h"

namespace barista
{

/*typedef enum
{
    OPCODE_LIS,
    OPCODE_LI,
    OPCODE_ORI,
    OPCODE_NOP,
    OPCODE_MTLR,
} PPCOpcode;

typedef struct
{
    const char *name;
    PPCOpcode opcode;
} PPCInstructionMap;

static const PPCInstructionMap PPCInstructions[] = {
    { "lis",  OPCODE_LIS  },
    { "li",   OPCODE_LI   },
    { "ori",  OPCODE_ORI  },
    { "nop",  OPCODE_NOP  },
    { "mtlr", OPCODE_MTLR },
};*/

class Instruction
{
protected:
    template<typename... Args>
    std::string format(const std::string &name, Args&&... args) const
    {
        std::ostringstream oss;
        oss << name << ' ';

        auto appendArg = [&](auto &&arg)
        {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, Register>)
                oss << 'r' << static_cast<int>(arg);
            else if constexpr (std::is_same_v<T, Displacement>)
            {
                if (arg.OFFSET.value >= 0)
                    oss << "0x" << std::hex << std::uppercase << static_cast<int>(arg.OFFSET.value);
                else
                    oss << "-0x" << std::hex << std::uppercase << static_cast<int>(-arg.OFFSET.value);
                oss << "(r" << static_cast<int>(arg.RA) << ")";
            }
            else if constexpr (std::is_same_v<T, SI16>)
            {
                if (arg.value >= 0)
                    oss << "0x" << std::hex << std::uppercase << arg.value;
                else
                    oss << "-0x" << std::hex << std::uppercase << static_cast<int>(-arg.value);
            }
            else if constexpr (std::is_same_v<T, UI16>)
                oss << "0x" << std::hex << std::uppercase << arg.value;
            else if constexpr (std::is_same_v<T, SPRegister>)
                oss << static_cast<int>(arg.value);
            else if constexpr (std::is_same_v<T, std::string>)
                oss << arg;
            else
                oss << arg;
            oss << ", ";
        };

        (appendArg(args), ...);
        std::string s = oss.str();
        if (s.size() >= 2)
            s.erase(s.size() - 2);
        return s;
    }

public:
    virtual ~Instruction() = default;
    virtual uint32_t encode() const = 0;
    virtual std::string toString() const { return ""; }
};

class ADDI : public Instruction
{
protected:
    Register RT;
    Register RA;
    SI16 SI;

public:
    ADDI(Register rt, Register ra, SI16 si)
        : RT(rt), RA(ra), SI(si) { }
    
    uint32_t encode() const override
    {
        return (14 << 26) | ((RT & 0x1F) << 21) | ((RA & 0x1F) << 16) | (SI.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("addi", RT, RA, SI);
    }
};

class ADDIS : public Instruction
{
protected:
    Register RT;
    Register RA;
    SI16 SI;

public:
    ADDIS(Register rt, Register ra, SI16 si)
        : RT(rt), RA(ra), SI(si) { }
    
    uint32_t encode() const override
    {
        return (15 << 26) | ((RT & 0x1F) << 21) | ((RA & 0x1F) << 16) | (SI.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("addis", RT, RA, SI);
    }
};

class LI : public ADDI
{
public:
    LI(Register rt, SI16 si) : ADDI(rt, r0, si) { }
    
    std::string toString() const override
    {
        return format("li", RT, SI);
    }
};

class LIS : public ADDIS
{
public:
    LIS(Register ra, SI16 si) : ADDIS(ra, r0, si) { }
    
    std::string toString() const override
    {
        return format("lis", RT, SI);
    }
};

class ORI : public Instruction
{
protected:
    Register RT;
    Register RA;
    UI16 UI;

public:
    ORI(Register rt, Register ra, UI16 ui)
        : RT(rt), RA(ra), UI(ui) { }
    
    uint32_t encode() const override
    {
        return (24 << 26) | ((RA & 0x1F) << 21) | ((RT & 0x1F) << 16) | (UI.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("ori", RT, RA, UI);
    }
};

class ORIS : public Instruction
{
protected:
    Register RT;
    Register RA;
    UI16 UI;

public:
    ORIS(Register rt, Register ra, UI16 ui)
        : RT(rt), RA(ra), UI(ui) { }
    
    uint32_t encode() const override
    {
        return (25 << 26) | ((RA & 0x1F) << 21) | ((RT & 0x1F) << 16) | (UI.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("oris", RT, RA, UI);
    }
};

class NOP : public ORI
{
public:
    NOP() : ORI(r0, r0, 0) { }
    
    std::string toString() const override
    {
        return "nop";
    }
};

class STW : public Instruction
{
private:
    Register RS;
    Displacement D;
    
public:
    STW(Register rs, Displacement d)
        : RS(rs), D(d) { }

    uint32_t encode() const override
    {
        return (36 << 26) | ((RS & 0x1F) << 21) | ((D.RA & 0x1F) << 16) | (D.OFFSET.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("stw", RS, D);
    }
};

class STWU : public Instruction
{
private:
    Register RS;
    Displacement D;
    
public:
    STWU(Register rs, Displacement d)
        : RS(rs), D(d) { }

    uint32_t encode() const override
    {
        return (37 << 26) | ((RS & 0x1F) << 21) | ((D.RA & 0x1F) << 16) | (D.OFFSET.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("stwu", RS, D);
    }
};

class LWZ : public Instruction
{
private:
    Register RT;
    Displacement D;
    
public:
    LWZ(Register rt, Displacement d)
        : RT(rt), D(d) { }

    uint32_t encode() const override
    {
        return (32 << 26) | ((RT & 0x1F) << 21) | ((D.RA & 0x1F) << 16) | (D.OFFSET.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("lwz", RT, D);
    }
};

class LMW : public Instruction
{
private:
    Register RT;
    Displacement D;
    
public:
    LMW(Register rt, Displacement d)
        : RT(rt), D(d) { }

    uint32_t encode() const override
    {
        return (46 << 26) | ((RT & 0x1F) << 21) | ((D.RA & 0x1F) << 16) | (D.OFFSET.value & 0xFFFF);
    }
    
    std::string toString() const override
    {
        return format("lmw", RT, D);
    }
};

class ADD : public Instruction
{
private:
    Register RT;
    Register RA;
    Register RB;

public:
    ADD(Register rt, Register ra, Register rb)
        : RT(rt), RA(ra), RB(rb) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RT & 0x1F) << 21) | ((RA & 0x1F) << 16) | ((RB & 0x1F) << 11) | (266 << 1);
    }

    std::string toString() const override
    {
        return format("add", RT, RA, RB);
    }
};

class MULLW : public Instruction
{
private:
    Register RT;
    Register RA;
    Register RB;

public:
    MULLW(Register rt, Register ra, Register rb)
        : RT(rt), RA(ra), RB(rb) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RT & 0x1F) << 21) | ((RA & 0x1F) << 16) | ((RB & 0x1F) << 11) | (235 << 1);
    }

    std::string toString() const override
    {
        return format("mullw", RT, RA, RB);
    }
};

class DIVW : public Instruction
{
private:
    Register RT;
    Register RA;
    Register RB;

public:
    DIVW(Register rt, Register ra, Register rb)
        : RT(rt), RA(ra), RB(rb) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RT & 0x1F) << 21) | ((RA & 0x1F) << 16) | ((RB & 0x1F) << 11) | (491 << 1);
    }

    std::string toString() const override
    {
        return format("divw", RT, RA, RB);
    }
};

class OR_ : public Instruction
{
protected:
    Register RA;
    Register RS;
    Register RB;

public:
    OR_(Register ra, Register rs, Register rb)
        : RA(ra), RS(rs), RB(rb) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RS & 0x1F) << 21) | ((RA & 0x1F) << 16) | ((RB & 0x1F) << 11) | (444 << 1);
    }

    std::string toString() const override
    {
        return format("or", RA, RS, RB);
    }
};

class MR : public OR_
{
public:
    MR(Register ra, Register rs) : OR_(ra, rs, rs) { }

    std::string toString() const override
    {
        return format("mr", RA, RS);
    }
};

class CMPLWI : public Instruction
{
private:
    uint8_t BF;
    Register RA;
    UI16 UI;

public:
    CMPLWI(uint8_t bf, Register ra, UI16 ui)
        : BF(bf), RA(ra), UI(ui) { }
    
    CMPLWI(Register ra, UI16 ui)
        : BF(0), RA(ra), UI(ui) { }

    uint32_t encode() const override
    {
        return (10 << 26) | ((BF & 0x7) << 23) | ((RA & 0x1F) << 16) | (UI.value & 0xFFFF);
    }

    std::string toString() const override
    {
        if (BF == 0)
            return format("cmplwi", RA, UI);
        else
            return format("cmplwi", std::string("cr") + std::to_string(BF), RA, UI);
    }
};

class CMPLW : public Instruction
{
private:
    uint8_t BF;
    Register RA;
    Register RB;

public:
    CMPLW(uint8_t bf, Register ra, Register rb)
        : BF(bf), RA(ra), RB(rb) { }
    
    CMPLW(Register ra, Register rb)
        : BF(0), RA(ra), RB(rb) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((BF & 0x7) << 23) | ((RA & 0x1F) << 16) | ((RB & 0x1F) << 11) | (32 << 1);
    }

    std::string toString() const override
    {
        if (BF == 0) {
            return format("cmplw", RA, RB);
        } else {
            return format("cmplw", std::string("cr") + std::to_string(BF), RA, RB);
        }
    }
};

class MTSPR : public Instruction
{
protected:
    SPRegister SPR;
    Register RS;
    
public:
    MTSPR(SPRegister spr, Register rs)
        : SPR(spr), RS(rs) { }

    uint32_t encode() const override
    {
        uint16_t spr_encoded = ((SPR.value & 0x1F) << 5) | ((SPR.value >> 5) & 0x1F);
        return (31 << 26)
             | ((RS & 0x1F) << 21)
             | ((spr_encoded & 0x3FF) << 11)
             | (467 << 1);
    }
    
    std::string toString() const override
    {
        return format("mtspr", SPR, RS);
    }
};

class MFLR : public Instruction
{
private:
    Register RT;
    
public:
    MFLR(Register rt) : RT(rt) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RT & 0x1F) << 21) | (8 << 16) | (339 << 1);
    }
    
    std::string toString() const override
    {
        return format("mflr", RT);
    }
};

class MTLR : public MTSPR
{
public:
    MTLR(Register rs) : MTSPR(SPRegister{8}, rs) { }

    std::string toString() const override
    {
        return format("mtlr", RS);
    }
};

class MTCTR : public Instruction
{
private:
    Register RS;
    
public:
    MTCTR(Register rs) : RS(rs) { }

    uint32_t encode() const override
    {
        return (31 << 26) | ((RS & 0x1F) << 21) | (9 << 16) | (467 << 1);
    }
    
    std::string toString() const override
    {
        return format("mtctr", RS);
    }
};

class BLR : public Instruction
{
public:
    BLR() { }

    uint32_t encode() const override
    {
        return (19 << 26) | (20 << 21) | (16 << 1);
    }
    
    std::string toString() const override
    {
        return "blr";
    }
};

class BCTR : public Instruction
{
public:
    BCTR() { }

    uint32_t encode() const override
    {
        return (19 << 26) | (20 << 21) | (528 << 1);
    }
    
    std::string toString() const override
    {
        return "bctr";
    }
};

class BCTRL : public Instruction
{
public:
    BCTRL() { }

    uint32_t encode() const override
    {
        return (19 << 26) | (20 << 21) | (528 << 1) | 1;
    }
    
    std::string toString() const override
    {
        return "bctrl";
    }
};

class B : public Instruction
{
private:
    SI16 offset;

public:
    B(SI16 offset) : offset(offset) { }

    uint32_t encode() const override
    {
        return (18 << 26) | (offset & 0x3FFFFFC);
    }
    
    std::string toString() const override
    {
        return format("b", offset);
    }
};

class BL : public Instruction
{
private:
    SI16 offset;

public:
    BL(SI16 offset) : offset(offset) { }

    uint32_t encode() const override
    {
        return (18 << 26) | (offset & 0x3FFFFFC) | 1;
    }
    
    std::string toString() const override
    {
        return format("bl", offset);
    }
};

class BEQ : public Instruction
{
private:
    SI16 offset;

public:
    BEQ(SI16 offset) : offset(offset) { }

    uint32_t encode() const override
    {
        return (16 << 26) | (2 << 21) | (offset & 0xFFFC);
    }
    
    std::string toString() const override
    {
        return format("beq", offset);
    }
};

class BNE : public Instruction
{
private:
    SI16 offset;

public:
    BNE(SI16 offset) : offset(offset) { }

    uint32_t encode() const override
    {
        return (16 << 26) | (4 << 21) | (2 << 16) | (offset & 0xFFFC);
    }
    
    std::string toString() const override
    {
        return format("bne", offset);
    }
};

class BLT : public Instruction
{
private:
    SI16 offset;

public:
    BLT(SI16 offset) : offset(offset) { }

    uint32_t encode() const override
    {
        return (16 << 26) | (12 << 21) | (offset & 0xFFFC);
    }
    
    std::string toString() const override
    {
        return format("blt", offset);
    }
};

}  // namespace barista::instr

#endif  // BARISTA_INSTRUCTION_H
