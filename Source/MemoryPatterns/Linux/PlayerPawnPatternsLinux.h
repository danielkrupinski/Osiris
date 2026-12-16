#pragma once

#include <MemoryPatterns/PatternTypes/PlayerPawnPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerPawnPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(OffsetToPlayerPawnImmunity, "BC 24 ? ? ? ? 45 84 FF 75"_patt.add(2).read())
            .ADD_PATTERN(OffsetToWeaponServices, "48 8B BE ? ? ? ? 48 8D 35 ? ? ? ? E8 ? ? ? ? 48 89 C2"_patt.add(3).read())
            .ADD_PATTERN(OffsetToPlayerController, "D0 89 87 ? ? ? ? 48 8B 07"_patt.add(3).read())
            .ADD_PATTERN(OffsetToIsDefusing, "80 ? ? ? ? ? 00 0F 85 ? ? ? ? 41 80 ? ? ? ? ? 00 75 ? 41 C6 ? ? ? ? ? 01"_patt.add(16).read())
            .ADD_PATTERN(OffsetToIsPickingUpHostage, "? ? ? ? 00 74 ? C6 86 ? ? ? ? 00 4C"_patt.read())
            .ADD_PATTERN(OffsetToHostageServices, "74 0E 48 8B BB ? ? ? ? 31"_patt.add(5).read())
            .ADD_PATTERN(OffsetToFlashBangEndTime, "? ? ? ? F3 0F 5C 05 ? ? ? ? 0F 2F 46"_patt.read())
            .ADD_PATTERN(OffsetToPlayerPawnSceneObjectUpdaterHandle, "89 83 ? ? ? ? 48 8B BB ? ? ? ? 48 8B"_patt.add(2).read())
            .ADD_PATTERN(OffsetToIsScoped, "BB ? ? ? ? 00 F3 0F 11 45 ? 0F"_patt.add(1).read());
    }
};
