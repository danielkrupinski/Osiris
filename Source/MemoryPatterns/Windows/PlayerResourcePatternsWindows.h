#pragma once

#include <MemoryPatterns/PatternTypes/PlayerResourcePatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerResourcePatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<PointerToPlayerResource, "80 ? ? ? ? ? ? 48 83 3D ? ? ? ? 00 0F"_patt.add(10).abs(5)>()
            .template addPattern<GetBombsiteACenter, "54 24 ? E8 ? ? ? ? EB 0A"_patt.add(4).abs()>()
            .template addPattern<GetBombsiteBCenter, "EB 0A 48 8D 54 24 ? E8 ? ? ? ? F2"_patt.add(8).abs()>();
    }
};
