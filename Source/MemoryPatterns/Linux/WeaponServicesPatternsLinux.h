#pragma once

#include <MemoryPatterns/PatternTypes/WeaponServicesPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct WeaponServicesPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToActiveWeapon, "09 D0 89 43 ? 48 85"_patt.add(4).read())
            .ADD_PATTERN(OffsetToWeapons, "8B 57 ? 48 8B 4F ? 8D"_patt.add(2).read());
    }
};
