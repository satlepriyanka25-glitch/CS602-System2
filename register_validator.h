#ifndef REGISTER_VALIDATER_H
#define REGISTER_VALIDATER_H

#include <string>
#include <cctype>
using namespace std;

bool isRegister(string operand)
{
    string registers[] =
    {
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

bool isConstant(string operand)
{
    if (operand.empty())
        return false;

    for (char c : operand)
    {
        if (!isdigit(c))
            return false;
    }

    return true;
}

bool isMemory(string operand)
{
    return operand.size() >= 2 &&
           operand.front() == '[' &&
           operand.back() == ']';
}

string getOperandType(string operand)
{
    if (isRegister(operand))
        return "Register";

    if (isConstant(operand))
        return "Constant";

    if (isMemory(operand))
        return "Memory";

    return "Symbol";
}
#endif
