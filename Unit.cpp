#include "Unit.h"
#include "Logger.h"
#include <algorithm>
#include <ctime>
#include <sstream>
int Unit::nextId_ = 1;
Unit::Unit(const Health& h, const Armor& a, const Attack& at, int x, int y)
    : health_(h), armor_(a), attack_(at), x_(x), y_(y), id_(nextId_++) {}
Unit::Unit(const Unit& other)
    : health_(other.health_), armor_(other.armor_), attack_(other.attack_),
      x_(other.x_), y_(other.y_), id_(nextId_++), terrainArmor_(other.terrainArmor_) {}
void Unit::subscribe(IObserver* observer) {
    if (observer && std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}
void Unit::unsubscribe(IObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}
void Unit::notify(const UnitEvent& event) { for (IObserver* o : observers_) o->onUnitEvent(event); }
void Unit::heal(int amount) {
    if (amount <= 0) {
        return;
    }
    int before = health_.getValue();
    health_.increase(std::min(amount, getInfo().maxHealth - before));
    if (logger_) {
        std::ostringstream message;
        message << "Юнит #" << id_ << " восстановил " << health_.getValue() - before
                << " HP. " << *this << ", HP=" << health_.getValue() << '/' << getInfo().maxHealth;
        logger_->log({LogLevel::Info, "UNIT:" + getType(), message.str()});
    }
}

void Unit::boostAttack(int amount) {
    int before = attack_.getValue();
    attack_ = Attack(before + amount);
    if (logger_ && attack_.getValue() != before) {
        std::ostringstream message;
        message << *this << ": атака " << before << " -> " << attack_.getValue();
        logger_->log({LogLevel::Info, "UNIT:" + getType(), message.str()});
    }
}

bool Unit::move(int x, int y, int width, int height) {
    if (x < 0 || y < 0 || x >= width || y >= height || !isAlive()) {
        return false;
    }
    int oldX = x_, oldY = y_;
    x_ = x;
    y_ = y;
    if (logger_) {
        std::ostringstream message;
        message << *this << ": переместился из (" << oldX << ',' << oldY << ')';
        logger_->log({LogLevel::Info, "UNIT:" + getType(), message.str()});
    }
    return true;
}

int Unit::attack(Unit& target) {
    if (logger_) {
        std::ostringstream message;
        message << *this << " атакует " << target;
        logger_->log({LogLevel::Info, "UNIT:" + getType(), message.str()});
    }
    return target.takeDamage(attack_.getValue());
}
int Unit::takeDamage(int damage) {
    if (!isAlive()) {
        return 0;
    }
    int real = getEffectiveArmor().reduceDamage(damage);
    health_.decrease(real);
    bool alive = isAlive();
    notify({alive ? EventType::Damaged : EventType::Destroyed, id_, real, getType(), static_cast<int>(std::time(nullptr))});
    if (logger_) {
        std::ostringstream message;
        message << *this << (alive ? ": получен урон " : ": уничтожен, урон ")
                << real << ", HP=" << health_.getValue() << '/' << getInfo().maxHealth;
        logger_->log({alive ? LogLevel::Info : LogLevel::Alert, "COMBAT", message.str()});
    }
    return real;
}
void Unit::setPosition(int x, int y) { x_ = x; y_ = y; }
