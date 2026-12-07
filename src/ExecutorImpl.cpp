#include "ExecutorImpl.hpp"

#include "CmderFactory.hpp"
#include "Singleton.hpp"

#include <algorithm>
#include <new>

namespace adas
{
Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return NewExecutor(pose, VehicleType::Normal);
}

Executor* Executor::NewExecutor(const Pose& pose, VehicleType vehicleType) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose, vehicleType);
}

ExecutorImpl::ExecutorImpl(const Pose& pose, VehicleType vehicleType) noexcept
    : poseHandler(pose), vehicleType(vehicleType)
{
}

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands, vehicleType);
    std::for_each(cmders.begin(), cmders.end(), [this](const Cmder& cmder) noexcept {
        cmder(poseHandler);
    });
}

Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}
}  // namespace adas
