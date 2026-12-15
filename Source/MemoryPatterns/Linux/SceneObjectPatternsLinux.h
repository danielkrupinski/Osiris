#pragma once

#include <MemoryPatterns/PatternTypes/SceneObjectPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct SceneObjectPatterns {
    [[nodiscard]] static consteval auto addSceneSystemPatterns(auto sceneSystemPatterns) noexcept
    {
        return sceneSystemPatterns
            .template addPattern<OffsetToSceneObjectFlags, "85 ? ? ? ? 41 F6 84 24 ? ? ? ? 20 0F 85"_patt.add(9).read()>()
            .template addPattern<OffsetToSceneObjectClass, "0F B6 ? ? ? ? ? 48 05"_patt.add(3).read()>()
            .template addPattern<OffsetToSceneObjectAttributes, "74 ? 4D 8B A6 ? ? ? ? 4D"_patt.add(5).read()>()
            .template addPattern<OffsetToSceneObjectRenderableFlags, "49 8B 54 24 ? 48 89 D0"_patt.add(4).read()>();
    }
};
