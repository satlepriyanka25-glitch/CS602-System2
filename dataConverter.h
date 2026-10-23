#ifndef DATA_CONVERTER_H
#define DATA_CONVERTER_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

string dataTrim(string text)
{
    while (!text.empty() && isspace(text.front()))
        text.erase(text.begin());

    while (!text.empty() && isspace(text.back()))
        text.pop_back();

    return text;
}

long long getNumber(string text)
{
    text = dataTrim(text);

    if (!text.empty() &&
        (text.back() == 'h' || text.back() == 'H'))
    {
        text.pop_back();
        return stoll(text, nullptr, 16);
    }

    if (text.size() > 2 &&
        text[0] == '0' &&
        (text[1] == 'x' || text[1] == 'X'))
    {
        return stoll(text, nullptr, 16);
    }

    return stoll(text);
}

vector<string> splitDataValues(string text)
{
    vector<string> values;
    string current;
    bool insideString = false;

    for (char ch : text)
    {
        if (ch == '"')
        {
            insideString = !insideString;
            current += ch;
        }
        else if (ch == ',' && !insideString)
        {
            current = dataTrim(current);

            if (!current.empty())
                values.push_back(current);

            current.clear();
        }
        else
        {
            current += ch;
        }
    }

    current = dataTrim(current);

    if (!current.empty())
        values.push_back(current);

    return values;
}

int getDataSize(string directive)
{
    if (directive == "DB" || directive == "db")
        return 1;

    if (directive == "DW" || directive == "dw")
        return 2;

    if (directive == "DD" || directive == "dd")
        return 4;

    return 0;
}

int getValueSize(string values, int dataSize)
{
    vector<string> parts = splitDataValues(values);

    int total = 0;

    for (string part : parts)
    {
        part = dataTrim(part);

        if (part.empty())
            continue;

        if (part.front() == '"' && part.back() == '"')
        {
            total += part.size() - 2;
        }
        else
        {
            total += dataSize;
        }
    }

    return total;
}

string getValue(string values)
{
    return dataTrim(values);
}

#endif
