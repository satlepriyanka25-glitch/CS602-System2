#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "preprocessor.h"
#include "Mnemoics.h"
#include "register_validator.h"
using namespace std;

int main()
{
    string opcodeFileName;
    string asmFileName;
    cout << "Enter opcode file: ";
    cin >> opcodeFileName;
    cout << "Enter assembly file: ";
    cin >> asmFileName;
    ifstream opcodeFile(opcodeFileName);
    if (!opcodeFile)
    {
        cout << "Error: Cannot open opcode file\n";
        return 1;
    }
    vector<OpcodeEntry> table;
    OpcodeEntry entry;
    while (opcodeFile >>
           entry.mnemonic >>
           entry.opcode >>
           entry.operand1)
    {
        if (!(opcodeFile >> entry.operand2))
            entry.operand2 = "---";

        table.push_back(entry);
    }

    opcodeFile.close();
    ifstream asmFile(asmFileName);
    if (!asmFile)
    {
        cout << "Error: Cannot open assembly file\n";
        return 1;
    }
    string line;
    while (getline(asmFile, line))
    {
        ParsedLine parsed = preprocess(line);

        if (parsed.mnemonic.empty())
            continue;
	cout << "\n-------------------------\n";
	cout << "Mnemonic: "
             << parsed.mnemonic << "\n";
        if (!isMnemonicInTable(parsed.mnemonic, table))
        {
            cout << "Mnemonic exists: NO\n";
            cout << "ERROR: Mnemonic not found in opcode table\n";
            continue;
        }

        cout << "Mnemonic exists: YES\n";
       int expected = 0;
       for (OpcodeEntry e : table)
        {
            if (e.mnemonic == parsed.mnemonic)
            {
                if (e.operand2 == "---")
                    expected = 1;
                else
                    expected = 2;

                break;
            }
        }

        if (parsed.operands.size() != expected)
        {
            cout << "ERROR: Wrong number of operands\n";
            cout << "Expected: " << expected << "\n";
            cout << "Given: " << parsed.operands.size() << "\n";
            continue;
        }
        for (string operand : parsed.operands)
        {
            cout << "Operand: " << operand << "\n";
            cout << "Type: "
                 << getOperandType(operand)
                 << "\n";
        }

        cout << "Result: Valid\n";
    }

    asmFile.close();

    return 0;
}
