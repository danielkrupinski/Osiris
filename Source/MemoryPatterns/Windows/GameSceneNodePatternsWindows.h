#pragma once

#include <MemoryPatterns/PatternTypes/GameSceneNodePatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GameSceneNodePatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToGameSceneNodeOwner, "44 39 ? ? ? ? ? 75 ? 48 8B ? ? EB 03"_patt.add(12).read()>()
            .template addPattern<OffsetToChildGameSceneNode, "75 04 85 F6 74 ? ? 8B ? ? 48"_patt.add(9).read()>()
            .template addPattern<OffsetToNextSiblingGameSceneNode, "09 48 8B ? 48 8B ? FF 50 ? 48 8B ? ? 48 85 ? 75"_patt.add(13).read()>();
    }
};
