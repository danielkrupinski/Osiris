#pragma once

#include <MemoryPatterns/PatternTypes/SliderPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct SliderPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SliderSetValueFunction, "CE 48 8B CF E8 ? ? ? ? 0F 28 74 24 ? 48 8B 74"_patt.add(5).abs()>();
    }
};
