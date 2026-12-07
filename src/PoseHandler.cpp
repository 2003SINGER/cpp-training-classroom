#include "PoseHandler.hpp"

namespace adas
{
PoseHandler::PoseHandler(const Pose& pose) noexcept
    : point(pose.x, pose.y), facing(&Direction::GetDirection(pose.heading))
{
}

void PoseHandler::Forward() noexcept
{
    point += facing->Move();
}

void PoseHandler::Backward() noexcept
{
    const auto& step = facing->Move();
    point += {-step.GetX(), -step.GetY()};
}

void PoseHandler::MoveOneStep() noexcept
{
    if (IsReverse()) {
        Backward();
    } else {
        Forward();
    }
}

void PoseHandler::TurnLeft() noexcept
{
    facing = &facing->LeftOne();
}

void PoseHandler::TurnRight() noexcept
{
    facing = &facing->RightOne();
}

void PoseHandler::Fast() noexcept
{
    fast = !fast;
}

bool PoseHandler::IsFast() const noexcept
{
    return fast;
}

void PoseHandler::Reverse() noexcept
{
    reverse = !reverse;
}

bool PoseHandler::IsReverse() const noexcept
{
    return reverse;
}

Pose PoseHandler::Query() const noexcept
{
    return {point.GetX(), point.GetY(), facing->GetHeading()};
}
}  // namespace adas
