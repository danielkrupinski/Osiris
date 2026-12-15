#pragma once

#include <MemoryPatterns/PatternTypes/PlayerControllerPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerControllerPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToBasePawnHandle, "84 C0 75 ? 8B 8F ? ? ? ?"_patt.add(6).read()>()
            .template addPattern<OffsetToPlayerColor, "E8 ? ? ? ? 84 C0 74 ? 8B 83 ? ? ? ? 48 8B"_patt.add(11).read()>();
    }
};
