#pragma once

#include "Executor.hpp"

namespace adas
{
class ExecutorImpl final : public Executor
{
public:
    explicit ExecutorImpl(const Pose& pose) noexcept;
    ~ExecutorImpl() noexcept = default;

    ExecutorImpl(const ExecutorImpl&) = delete;
    ExecutorImpl& operator=(const ExecutorImpl&) = delete;

public:
    void Execute(const std::string& command) noexcept override;
    Pose Query(void) const noexcept override;

public:
    void Move() noexcept;
    void TurnLeft() noexcept;
    void TurnRight() noexcept;

    void Fast() noexcept;
    bool IsFast() const noexcept;

private:
    Pose pose;
    bool fast{false};
};
}  // namespace adas
