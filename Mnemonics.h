#ifndef MNEMONICS_VALIDATOR_H
#define MNEMONICS_VALIDATOR_H

#include <string>
#include <vector>
using namespace std;

bool isValidMnemonic(string mnemonic)
{
    string instructions[] = {
        "MOV", "ADD", "SUB", "CMP",
        "XOR", "OR", "AND",
        "INC", "DEC", "MUL", "DIV"
    };

    for (string instruction : instructions)
    {
        if (mnemonic == instruction)
            return true;
    }

    return false;
}

int expectedOperands(string mnemonic)
{
    if (mnemonic == "INC" ||
        mnemonic == "DEC" ||
        mnemonic == "MUL" ||
        mnemonic == "DIV")
    {
        return 1;
    }

    return 2;
}

bool checkOperandCount(string mnemonic, vector<string> operands)
{
    return operands.size() == expectedOperands(mnemonic);
}

#endif
