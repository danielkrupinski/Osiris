#pragma once

#include <MemoryPatterns/PatternTypes/TextEntryPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct TextEntryPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(TextEntrySetTextFunction, "8B 89 ? ? ? ? E8 ? ? ? ? B0"_patt.add(7).abs());
    }
};
