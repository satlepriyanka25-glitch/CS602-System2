#ifndef REGISTER_VALIDATOR_H
#define REGISTER_VALIDATOR_H

#include <iostream>
#include <string>
using namespace std;

bool isRegister(string operand)
{
    string registers[] = {
        "EAX", "ECX", "EDX", "EBX",
        "ESP", "EBP", "ESI", "EDI"
    };

    for (string reg : registers)
    {
        if (operand == reg)
            return true;
    }

    return false;
}

bool checkRegisters(string mnemonic, vector<string> operands)
{
    for (string operand : operands)
    {
        if (!isRegister(operand))
        {
            cout << "Error: '" << operand
                 << "' is not a valid 32-bit register\n";
            return false;
        }
    }

    return true;
}

#endif
