#pragma once

#include <MemoryPatterns/PatternTypes/WeaponVDataPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct WeaponVDataPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToWeaponName, "? ? ? ? 48 85 C9 48 0F 45 D9 BA"_patt.read()>()
            .template addPattern<OffsetToWeaponSpread, "11 0F 4C 8D 8F ? ? ? ?"_patt.add(5).read()>();
    }
};
