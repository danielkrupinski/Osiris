#pragma once

#include <MemoryPatterns/PatternTypes/EntityPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct EntityPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToGameSceneNode, "2C E0 49 8B 85 ? ? ? ?"_patt.add(5).read()>()
            .template addPattern<OffsetToHealth, "EC ? 8B ? ? ? ? ? 85 ? 7F ? 48"_patt.add(4).read()>()
            .template addPattern<OffsetToLifeState, "0F B6 97 ? ? ? ? 39 F2"_patt.add(3).read()>()
            .template addPattern<OffsetToTeamNumber, "? ? ? ? 02 48 8D 05 ? ? ? ? 74 ? 48"_patt.read()>()
            .template addPattern<OffsetToVData, "? ? ? ? 5A 59 48 85 C0 74 ? 4C"_patt.read()>()
            .template addPattern<OffsetToRenderComponent, "49 8B BC 24 ? ? ? ? 48 85 FF 74 ? 8B 47"_patt.add(4).read()>()
            .template addPattern<OffsetToOwnerEntity, "8B 8B ? ? ? ? 83 F9 FF 75"_patt.add(2).read()>()
            .template addPattern<GetAbsOriginFunction, "4C 8B ? E8 ? ? ? ? F3 0F 10 05"_patt.add(4).abs()>();
    }
};
