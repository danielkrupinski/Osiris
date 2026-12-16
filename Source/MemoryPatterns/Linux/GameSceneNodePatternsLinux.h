#pragma once

#include <MemoryPatterns/PatternTypes/GameSceneNodePatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GameSceneNodePatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToGameSceneNodeOwner, "11 85 ? ? ? ? 49 8B 45 ? 41"_patt.add(9).read())
            .ADD_PATTERN(OffsetToChildGameSceneNode, "24 ? 48 85 DB 74 ? 48 89 DF E8 ? ? ? ? 48 8B"_patt.add(1).read())
            .ADD_PATTERN(OffsetToNextSiblingGameSceneNode, "? 48 85 DB 75 ? 49 8B 04 24 4C 89 E7 FF 50"_patt.read());
    }
};
