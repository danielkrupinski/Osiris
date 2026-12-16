#pragma once

#include <MemoryPatterns/PatternTypes/PlantedC4PatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlantedC4Patterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(PlantedC4sPointer, "8B 0E 48 8B 1D ? ? ? ?"_patt.add(5).abs())
            .ADD_PATTERN(BombSiteOffset, "41 0F 2F C2 0F 86 ? ? ? ? 8B ? ? ? ? ?"_patt.add(12).read())
            .ADD_PATTERN(BombTickingOffset, "44 38 ? ? ? ? ? 74 ? 49 8B ? E8 ? ? ? ? 83"_patt.add(3).read())
            .ADD_PATTERN(BombBlowTimeOffset, "F3 0F 10 87 ? ? ? ? F3 0F 11 06"_patt.add(4).read())
            .ADD_PATTERN(BombDefuserOffset, "EC ? ? ? ? 48 8B ? E8 ? ? ? ? 8B ? ? ? ? ? 45 33 ? 4C"_patt.add(15).read())
            .ADD_PATTERN(BombDefuseEndTimeOffset, "8D 3D ? ? ? ? 48 8D 8B ? ? ? ?"_patt.add(9).read());
    }
};
