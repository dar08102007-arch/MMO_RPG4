#pragma once
#include <iosfwd>
#include <string>

struct UnitText {
    std::string type;
    int id, x, y;
};

struct BaseText {
    std::string name;
    int x, y;
};

struct NeutralObjectText {
    std::string name;
    char symbol;
};

bool parse(std::istream& in, UnitText& data);
bool parse(std::istream& in, BaseText& data);
bool parse(std::istream& in, NeutralObjectText& data);
