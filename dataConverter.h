#ifndef DATA_CONVERTER_H
#define DATA_CONVERTER_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdlib>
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

bool isNumber(string text)
{
    text = dataTrim(text);

    if (text.empty())
        return false;

    int start = 0;

    if (text[0] == '-' || text[0] == '+')
        start = 1;

    if (start >= (int)text.size())
        return false;

    for (int i = start; i < (int)text.size(); i++)
    {
        if (!isdigit(text[i]))
            return false;
    }

    return true;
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

void printByte(int value)
{
    cout << uppercase
         << hex
         << setw(2)
         << setfill('0')
         << (value & 0xFF)
         << " ";
}

void convertNumber(long long value, int size)
{
    for (int i = 0; i < size; i++)
    {
        printByte((value >> (8 * i)) & 0xFF);
    }
}

void convertString(string text)
{
    if (text.size() >= 2 &&
        text.front() == '"' &&
        text.back() == '"')
    {
        text = text.substr(1, text.size() - 2);
    }

    for (char ch : text)
    {
        printByte((unsigned char)ch);
    }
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

void convertDataLine(string line)
{
    line = dataTrim(line);

    if (line.empty())
        return;

    stringstream ss(line);

    string name;
    string directive;

    ss >> name;
    ss >> directive;

    if (directive.empty())
        return;

    string values;
    getline(ss, values);

    values = dataTrim(values);

    int size = 0;

    if (directive == "DB" || directive == "db")
        size = 1;
    else if (directive == "DW" || directive == "dw")
        size = 2;
    else if (directive == "DD" || directive == "dd")
        size = 4;
    else
        return;

    vector<string> parts = splitDataValues(values);

    for (string part : parts)
    {
        part = dataTrim(part);

        if (part.empty())
            continue;

        if (part.front() == '"' && part.back() == '"')
        {
            convertString(part);
        }
        else
        {
            try
            {
                long long value = getNumber(part);
                convertNumber(value, size);
            }
            catch (...)
            {
            }
        }
    }

    cout << endl;
}

#endif
