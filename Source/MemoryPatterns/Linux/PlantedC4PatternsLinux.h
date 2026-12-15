#pragma once

#include <MemoryPatterns/PatternTypes/PlantedC4PatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlantedC4Patterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<PlantedC4sPointer, "80 BF ? ? ? ? 00 0F 84 ? ? ? ? 48 8B 05 ? ? ? ? 48"_patt.add(16).abs()>()
            .template addPattern<BombSiteOffset, "? ? ? ? 41 B9 FF FF FF FF 66 0F EF C0 4C"_patt.read()>()
            .template addPattern<BombTickingOffset, "EC ? ? ? ? 80 BF ? ? ? ? 00 0F 84 ? ? ? ? 80 BF"_patt.add(7).read()>()
            .template addPattern<BombBlowTimeOffset, "? ? ? ? F3 0F 5C C1 0F 2F E0 0F 87 ? ? ? ? ? 8B"_patt.read()>()
            .template addPattern<BombDefuserOffset, "41 8B BE ? ? ? ? 45 8B"_patt.add(3).read()>()
            .template addPattern<BombDefuseEndTimeOffset, "74 ? F3 0F 10 80 ? ? ? ? 4C"_patt.add(6).read()>();
    }
};
