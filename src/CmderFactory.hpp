#pragma once

#include <functional>
#include <list>
#include <string>
#include <unordered_map>

#include "Command.hpp"

namespace adas
{
using Cmder = std::function<void(PoseHandler&)>;
using CmderList = std::list<Cmder>;

class CmderFactory final
{
public:
    CmderFactory() = default;
    CmderFactory(const CmderFactory&) = delete;
    CmderFactory& operator=(const CmderFactory&) = delete;

    CmderList GetCmders(const std::string& commands, VehicleType vehicleType) const;

private:
    using CommandMap = std::unordered_map<char, Cmder>;
    const CommandMap& GetCommandMap(VehicleType vehicleType) const noexcept;

    const CommandMap cmderMap{
        {'M', MoveCommand{}},
        {'L', TurnLeftCommand{}},
        {'R', TurnRightCommand{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
    const CommandMap sportsCarCmderMap{
        {'M', MoveCommand{2}},
        {'L', SportsCarTurnCommand<TurnLeftCommand>{}},
        {'R', SportsCarTurnCommand<TurnRightCommand>{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
    const CommandMap busCmderMap{
        {'M', MoveCommand{}},
        {'L', BusTurnCommand<TurnLeftCommand>{}},
        {'R', BusTurnCommand<TurnRightCommand>{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
};
}  // namespace adas
