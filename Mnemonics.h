#ifndef MNEMONICS_VALIDATOR_H
#define MNEMONICS_VALIDATOR_H

#include <string>
#include <vector>
#include <set>
using namespace std;

struct OpcodeEntry
{
    string mnemonic;
    string opcode;
    string operand1;
    string operand2;
};

bool isMnemonicInTable(string mnemonic, vector<OpcodeEntry> table)
{
    for (OpcodeEntry entry : table)
    {
        if (entry.mnemonic == mnemonic)
            return true;
    }

    return false;
}
#endif
