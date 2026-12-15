#pragma once

#include <MemoryPatterns/PatternTypes/GlowSceneObjectPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GlowSceneObjectPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToGlowSceneObjectEntity, "48 89 B0 ? ? ? ? 48 8B ? ? 48 85 C0"_patt.add(3).read()>()
            .template addPattern<OffsetToGlowSceneObjectAttachedSceneObject, "48 89 ? 48 89 ? ? ? ? ? 48 8B ? 48 8B ? ? ? ? ? 48"_patt.add(6).read()>();
    }
};
