#include "Direction.hpp"

namespace adas
{
const std::array<Direction, 4> Direction::directions{{
    {0, 'E'}, {1, 'S'}, {2, 'W'}, {3, 'N'},
}};

const Direction& Direction::GetDirection(char heading) noexcept
{
    for (const auto& direction : directions) {
        if (direction.heading == heading) {
            return direction;
        }
    }
    return directions.back();
}

const Point& Direction::Move() const noexcept
{
    // Same order as directions: E, S, W, N.
    static constexpr Point steps[] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    return steps[index];
}

const Direction& Direction::LeftOne() const noexcept
{
    return directions[(index + directions.size() - 1) % directions.size()];
}

const Direction& Direction::RightOne() const noexcept
{
    return directions[(index + 1) % directions.size()];
}
}  // namespace adas
