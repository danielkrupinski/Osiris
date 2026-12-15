#pragma once

#include <MemoryPatterns/PatternTypes/UiItem3dPanelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct UiItem3dPanelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<SetItemItemIdFunction, "CF 48 8B D0 48 8B 5C 24 ? 48 83 C4 ? 5F E9 ? ? ? ?"_patt.add(15).abs()>()
            .template addPattern<OffsetToItem3dPanelUnknownField, "48 8B D7 ? 8D 4E ? FF 15 ? ? ? ? ? 89 76 ?"_patt.add(16).read()>()
            .template addPattern<OffsetToStartWeaponLookAt, "66 C7 86 ? ? ? ? 01 00 8B"_patt.add(3).read()>()
            .template addPattern<OffsetToItem3dPanelProperties, "8E ? ? ? ? 48 8D 45 ? C6"_patt.add(1).read()>();
    }
};
