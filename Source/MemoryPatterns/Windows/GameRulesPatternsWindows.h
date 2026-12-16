#pragma once

#include <MemoryPatterns/PatternTypes/GameRulesPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GameRulesPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(GameRulesPointer, "F6 ? ? 0F 85 ? ? ? ? ? 8B ? ? ? ? ? ? 85 ? 0F"_patt.add(12).abs())
            .ADD_PATTERN(RoundStartTimeOffset, "41 ? 48 8B C2 F3 0F 11"_patt.add(1).read())
            .ADD_PATTERN(OffsetToRoundRestartTime, "0F 84 ? ? ? ? F3 0F 10 43 ? 48 8D 55 ? F3"_patt.add(10).read())
            .ADD_PATTERN(OffsetToRoundLength, "43 ? 0F 5B C0 48 83"_patt.add(1).read())
            .ADD_PATTERN(OffsetToRoundWinStatus, "8D 35 ? ? ? ? 8B ? ? ? ? ? EB"_patt.add(8).read());
    }
};
