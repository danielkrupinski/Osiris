#pragma once

#include <MemoryPatterns/PatternTypes/UiEnginePatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaUiEnginePatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<UiEnginePointer, "48 89 3D ? ? ? ? E8 ? ? ? ? 48 8B 3D ? ? ? ? E8 ? ? ? ? 48"_patt.add(3).abs()>();
    }

    [[nodiscard]] static consteval auto addPanoramaPatterns(auto panoramaPatterns) noexcept
    {
        return panoramaPatterns
            .template addPattern<GetPanelPointerFunctionPointer, "8B 16 31 C9"_patt>()
            .template addPattern<RunScriptFunctionPointer, "55 48 8D 05 ? ? ? ? 48 89 E5 41 57 49 89 ? 41 56 48 8D 3D ? ? ? ? 4D 89 C6"_patt>()
            .template addPattern<MakeSymbolFunctionPointer, "48 85 ? 0F 84 ? ? ? ? 55 48 89 E5 41 57 41 56 41 55 41 54 53 48 89 F3 48 83"_patt>()
            .template addPattern<OnDeletePanelFunctionPointer, "48 85 F6 0F 84 ? ? ? ? 55 48 89 E5 41 56 41 55 41 54 49 89 FC"_patt>()
            .template addPattern<RegisterEventHandlerFunctionPointer, "55 48 8D 05 ? ? ? ? 48 89 E5 41 ? 41 ? 49 89 ? 41 ? 48 8D 3D ? ? ? ? 49 89"_patt>();
    }
};
