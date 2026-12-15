#pragma once

#include <MemoryPatterns/PatternTypes/UiPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiEnginePatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<UiEnginePointer, "48 89 78 ? 48 89 0D ? ? ? ?"_patt.add(7).abs()>();
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .template addPattern<GetPanelPointerFunctionPointer, "4C 63 0A 4C 8B DA"_patt>()
            .template addPattern<RunScriptFunctionPointer, "4C 89 4C 24 ? 4C 89 44 24 ? 48 89 54 24 ? 55 53 56 57 41 54 41 56"_patt>()
            .template addPattern<MakeSymbolFunctionPointer, "40 55 56 48 83 EC ? 48 63"_patt>()
            .template addPattern<OnDeletePanelFunctionPointer, "48 85 D2 0F 84 ? ? ? ? 48 89 ? 24 ? 57 48 83 EC ? 48"_patt>()
            .template addPattern<RegisterEventHandlerFunctionPointer, "48 89 5C 24 ? 66 89 54 24 ? 55 56 57 41 56 41 57 48 83 EC ? 48 8D 05 ? ? ? ? 48 C7 44 24 28 ? ? ? ? 48 89 44 24 ? 4D"_patt>();
    }
};
