#pragma once

#include <cstdint>

#include <MemoryPatterns/PatternTypes/UiPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SetParentFunctionOffset, "59 ? 48 8B 03 48 8B B8 ? ? ? ? 48 85 D2"_patt.add(8).read()>()
            .template addPattern<SetVisibleFunctionOffset, "EB 0F 49 8B 4F ? 33 D2 48 8B 01 FF 90 ? ? ? ?"_patt.add(13).read()>()
            .template addPattern<GetAttributeStringFunctionOffset, "12 48 8B 01 FF 90 ? ? ? ? 48 8B ? 48 85 C0 74 ? 80 38 00 74 ? 48 8D 4C"_patt.add(6).read()>()
            .template addPattern<SetAttributeStringFunctionOffset, "FF 90 ? ? ? ? 48 83 C6 ? 48 3B ? 75 ? 4C"_patt.add(2).read()>();
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .template addPattern<ChildPanelsVectorOffset, "83 ? ? 00 0F 84 ? ? ? ? 48 8B ? ? 0C ? 88"_patt.add(2).read()>()
            .template addPattern<PanelClassesVectorOffset, "48 63 88 ? ? ? ? 45 33 C0"_patt.add(3).read()>()
            .template addPattern<PanelStyleOffset, "D2 E8 ? ? ? ? 48 8D 43 ? 48"_patt.add(9).read()>()
            .template addPattern<ParentWindowOffset, "48 89 ? ? 48 85 ? 75 ? 48 85"_patt.add(3).read()>()
            .template addPattern<OffsetToPanelId, "48 39 77 ? 48 8D 4F"_patt.add(3).read()>()
            .template addPattern<OffsetToPanelFlags, "41 80 ? ? ? ? ? ? 8B 01 83"_patt.add(3).read()>()
            .template addPattern<OffsetToPanelHandle, "49 8B 80 ? ? ? ? 48 89 02"_patt.add(3).read()>();
    }
};
