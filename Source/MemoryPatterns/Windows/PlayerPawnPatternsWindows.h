#pragma once

#include <MemoryPatterns/PatternTypes/PlayerPawnPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct PlayerPawnPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<OffsetToPlayerPawnImmunity, "0F B6 ? ? ? ? ? 84 C0 75 ? ? 80 ? 01"_patt.add(3).read()>()
            .template addPattern<OffsetToWeaponServices, "48 8B 88 ? ? ? ? 48 8D 15 ? ? ? ? E8 ? ? ? ? 48"_patt.add(3).read()>()
            .template addPattern<OffsetToPlayerController, "8B 8B ? ? ? ? 44 88 7C"_patt.add(2).read()>()
            .template addPattern<OffsetToIsDefusing, "BF ? ? ? ? 00 75 ? 48 8B CF E8 ? ? ? ? 85"_patt.add(1).read()>()
            .template addPattern<OffsetToIsPickingUpHostage, "86 ? ? ? ? ? ? ? ? 80 BF ? ? ? ? 01"_patt.add(11).read()>()
            .template addPattern<OffsetToHostageServices, "0F ? ? ? ? ? 48 8B 87 ? ? ? ? 8B 48"_patt.add(9).read()>()
            .template addPattern<OffsetToFlashBangEndTime, "10 87 ? ? ? ? 0F 2F ? ? 0F 86"_patt.add(2).read()>()
            .template addPattern<OffsetToPlayerPawnSceneObjectUpdaterHandle, "E8 ? ? ? ? 48 8B 8B ? ? ? ? 33 FF 48 85 C9 74 18 48 8B 93 ? ? ? ?"_patt.add(22).read()>()
            .template addPattern<OffsetToIsScoped, "88 B0 ? ? ? ? 0F 57 DB"_patt.add(2).read()>();
    }
};
