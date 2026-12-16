#pragma once

#include <cstdint>

#include <MemoryPatterns/PatternTypes/UiPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(SetParentFunctionOffset, "59 ? 48 8B 03 48 8B B8 ? ? ? ? 48 85 D2"_patt.add(8).read())
            .ADD_PATTERN(SetVisibleFunctionOffset, "EB 0F 49 8B 4F ? 33 D2 48 8B 01 FF 90 ? ? ? ?"_patt.add(13).read())
            .ADD_PATTERN(GetAttributeStringFunctionOffset, "12 48 8B 01 FF 90 ? ? ? ? 48 8B ? 48 85 C0 74 ? 80 38 00 74 ? 48 8D 4C"_patt.add(6).read())
            .ADD_PATTERN(SetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 48 83 C6 ? 48 3B ? 75 ? 4C"_patt.add(2).read());
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .ADD_PATTERN(ChildPanelsVectorOffset, "83 ? ? 00 0F 84 ? ? ? ? 48 8B ? ? 0C ? 88"_patt.add(2).read())
            .ADD_PATTERN(PanelClassesVectorOffset, "48 63 88 ? ? ? ? 45 33 C0"_patt.add(3).read())
            .ADD_PATTERN(PanelStyleOffset, "D2 E8 ? ? ? ? 48 8D 43 ? 48"_patt.add(9).read())
            .ADD_PATTERN(ParentWindowOffset, "48 89 ? ? 48 85 ? 75 ? 48 85"_patt.add(3).read())
            .ADD_PATTERN(OffsetToPanelId, "48 39 77 ? 48 8D 4F"_patt.add(3).read())
            .ADD_PATTERN(OffsetToPanelFlags, "41 80 ? ? ? ? ? ? 8B 01 83"_patt.add(3).read())
            .ADD_PATTERN(OffsetToPanelHandle, "49 8B 80 ? ? ? ? 48 89 02"_patt.add(3).read());
    }
};
