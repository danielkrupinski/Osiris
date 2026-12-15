#pragma once

#include <MemoryPatterns/PatternTypes/HostageServicesPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct HostageServicesPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToCarriedHostage, "07 C7 47 ? FF FF FF FF C3"_patt.add(3).read()>();
    }
};
