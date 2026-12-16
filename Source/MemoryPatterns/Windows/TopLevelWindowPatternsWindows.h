#pragma once

#include <MemoryPatterns/PatternTypes/TopLevelWindowPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct TopLevelWindowPatterns {
    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .ADD_PATTERN(UiScaleFactorOffset, "F3 0F 11 49 ? 48 8B F9"_patt.add(4).read());
    }
};
