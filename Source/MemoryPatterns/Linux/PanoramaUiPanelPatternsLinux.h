#pragma once

#include <MemoryPatterns/PatternTypes/UiPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SetParentFunctionOffset, "48 8B 90 ? ? ? ? 48 85 F6 74 16"_patt.add(3).read()>()
            .template addPattern<SetVisibleFunctionOffset, "48 8B 07 FF 90 ? ? ? ? 4C 89 F6 48 89 DF E8"_patt.add(5).read()>()
            .template addPattern<GetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 48 8D BD ? ? ? ? 48 89 85"_patt.add(2).read()>()
            .template addPattern<SetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 44 8B ? ? ? ? ? 4D 8B 3C 24 45 85"_patt.add(2).read()>();
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .template addPattern<ChildPanelsVectorOffset, "A8 ? 0F 85 ? ? ? ? 8B ? ? 85 D2"_patt.add(10).read()>()
            .template addPattern<PanelClassesVectorOffset, "97 ? ? ? ? 85 D2 7E ? 48 8B 87"_patt.add(1).read()>()
            .template addPattern<PanelStyleOffset, "67 ? 53 48 83"_patt.add(1).read()>()
            .template addPattern<ParentWindowOffset, "? 48 85 D2 74 ? 48 89 53"_patt.read()>()
            .template addPattern<OffsetToPanelId, "50 ? ? 83 ? ? 00 0F 84 ? ? ? ? ? 8D"_patt.add(5).read()>()
            .template addPattern<OffsetToPanelFlags, "3E 41 F6 87 ? ? ? ?"_patt.add(4).read()>()
            .template addPattern<OffsetToPanelHandle, "48 8B 86 ? ? ? ? C3"_patt.add(3).read()>();
    }
};
