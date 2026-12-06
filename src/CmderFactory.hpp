#pragma once

#include <functional>
#include <list>
#include <string>
#include <unordered_map>

#include "Command.hpp"

namespace adas
{
class CmderFactory final
{
public:
    CmderFactory() = default;
    CmderFactory(const CmderFactory&) = delete;
    CmderFactory& operator=(const CmderFactory&) = delete;

    using Cmder = std::function<void(PoseHandler&)>;
    std::list<Cmder> GetCmders(const std::string& commands) const;

private:
    const std::unordered_map<char, Cmder> cmderMap{
        {'M', MoveCommand{}},
        {'L', TurnLeftCommand{}},
        {'R', TurnRightCommand{}},
        {'F', FastCommand{}},
        {'B', ReverseCommand{}},
    };
};
}  // namespace adas
