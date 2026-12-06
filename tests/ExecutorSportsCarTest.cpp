#include <gtest/gtest.h>

#include <memory>

#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas
{
struct SportsCarCase {
    const char* name;
    const char* commands;
    Pose expected;
};

class ExecutorSportsCarTest : public testing::TestWithParam<SportsCarCase>
{
};

TEST_P(ExecutorSportsCarTest, should_return_expected_pose)
{
    const auto& testCase = GetParam();
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}, VehicleType::SportsCar));

    executor->Execute(testCase.commands);

    ASSERT_EQ(testCase.expected, executor->Query());
}

INSTANTIATE_TEST_SUITE_P(
    MovementAndTurns, ExecutorSportsCarTest,
    testing::Values(
        SportsCarCase{"NormalMove", "M", {2, 0, 'E'}},
        SportsCarCase{"NormalLeft", "L", {0, 1, 'N'}},
        SportsCarCase{"NormalRight", "R", {0, -1, 'S'}},
        SportsCarCase{"ReverseMove", "BM", {-2, 0, 'E'}},
        SportsCarCase{"ReverseLeft", "BL", {0, 1, 'S'}},
        SportsCarCase{"ReverseRight", "BR", {0, -1, 'N'}},
        SportsCarCase{"FastMove", "FM", {4, 0, 'E'}},
        SportsCarCase{"FastLeft", "FL", {1, 1, 'N'}},
        SportsCarCase{"FastRight", "FR", {1, -1, 'S'}},
        SportsCarCase{"FastReverseMove", "BFM", {-4, 0, 'E'}},
        SportsCarCase{"FastReverseLeft", "BFL", {-1, 1, 'S'}},
        SportsCarCase{"FastReverseRight", "BFR", {-1, -1, 'N'}}),
    [](const testing::TestParamInfo<SportsCarCase>& info) { return info.param.name; });
}  // namespace adas
