#pragma once

#include <MemoryPatterns/PatternTypes/GameRulesPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GameRulesPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<GameRulesPointer, "F6 ? ? 0F 85 ? ? ? ? ? 8B ? ? ? ? ? ? 85 ? 0F"_patt.add(12).abs()>()
            .template addPattern<RoundStartTimeOffset, "41 ? 48 8B C2 F3 0F 11"_patt.add(1).read()>()
            .template addPattern<OffsetToRoundRestartTime, "0F 84 ? ? ? ? F3 0F 10 43 ? 48 8D 55 ? F3"_patt.add(10).read()>()
            .template addPattern<OffsetToRoundLength, "43 ? 0F 5B C0 48 83"_patt.add(1).read()>()
            .template addPattern<OffsetToRoundWinStatus, "8D 35 ? ? ? ? 8B ? ? ? ? ? EB"_patt.add(8).read()>();
    }
};
