#pragma once

#include <MemoryPatterns/PatternTypes/PlayerPawnPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerPawnPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToPlayerPawnImmunity, "BC 24 ? ? ? ? 45 84 FF 75"_patt.add(2).read()>()
            .template addPattern<OffsetToWeaponServices, "48 8B BE ? ? ? ? 48 8D 35 ? ? ? ? E8 ? ? ? ? 48 89 C2"_patt.add(3).read()>()
            .template addPattern<OffsetToPlayerController, "D0 89 87 ? ? ? ? 48 8B 07"_patt.add(3).read()>()
            .template addPattern<OffsetToIsDefusing, "80 ? ? ? ? ? 00 0F 85 ? ? ? ? 41 80 ? ? ? ? ? 00 75 ? 41 C6 ? ? ? ? ? 01"_patt.add(16).read()>()
            .template addPattern<OffsetToIsPickingUpHostage, "? ? ? ? 00 74 ? C6 86 ? ? ? ? 00 4C"_patt.read()>()
            .template addPattern<OffsetToHostageServices, "74 0E 48 8B BB ? ? ? ? 31"_patt.add(5).read()>()
            .template addPattern<OffsetToFlashBangEndTime, "? ? ? ? F3 0F 5C 05 ? ? ? ? 0F 2F 46"_patt.read()>()
            .template addPattern<OffsetToPlayerPawnSceneObjectUpdaterHandle, "89 83 ? ? ? ? 48 8B BB ? ? ? ? 48 8B"_patt.add(2).read()>()
            .template addPattern<OffsetToIsScoped, "BB ? ? ? ? 00 F3 0F 11 45 ? 0F"_patt.add(1).read()>();
    }
};
