#include "CmderFactory.hpp"

namespace adas
{
CmderList CmderFactory::GetCmders(const std::string& commands, VehicleType vehicleType) const
{
    const auto& commandMap = GetCommandMap(vehicleType);
    CmderList cmders;
    for (const auto cmd : commands) {
        const auto it = commandMap.find(cmd);
        if (it != commandMap.end()) {
            cmders.push_back(it->second);
        }
    }
    return cmders;
}
const CmderFactory::CommandMap& CmderFactory::GetCommandMap(VehicleType vehicleType) const noexcept
{
    switch (vehicleType) {
    case VehicleType::SportsCar:
        return sportsCarCmderMap;
    case VehicleType::Bus:
        return busCmderMap;
    case VehicleType::Normal:
    default:
        return cmderMap;
    }
}
}  // namespace adas
