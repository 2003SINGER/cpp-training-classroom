#pragma once

#include "Point.hpp"

#include <array>

namespace adas
{
class Direction final
{
public:
    static const Direction& GetDirection(char heading) noexcept;

    const Point& Move() const noexcept;
    const Direction& LeftOne() const noexcept;
    const Direction& RightOne() const noexcept;
    char GetHeading() const noexcept { return heading; }

private:
    constexpr Direction(unsigned index, char heading) noexcept : index(index), heading(heading)
    {
    }

    static const std::array<Direction, 4> directions;

    unsigned index;
    char heading;
};
}  // namespace adas
