#pragma once

#include <MemoryPatterns/PatternTypes/EntityPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct EntityPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToGameSceneNode, "24 ? ? ? ? 48 8B 98 ? ? ? ? 90"_patt.add(8).read()>()
            .template addPattern<OffsetToHealth, "01 48 8B D9 ? ? C7 81 ? ? ? ?"_patt.add(8).read()>()
            .template addPattern<OffsetToLifeState, "0F B6 81 ? ? ? ? 3B C2"_patt.add(3).read()>()
            .template addPattern<OffsetToTeamNumber, "44 0F B6 89 ? ? ? ? 41 3B"_patt.add(4).read()>()
            .template addPattern<OffsetToVData, "89 ? ? ? ? 48 85 C9 74 ? 48 8B 49 ? 48 8D"_patt.add(1).read()>()
            .template addPattern<OffsetToRenderComponent, "0F 84 ? ? ? ? 49 8B 8D ? ? ? ? 48 85 C9"_patt.add(9).read()>()
            .template addPattern<OffsetToOwnerEntity, "44 8B 81 ? ? ? ? 4C 8B DA 4C"_patt.add(3).read()>()
            .template addPattern<GetAbsOriginFunction, "F8 ? 75 ? E8 ? ? ? ? F3"_patt.add(5).abs()>();
    }
};
