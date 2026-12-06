#include "ExecutorImpl.hpp"

#include "Command.hpp"

#include <functional>
#include <new>
#include <unordered_map>

namespace adas
{
Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}

ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept : poseHandler(pose)
{
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    std::unordered_map<char, std::function<void(PoseHandler&)>> commandMap;
    MoveCommand moveCommand;
    commandMap.emplace('M', moveCommand.operate);
    TurnLeftCommand turnLeftCommand;
    commandMap.emplace('L', turnLeftCommand.operate);
    TurnRightCommand turnRightCommand;
    commandMap.emplace('R', turnRightCommand.operate);
    FastCommand fastCommand;
    commandMap.emplace('F', fastCommand.operate);

    for (const auto cmd : commands) {
        const auto it = commandMap.find(cmd);
        if (it != commandMap.end()) {
            it->second(poseHandler);
        }
    }
}

Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}
}  // namespace adas
