#include "CmderFactory.hpp"

namespace adas
{
CmderList CmderFactory::GetCmders(const std::string& commands, VehicleType vehicleType) const
{
    const auto& commandMap = vehicleType == VehicleType::SportsCar ? sportsCarCmderMap : cmderMap;
    CmderList cmders;
    for (const auto cmd : commands) {
        const auto it = commandMap.find(cmd);
        if (it != commandMap.end()) {
            cmders.push_back(it->second);
        }
    }
    return cmders;
}
}  // namespace adas
