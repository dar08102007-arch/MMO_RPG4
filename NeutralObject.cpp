#include "NeutralObject.h"
#include "Logger.h"
#include <sstream>

void NeutralObject::interact(Unit& unit) const {
    if (logger_) {
        std::ostringstream message;
        message << unit << " взаимодействует: " << *this;
        logger_->log({LogLevel::Info, "ENV", message.str()});
    }
    strategy_->apply(unit);
}

void Altar::chooseStrategy(UnitKind kind) {
    if (kind == UnitKind::Gandalf || kind == UnitKind::Saruman)

        strategy_ = std::make_shared<ManaBoostStrategy>();

    else strategy_ = std::make_shared<AttackBoostStrategy>();
}
Unit& operator+(Unit& u,const TreasureChest& chest) { chest.interact(u); return u; }

Unit& operator-(Unit& u,const Trap& trap) { trap.interact(u); return u; }

Unit& operator*(Unit& u,const Altar& altar) { altar.interact(u); return u; }

Unit& operator/(Unit& u,const EnergySource& source) { source.interact(u); return u; }
