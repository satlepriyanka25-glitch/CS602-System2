#include <iostream>
#include <vector>

#include "symbolTable.h"

using namespace std;

int main()
{
    vector<Symbol> table;

    table = createSymbolTable("input.asm");

    displaySymbolTable(table);

    return 0;
}
