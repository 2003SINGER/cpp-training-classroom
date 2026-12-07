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
    const std::unordered_map<char, Cmder> cmderMap{
        {'M', MoveCommand{}},
        {'L', TurnLeftCommand{}},
        {'R', TurnRightCommand{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
    const std::unordered_map<char, Cmder> sportsCarCmderMap{
        {'M', MoveCommand{2}},
        {'L', SportsCarTurnCommand<TurnLeftCommand>{}},
        {'R', SportsCarTurnCommand<TurnRightCommand>{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
};
}  // namespace adas
