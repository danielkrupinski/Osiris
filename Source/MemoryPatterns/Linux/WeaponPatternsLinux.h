#pragma once

#include <MemoryPatterns/PatternTypes/WeaponPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct WeaponPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToClipAmmo, "74 ? 8B 87 ? ? ? ? C3"_patt.add(4).read())
            .ADD_PATTERN(OffsetToWeaponMode, "07 48 63 B7 ? ? ? ?"_patt.add(4).read())
            .ADD_PATTERN(OffsetToWeaponSceneObjectUpdaterHandle, "48 89 83 ? ? ? ? BE ? ? ? ? 48 89 DF"_patt.add(3).read())
            .ADD_PATTERN(PointerToGetInaccuracyFunction, "55 48 89 E5 41 57 41 56 41 55 49 89 D5 41 54 49 89 F4 53 48 89 FB 48 83 EC ? E8 ? ? ? ? 48 85"_patt);
    }
};
