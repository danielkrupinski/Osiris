#pragma once

#include <CS2/Classes/VMatrix.h>
#include <CS2/Constants/AspectRatio.h>
#include <MemoryPatterns/PatternTypes/ClientPatternTypes.h>

template <typename HookContext>
class ViewToProjectionMatrix {
public:
    HookContext& hookContext;

    [[nodiscard]] float getFovScale() const noexcept
    {
        if (matrix())
            return matrix()->m[1][1] / cs2::kDefaultAspectRatio;
        return 1.0f;
    }

    [[nodiscard]] std::optional<float> transformY(float yInViewSpace) const noexcept
    {
        if (matrix())
            return yInViewSpace * matrix()->m[1][1];
        return {};
    }

private:
    [[nodiscard]] decltype(auto) matrix() const
    {
        return hookContext.patternSearchResults().template get<ViewToProjectionMatrixPointer>();
    }
};
