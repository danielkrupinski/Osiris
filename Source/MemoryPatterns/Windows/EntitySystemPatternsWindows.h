#pragma once

#include <MemoryPatterns/PatternTypes/EntitySystemPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct EntitySystemPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<EntitySystemPointer, "48 89 ? ? ? ? ? 4C 63 ? ? ? ? ? 44 3B ? ? ? ? ? 0F"_patt.add(3).abs()>()
            .template addPattern<EntityListOffset, "48 8D ? ? E8 ? ? ? ? 8D 85"_patt.add(3).read()>()
            .template addPattern<OffsetToEntityClasses, "74 07 48 8B ? ? ? ? ? 48 8B 4C 29"_patt.add(5).read()>();
    }
};
