#pragma once

#include <MemoryPatterns/PatternTypes/PlayerControllerPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerControllerPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToBasePawnHandle, "0F B6 81 ? ? ? ? 84 C0 75 ? 8B ? ? ? ? ?"_patt.add(13).read())
            .ADD_PATTERN(OffsetToPlayerColor, "74 08 8B ? ? ? ? ? EB 05"_patt.add(4).read());
    }
};
