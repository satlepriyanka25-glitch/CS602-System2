#include <iostream>
#include <fstream>
#include <string>
#include "preprocessor.h"
#include "dataConverter.h"
using namespace std;
int main()
{
    ifstream input("input.asm");
    if (!input)
    {
        cout << "Error: input.asm file not found." << endl;
        return 1;
    }

    string line;
    bool insideData = false;
    bool insideText = false;    

    while (getline(input, line))
    {
        line = removeComment(line);

        if (line.empty())
            continue;

        string upperLine = toUpper(line);

        if (upperLine.find("SECTION .DATA") == 0)
        {
            insideData = true;
            insideText = false;

            cout << "DATA SECTION" << endl;
            continue;
        }

        if (upperLine.find("SECTION .BSS") == 0)
        {
            insideData = false;
            insideText = false;

            cout << "\n[ BSS SECTION - IGNORED ]" << endl;
            continue;
        }

        if (upperLine.find("SECTION .TEXT") == 0)
        {
            insideData = false;
            insideText = true;

            cout << "\n[ TEXT SECTION ]" << endl;
            continue;
        }

        if (insideData)
        {
            convertDataLine(line);
            continue;
        }

        if (insideText)
        {
            Instruction instruction = parseInstruction(line);

            if (instruction.mnemonic.empty())
                continue;

            string mnemonic = toUpper(instruction.mnemonic);

            if (mnemonic == "GLOBAL" ||
                mnemonic == "EXTERN")
            {
                continue;
            }

            cout << "Instruction: "
                 << mnemonic;

            if (!instruction.operands.empty())
            {
                cout << " ";

                for (size_t i = 0;
                     i < instruction.operands.size();
                     i++)
                {
                    cout << instruction.operands[i];

                    if (i + 1 < instruction.operands.size())
                        cout << ", ";
                }
            }

            cout << endl;
        }
    }

    input.close();
    return 0;
}
