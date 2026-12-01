#include "ObjectText.h"
#include "Base.h"
#include "NeutralObject.h"
#include "Unit.h"
#include <iomanip>
#include <istream>
#include <ostream>
#include <utility>

std::ostream& operator<<(std::ostream& out, const Unit& unit) {
    return out << unit.getType() << " #" << unit.id()
               << " (" << unit.getX() << ',' << unit.getY() << ')';
}

std::ostream& operator<<(std::ostream& out, const Base& base) {
    return out << "База " << std::quoted(base.name()) << " (" << base.x() << ',' << base.y() << ')';
}

std::ostream& operator<<(std::ostream& out, const NeutralObject& object) {
    return out << std::quoted(object.name()) << " (" << object.symbol() << ')';
}

static bool readChar(std::istream& in, char expected) {
    char value;
    return (in >> value) && value == expected;
}

static bool readPosition(std::istream& in, int& x, int& y) {
    return readChar(in, '(') && (in >> x) && readChar(in, ',') && (in >> y)
        && readChar(in, ')') && x >= 0 && y >= 0;
}

bool parse(std::istream& in, UnitText& data) {
    UnitText value{};
    if (!(in >> value.type) || !readChar(in, '#') || !(in >> value.id) || value.id <= 0
        || !readPosition(in, value.x, value.y)) {
        return false;
    }
    data = std::move(value);
    return true;
}

bool parse(std::istream& in, BaseText& data) {
    BaseText value{};
    std::string prefix;
    if (!(in >> prefix >> std::quoted(value.name)) || prefix != "База" || value.name.empty()
        || !readPosition(in, value.x, value.y)) {
        return false;
    }
    data = std::move(value);
    return true;
}

bool parse(std::istream& in, NeutralObjectText& data) {
    NeutralObjectText value{};
    if (!(in >> std::quoted(value.name)) || value.name.empty() || !readChar(in, '(')
        || !(in >> value.symbol) || !readChar(in, ')')) {
        return false;
    }
    data = std::move(value);
    return true;
}
