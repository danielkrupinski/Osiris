#pragma once

#include <MemoryPatterns/PatternTypes/ConVarPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct ConVarPatterns {
    [[nodiscard]] static consteval auto addTier0Patterns(auto tier0Patterns) noexcept
    {
        return tier0Patterns
            .ADD_PATTERN(OffsetToConVarValueType, "E4 74 ? 41 0F B7 ? ?"_patt.add(7).read())
            .ADD_PATTERN(OffsetToConVarValue, "AF ? 48 8B CE 8D ? ?"_patt.add(7).read());
    }
};
