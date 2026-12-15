#pragma once

#include <MemoryPatterns/PatternTypes/UiItem3dPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct UiItem3dPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SetItemItemIdFunction, "70 ? 48 85 D2 48 0F 44 D1 E9 ? ? ? ?"_patt.add(10).abs()>()
            .template addPattern<OffsetToItem3dPanelUnknownField, "41 39 44 24 ? 44"_patt.add(4).read()>()
            .template addPattern<OffsetToStartWeaponLookAt, "B8 01 00 00 00 66 89 87 ? ? ? ? C3"_patt.add(8).read()>()
            .template addPattern<OffsetToItem3dPanelProperties, "48 89 DF 49 8D 8C 24 ? ? ? ?"_patt.add(7).read()>();
    }
};
