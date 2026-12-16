#pragma once

#include <MemoryPatterns/PatternTypes/WeaponPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct WeaponPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToClipAmmo, "75 07 8B 81 ? ? ? ? C3 8B 81 ? ? ? ?"_patt.add(11).read())
            .ADD_PATTERN(OffsetToWeaponMode, "C3 48 63 91 ? ? ? ? 48"_patt.add(4).read())
            .ADD_PATTERN(OffsetToWeaponSceneObjectUpdaterHandle, "54 24 ? 48 8B ? E8 ? ? ? ? 48 89 ? ? ? ? ? B2"_patt.add(14).read())
            .ADD_PATTERN(PointerToGetInaccuracyFunction, "48 89 5C 24 ? 55 56 57 48 81 EC ? ? ? ? 44"_patt);
    }
};
