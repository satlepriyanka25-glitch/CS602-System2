#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include "preprocessor.h"
#include "dataConverter.h"

using namespace std;

struct Symbol
{
    string name;
    int size;
    string value;
    int address;
    string section;
    string status;
};

vector<Symbol> createSymbolTable(string fileName)
{
    vector<Symbol> table;

    ifstream input(fileName);

    if (!input)
    {
        cout << "Error: input.asm not found." << endl;
        return table;
    }

    string line;
    string currentSection = "";
    int locationCounter = 0;

    while (getline(input, line))
    {
        line = removeComment(line);

        if (line.empty())
            continue;

        string upperLine = toUpper(line);

        if (upperLine.find("SECTION .DATA") == 0)
        {
            currentSection = ".data";
            locationCounter = 0;
            continue;
        }

        if (upperLine.find("SECTION .BSS") == 0)
        {
            currentSection = ".bss";
            locationCounter = 0;
            continue;
        }

        if (upperLine.find("SECTION .TEXT") == 0)
        {
            currentSection = ".text";
            locationCounter = 0;
            continue;
        }

        if (currentSection == ".data" ||
            currentSection == ".bss")
        {
            stringstream ss(line);

            string name;
            string directive;

            ss >> name;
            ss >> directive;

            if (name.empty() || directive.empty())
                continue;

            int size = getDataSize(directive);

            if (size == 0)
            {
                if (directive == "resb" ||
                    directive == "RESB")
                {
                    string value;
                    ss >> value;

                    int count = stoi(value);

                    Symbol symbol;

                    symbol.name = name;
                    symbol.size = count;
                    symbol.value = value;
                    symbol.address = locationCounter;
                    symbol.section = currentSection;
                    symbol.status = "defined";

                    table.push_back(symbol);

                    locationCounter += count;
                }
                else if (directive == "resd" ||
                         directive == "RESD")
                {
                    string value;
                    ss >> value;

                    int count = stoi(value);

                    Symbol symbol;

                    symbol.name = name;
                    symbol.size = count * 4;
                    symbol.value = value;
                    symbol.address = locationCounter;
                    symbol.section = currentSection;
                    symbol.status = "defined";

                    table.push_back(symbol);

                    locationCounter += count * 4;
                }

                continue;
            }

            string values;
            getline(ss, values);

            values = dataTrim(values);

            int totalSize = getValueSize(values, size);

            Symbol symbol;

            symbol.name = name;
            symbol.size = totalSize;
            symbol.value = values;
            symbol.address = locationCounter;
            symbol.section = currentSection;
            symbol.status = "defined";

            table.push_back(symbol);

            locationCounter += totalSize;
        }

        if (currentSection == ".text")
        {
            size_t colon = line.find(':');

            if (colon != string::npos)
            {
                string name = trim(line.substr(0, colon));

                if (!name.empty())
                {
                    Symbol symbol;

                    symbol.name = name;
                    symbol.size = 0;
                    symbol.value = "-";
                    symbol.address = locationCounter;
                    symbol.section = ".text";
                    symbol.status = "defined";

                    table.push_back(symbol);
                }
            }

            if (upperLine.find("GLOBAL ") == 0)
            {
                string name = trim(line.substr(7));

                for (Symbol &symbol : table)
                {
                    if (symbol.name == name)
                        symbol.status = "global";
                }
            }

            if (upperLine.find("EXTERN ") == 0)
            {
                string name = trim(line.substr(7));

                Symbol symbol;

                symbol.name = name;
                symbol.size = 0;
                symbol.value = "-";
                symbol.address = 0;
                symbol.section = "extern";
                symbol.status = "external";

                table.push_back(symbol);
            }
        }
    }

    input.close();

    return table;
}

void displaySymbolTable(vector<Symbol> table)
{
    cout << endl;
    cout << "SYMBOL TABLE" << endl;
    cout << left
         << setw(12) << "Name"
         << setw(8) << "Size"
         << setw(35) << "Value"
         << setw(10) << "Address"
         << setw(10) << "Section"
         << setw(12) << "Status"
         << endl;


    for (Symbol symbol : table)
    {
        cout << left
             << setw(12) << symbol.name
             << setw(8) << symbol.size
             << setw(35) << symbol.value
             << setw(10) << symbol.address
             << setw(10) << symbol.section
             << setw(12) << symbol.status
             << endl;
    }

}

#endif
