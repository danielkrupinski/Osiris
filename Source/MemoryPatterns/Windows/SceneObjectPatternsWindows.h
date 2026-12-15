#pragma once

#include <MemoryPatterns/PatternTypes/SceneObjectPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct SceneObjectPatterns {
    [[nodiscard]] static consteval auto addSceneSystemPatterns(auto sceneSystemPatterns) noexcept
    {
        return sceneSystemPatterns
            .template addPattern<OffsetToSceneObjectFlags, "CC F6 83 ? ? ? ?"_patt.add(3).read()>()
            .template addPattern<OffsetToSceneObjectClass, "48 83 EC ? 0F B6 82 ? ? ? ? 45"_patt.add(7).read()>()
            .template addPattern<OffsetToSceneObjectAttributes, "BA ? ? ? ? 00 48 8B EA 0F"_patt.add(1).read()>()
            .template addPattern<OffsetToSceneObjectRenderableFlags, "75 ? 48 8B 83 ? ? ? ? 48 C1"_patt.add(5).read()>();
    }
};
