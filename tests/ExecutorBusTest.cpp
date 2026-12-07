#include <gtest/gtest.h>

#include <memory>

#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas
{
struct BusCase {
    const char* name;
    const char* commands;
    Pose expected;
};

class ExecutorBusTest : public testing::TestWithParam<BusCase>
{
};

TEST_P(ExecutorBusTest, should_return_expected_pose)
{
    const auto& testCase = GetParam();
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}, VehicleType::Bus));

    executor->Execute(testCase.commands);

    ASSERT_EQ(testCase.expected, executor->Query());
}

INSTANTIATE_TEST_SUITE_P(
    MovementAndTurns, ExecutorBusTest,
    testing::Values(
        BusCase{"NormalMove", "M", {1, 0, 'E'}},
        BusCase{"NormalLeft", "L", {1, 0, 'N'}},
        BusCase{"NormalRight", "R", {1, 0, 'S'}},
        BusCase{"ReverseMove", "BM", {-1, 0, 'E'}},
        BusCase{"ReverseLeft", "BL", {-1, 0, 'S'}},
        BusCase{"ReverseRight", "BR", {-1, 0, 'N'}},
        BusCase{"FastMove", "FM", {2, 0, 'E'}},
        BusCase{"FastLeft", "FL", {2, 0, 'N'}},
        BusCase{"FastRight", "FR", {2, 0, 'S'}},
        BusCase{"FastReverseMove", "BFM", {-2, 0, 'E'}},
        BusCase{"FastReverseLeft", "BFL", {-2, 0, 'S'}},
        BusCase{"FastReverseRight", "BFR", {-2, 0, 'N'}}),
    [](const testing::TestParamInfo<BusCase>& info) { return info.param.name; });
}  // namespace adas
