#pragma once

#include <MemoryPatterns/PatternTypes/SceneSystemPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct SceneSystemPatterns {
    [[nodiscard]] static consteval auto addSceneSystemPatterns(auto sceneSystemPatterns) noexcept
    {
        return sceneSystemPatterns
            .template addPattern<SceneSystemPointer, "72 ? ? 8B ? ? ? ? ? 48 8D 0D ? ? ? ? 48"_patt.add(12).abs()>()
            .template addPattern<DeleteSceneObjectFunctionPointer, "48 85 D2 0F 84 ? ? ? ? 48 8B C4 48 89 50"_patt>()
            .template addPattern<AllocateAttributeListFunctionPointer, "40 55 48 83 EC ? 48 83 BA"_patt>();
    }
};
