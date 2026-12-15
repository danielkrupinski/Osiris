#pragma once

#include <MemoryPatterns/PatternTypes/PanoramaLabelPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PanoramaLabelPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<LabelPanelConstructorPointer, "C8 E8 ? ? ? ? 48 8B F0 48 8B 57"_patt.add(2).abs()>()
            .template addPattern<SetLabelTextFunctionPointer, "C6 44 24 ? ? 41 B8 ? ? ? ? E8 ? ? ? ? 48 83"_patt.add(12).abs()>()
            .template addPattern<LabelPanelObjectSize, "66 0F 6E F6 B9 ? ? ? ?"_patt.add(5).read()>();
    }
};
