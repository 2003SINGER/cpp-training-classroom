#include "CmderFactory.hpp"

namespace adas
{
std::list<CmderFactory::Cmder> CmderFactory::GetCmders(const std::string& commands) const
{
    std::list<Cmder> cmders;
    for (const auto cmd : commands) {
        const auto it = cmderMap.find(cmd);
        if (it != cmderMap.end()) {
            cmders.push_back(it->second);
        }
    }
    return cmders;
}
}  // namespace adas
