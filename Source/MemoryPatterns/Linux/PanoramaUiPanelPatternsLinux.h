#pragma once

#include <MemoryPatterns/PatternTypes/UiPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(SetParentFunctionOffset, "48 8B 90 ? ? ? ? 48 85 F6 74 16"_patt.add(3).read())
            .ADD_PATTERN(SetVisibleFunctionOffset, "48 8B 07 FF 90 ? ? ? ? 4C 89 F6 48 89 DF E8"_patt.add(5).read())
            .ADD_PATTERN(GetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 48 8D BD ? ? ? ? 48 89 85"_patt.add(2).read())
            .ADD_PATTERN(SetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 44 8B ? ? ? ? ? 4D 8B 3C 24 45 85"_patt.add(2).read());
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .ADD_PATTERN(ChildPanelsVectorOffset, "A8 ? 0F 85 ? ? ? ? 8B ? ? 85 D2"_patt.add(10).read())
            .ADD_PATTERN(PanelClassesVectorOffset, "97 ? ? ? ? 85 D2 7E ? 48 8B 87"_patt.add(1).read())
            .ADD_PATTERN(PanelStyleOffset, "67 ? 53 48 83"_patt.add(1).read())
            .ADD_PATTERN(ParentWindowOffset, "? 48 85 D2 74 ? 48 89 53"_patt.read())
            .ADD_PATTERN(OffsetToPanelId, "50 ? ? 83 ? ? 00 0F 84 ? ? ? ? ? 8D"_patt.add(5).read())
            .ADD_PATTERN(OffsetToPanelFlags, "3E 41 F6 87 ? ? ? ?"_patt.add(4).read())
            .ADD_PATTERN(OffsetToPanelHandle, "48 8B 86 ? ? ? ? C3"_patt.add(3).read());
    }
};
