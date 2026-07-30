#pragma once
#ifndef BARISTA_OPERAND_H
#define BARISTA_OPERAND_H

#include <cstdint>
#include <stdexcept>

enum Register : uint8_t
{
    r0,  r1,  r2,  r3,  r4,  r5,  r6,  r7,
    r8,  r9,  r10, r11, r12, r13, r14, r15,
    r16, r17, r18, r19, r20, r21, r22, r23,
    r24, r25, r26, r27, r28, r29, r30, r31
};

struct UI16
{
    uint16_t value;

    UI16(uint16_t v)
        : value(v)
    {
    }

    operator uint16_t() const { return value; }
};

struct SI16
{
    int16_t value;

    SI16(int16_t v)
        : value(v)
    {
    }

    operator int16_t() const { return value; }
};

struct SPRegister
{
    uint16_t value;

    SPRegister(uint16_t v)
        : value(v)
    {
        if (v > 1023)
            throw std::out_of_range("SPR must not exceed 10-bit range (0-1023)");
    }

    operator uint16_t() const { return value; }
};

struct Displacement
{
    SI16 OFFSET;
    Register RA;
    
    Displacement(SI16 offset, Register reg)
        : OFFSET(offset), RA(reg)
    {
    }
};

#endif  // BARISTA_OPERAND_H
