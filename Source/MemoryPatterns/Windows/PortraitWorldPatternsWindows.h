#pragma once

#include <MemoryPatterns/PatternTypes/PortraitWorldPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PortraitWorldPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToPortraitWorldEntities, "48 63 ? ? 45 33 ED 4D"_patt.add(3).read()>()
            .template addPattern<OffsetToPortraitWorldMapEntities, "4C 63 ? ? ? ? ? 42 8B 1C"_patt.add(3).read()>();
    }
};
