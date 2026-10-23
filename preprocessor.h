#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cctype>

using namespace std;

string trim(string text)
{
    while (!text.empty() && isspace(text.front()))
        text.erase(text.begin());

    while (!text.empty() && isspace(text.back()))
        text.pop_back();

    return text;
}

string toUpper(string text)
{
    for (char &ch : text)
        ch = toupper(ch);

    return text;
}

string removeComment(string line)
{
    size_t position = line.find(';');

    if (position != string::npos)
        line = line.substr(0, position);

    return trim(line);
}

#endif
