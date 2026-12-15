#pragma once

#include <MemoryPatterns/PatternTypes/Ui3dPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct Ui3dPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToPortraitWorld, "84 ? ? ? ? ? ? ? ? 8B B0 ? ? ? ? 48 8D"_patt.add(8).read()>()
            .template addPattern<OffsetTo3dPanelFov, "2E 83 ? ? ? ? C6 83 ? ? ? ? ? 7A"_patt.add(2).read()>()
            .template addPattern<OffsetTo3dPanelFovWeight, "84 ? ? ? ? C7 83 ? ? ? ? 00 00 00 00 F3 0F 11"_patt.add(7).read()>();
    }
};
