#pragma once

#include <cstring>

#include <CS2/Classes/Color.h>
#include <CS2/Classes/CSceneObject.h>
#include <MemoryPatterns/PatternTypes/ClientPatternTypes.h>
#include <Platform/Macros/IsPlatform.h>

template <typename HookContext>
class SceneObjectAttributes {
public:
    SceneObjectAttributes(HookContext& hookContext, cs2::SceneObjectAttributes* attributes) noexcept
        : hookContext{hookContext}
        , attributes{attributes}
    {
    }

    void setAttributeFloat(unsigned int attributeNameHash, float value) const noexcept
    {
        if (!attributes)
            return;

        float float4[]{value, value, value, value};
        setAttributeFloat4(attributeNameHash, float4);
    }

    void setAttributeColor3(unsigned int attributeNameHash, cs2::Color color) const noexcept
    {
        if (!attributes)
            return;

        float colorFloat[]{color.r() / 255.0f, color.g() / 255.0f, color.b() / 255.0f, 0.0f};
        setAttributeFloat4(attributeNameHash, colorFloat);
    }

private:
    void setAttributeFloat4(unsigned int attributeNameHash, float (&value)[4]) const noexcept
    {
        const auto setSceneObjectAttributeFloat4 = hookContext.patternSearchResults().template get<SetSceneObjectAttributeFloat4>();
        if (!setSceneObjectAttributeFloat4)
            return;

#if IS_WIN64()
        setSceneObjectAttributeFloat4(&attributes->floatAttributes, attributeNameHash, value);
#elif IS_LINUX()
        double temp[2];
        static_assert(sizeof(value) == sizeof(temp));
        std::memcpy(&temp, &value, sizeof(value));
        setSceneObjectAttributeFloat4(&attributes->floatAttributes, attributeNameHash, temp[0], temp[1]);
#endif
    }

    HookContext& hookContext;
    cs2::SceneObjectAttributes* attributes;
};
