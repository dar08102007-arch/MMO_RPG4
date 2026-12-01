#include "GameFacade.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

GameFacade::GameFacade() : mediator_(&logger_) {
    auto base = std::make_unique<BaseHandler>();
    auto info = std::make_unique<InfoHandler>();
    info->setNext(std::make_unique<LoggingHandler>());
    base->setNext(std::move(info));
    first_.setNext(std::move(base));
}

void GameFacade::processInput(const std::string& input) {
    std::istringstream args(input);
    std::string name;
    if (args >> name) {
        if (name != "set_logger" && name != "set_format") {
            logger_.log({LogLevel::Info, "USER", input});
        }
        first_.handle(name, args, *this);
    }
}

bool GameFacade::setLogger(const std::string& type, const std::string& path) {
    try {
        return logger_.setLoggerFromString(type, path);
    } catch (const std::runtime_error& error) {
        std::cerr << "Ошибка журнала. " << error.what() << '\n';
        return false;
    }
}

bool GameFacade::setFormat(const std::string& type) {
    return logger_.setFormatterFromString(type);
}

void GameFacade::printHelp() const {
    std::cout
        << "create unit <тип> at <x>,<y>\n"
        << "move unit <id> to <x>,<y>\n"
        << "attack unit <id> target <id>\n"
        << "collect unit <id> from <x>,<y>\n"
        << "heal unit <id> target <id>\n"
        << "interact unit <id>\n"
        << "build barracks at <x>,<y>\n"
        << "research attack_upgrade\n"
        << "distribute <количество> to <id-казармы>\n"
        << "produce <тип> in <id-казармы>\n"
        << "stats [units|buildings|resources|research|map]\n"
        << "set_logger console | set_logger file <путь> | set_logger null\n"
        << "set_format text|json|csv\n"
        << "help, exit\n"
        << "Типы: GondorSoldier UrukHai ElfArcher OrcArcher RohanRider WargRider"
        << " Gandalf Saruman GreatEagle FellBeast\n"
        << "Координаты с нуля. Шаг и атака по соседней клетке.\n"
        << "Сундук собирает юнит на его клетке. Лечат Gandalf и Saruman.\n"
        << "Казарма стоит " << Base::barracksCost << ", улучшение стоит " << Base::researchCost
        << ". Для производства сначала выделите ресурсы казарме.\n";
}
