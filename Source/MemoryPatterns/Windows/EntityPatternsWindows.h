#pragma once

#include <MemoryPatterns/PatternTypes/EntityPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct EntityPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToGameSceneNode, "24 ? ? ? ? 48 8B 98 ? ? ? ? 90"_patt.add(8).read())
            .ADD_PATTERN(OffsetToHealth, "01 48 8B D9 ? ? C7 81 ? ? ? ?"_patt.add(8).read())
            .ADD_PATTERN(OffsetToLifeState, "0F B6 81 ? ? ? ? 3B C2"_patt.add(3).read())
            .ADD_PATTERN(OffsetToTeamNumber, "44 0F B6 89 ? ? ? ? 41 3B"_patt.add(4).read())
            .ADD_PATTERN(OffsetToVData, "89 ? ? ? ? 48 85 C9 74 ? 48 8B 49 ? 48 8D"_patt.add(1).read())
            .ADD_PATTERN(OffsetToRenderComponent, "0F 84 ? ? ? ? 49 8B 8D ? ? ? ? 48 85 C9"_patt.add(9).read())
            .ADD_PATTERN(OffsetToOwnerEntity, "44 8B 81 ? ? ? ? 4C 8B DA 4C"_patt.add(3).read())
            .ADD_PATTERN(GetAbsOriginFunction, "F8 ? 75 ? E8 ? ? ? ? F3"_patt.add(5).abs());
    }
};
