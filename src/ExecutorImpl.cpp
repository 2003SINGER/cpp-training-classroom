#include "ExecutorImpl.hpp"

#include "Command.hpp"

#include <memory>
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
    std::unordered_map<char, std::unique_ptr<ICommand>> commandMap;
    commandMap.emplace('M', std::make_unique<MoveCommand>());
    commandMap.emplace('L', std::make_unique<TurnLeftCommand>());
    commandMap.emplace('R', std::make_unique<TurnRightCommand>());
    commandMap.emplace('F', std::make_unique<FastCommand>());

    for (const auto cmd : commands) {
        const auto it = commandMap.find(cmd);
        if (it != commandMap.end()) {
            it->second->DoOperate(poseHandler);
        }
    }
}

Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}
}  // namespace adas
