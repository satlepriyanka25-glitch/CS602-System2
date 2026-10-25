#ifndef FLAG_REGISTER_H
#define FLAG_REGISTER_H

#include <cstdint>
#include <iostream>

struct EFlags
{
    bool CF = false;
    bool ZF = false;
    bool SF = false;
    bool OF = false;
};

inline EFlags calculateSubFlags(uint32_t a, uint32_t b)
{
    EFlags flags;
    uint32_t result = a - b;

    flags.CF = (a < b);
    flags.ZF = (result == 0);
    flags.SF = ((result >> 31) & 1u) != 0;
    flags.OF = (((a ^ b) & (a ^ result) & 0x80000000u) != 0);

    return flags;
}

inline EFlags calculateAddFlags(uint32_t a, uint32_t b)
{
    EFlags flags;
    uint32_t result = a + b;

    flags.CF = (result < a);
    flags.ZF = (result == 0);
    flags.SF = ((result >> 31) & 1u) != 0;
    flags.OF = (((~(a ^ b)) & (a ^ result) & 0x80000000u) != 0);

    return flags;
}

inline void displayEFlags(const EFlags& flags)
{
    std::cout << "\nEFLAGS REGISTER\n";
    std::cout << "CF (Carry Flag): " << flags.CF << '\n';
    std::cout << "ZF (Zero Flag): " << flags.ZF << '\n';
    std::cout << "SF (Sign Flag): " << flags.SF << '\n';
    std::cout << "OF (Overflow Flag): " << flags.OF << '\n';
}

#endif
