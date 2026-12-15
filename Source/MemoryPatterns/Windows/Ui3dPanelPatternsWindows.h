#pragma once

#include <MemoryPatterns/PatternTypes/Ui3dPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct Ui3dPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToPortraitWorld, "56 ? 8B 92"_patt.add(1).read()>()
            .template addPattern<OffsetTo3dPanelFov, "0F 2E 83 ? ? ? ? C6"_patt.add(3).read()>()
            .template addPattern<OffsetTo3dPanelFovWeight, "0E F3 0F 11 83 ? ? ? ? 89 ? ? ? ? ?"_patt.add(11).read()>();
    }
};
