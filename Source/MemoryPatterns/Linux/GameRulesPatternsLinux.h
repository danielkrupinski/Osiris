#pragma once

#include <MemoryPatterns/PatternTypes/GameRulesPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct GameRulesPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(GameRulesPointer, "FF 53 ? 48 83 3D ? ? ? ? 00 74"_patt.add(6).abs(5))
            .ADD_PATTERN(RoundStartTimeOffset, "44 8B 67 ? 44 89 E0 F7 D0"_patt.add(3).read())
            .ADD_PATTERN(OffsetToRoundRestartTime, "F3 0F 10 50 ? 0F 2F C8 44"_patt.add(4).read())
            .ADD_PATTERN(OffsetToRoundLength, "0F 2A 43 ? 48 8B 5D"_patt.add(3).read())
            .ADD_PATTERN(OffsetToRoundWinStatus, "B8 ? ? ? ? 00 0F 85 ? ? ? ? BA"_patt.add(1).read());
    }
};
