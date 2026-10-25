#include <iostream>
#include <cstdint>
#include "symbolTable.h"
#include "flagRegister.h"

void showEFlagsDemo()
{
    std::cout << "\nSUBTRACTION: 10 - 20\n";
    std::cout << "Result (32-bit unsigned): "
              << (uint32_t(10) - uint32_t(20)) << '\n';

    displayEFlags(calculateSubFlags(10, 20));

    std::cout << "\nSUBTRACTION: 20 - 20\n";
    displayEFlags(calculateSubFlags(20, 20));

    std::cout << "\nADDITION: 10 + 20\n";
    displayEFlags(calculateAddFlags(10, 20));

    std::cout << "\nADDITION: 2147483647 + 1\n";
    displayEFlags(calculateAddFlags(0x7FFFFFFFu, 1u));
}

void calculateCustomFlags()
{
    char operation;
    unsigned long long a, b;

    std::cout << "Enter operation (+ or -): ";

    if (!(std::cin >> operation) ||
        (operation != '+' && operation != '-'))
    {
        std::cout << "Invalid operation.\n";
        return;
    }

    std::cout << "Enter two unsigned 32-bit decimal numbers: ";

    if (!(std::cin >> a >> b) ||
        a > 0xFFFFFFFFULL || b > 0xFFFFFFFFULL)
    {
        std::cout << "Invalid input. Values must be from 0 to 4294967295.\n";
        return;
    }

    EFlags flags;

    if (operation == '+')
    {
        flags = calculateAddFlags(
            static_cast<uint32_t>(a),
            static_cast<uint32_t>(b));
    }
    else
    {
        flags = calculateSubFlags(
            static_cast<uint32_t>(a),
            static_cast<uint32_t>(b));
    }

    uint32_t result;

    if (operation == '+')
        result = static_cast<uint32_t>(a) + static_cast<uint32_t>(b);
    else
        result = static_cast<uint32_t>(a) - static_cast<uint32_t>(b);

    std::cout << "Result (32-bit unsigned): " << result << '\n';

    displayEFlags(flags);
}

int main()
{
    int choice;

    std::cout << "1. Display Symbol Table\n";
    std::cout << "2. Demonstrate EFLAGS\n";
    std::cout << "3. Calculate flags for ADD/SUB\n";
    std::cout << "Enter your choice: ";

    if (!(std::cin >> choice))
    {
        std::cout << "Invalid input.\n";
        return 1;
    }

    if (choice == 1)
    {
        std::vector<Symbol> table = createSymbolTable("input.asm");
        displaySymbolTable(table);
    }
    else if (choice == 2)
    {
        showEFlagsDemo();
    }
    else if (choice == 3)
    {
        calculateCustomFlags();
    }
    else
    {
        std::cout << "Invalid choice.\n";
        return 1;
    }

    return 0;
}
