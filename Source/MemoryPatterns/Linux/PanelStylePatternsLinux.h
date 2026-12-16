#pragma once

#include <MemoryPatterns/PatternTypes/PanelStylePatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanelStylePatterns {
    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .ADD_PATTERN(SetPanelStylePropertyFunctionPointer, "DF 31 D2 E8 ? ? ? ? 48 8B"_patt.add(4).abs())
            .ADD_PATTERN(PointerToStylePropertySymbols, "4C 8D 3D ? ? ? ? 44 0F"_patt.add(3).abs());
    }
};
