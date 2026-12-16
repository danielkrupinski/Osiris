#pragma once

#include <MemoryPatterns/PatternTypes/ClientPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct ClientPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .ADD_PATTERN(MainMenuPanelPointer, "E5 53 48 83 EC ? 48 8D 1D ? ? ? ? 48 8B 03 48 8B 78 ? 48 8B"_patt.add(9).abs())
            .ADD_PATTERN(HudPanelPointer, "05 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 40"_patt.add(1).abs())
            .ADD_PATTERN(GlobalVarsPointer, "8D ? ? ? ? ? 48 89 35 ? ? ? ? 48 89 ? ? C3"_patt.add(9).abs())
            .ADD_PATTERN(TransformTranslate3dVMT, "48 8D 0D ? ? ? ? 48 89 08 48 89 50 08 48 8B 53 10"_patt.add(3).abs())
            .ADD_PATTERN(TransformScale3dVMT, "48 8B 53 08 48 8D 0D ? ? ? ? F3 0F 10 43"_patt.add(7).abs())
            .ADD_PATTERN(WorldToProjectionMatrixPointer, "01 4C 8D 05 ? ? ? ? 4C 89 EE"_patt.add(4).abs())
            .ADD_PATTERN(ViewToProjectionMatrixPointer, "EE 48 8D 0D ? ? ? ? 48 8D 15 ? ? ? ? 48"_patt.add(4).abs())
            .ADD_PATTERN(ViewRenderPointer, "48 8D 05 ? ? ? ? 48 89 38 48 85"_patt.add(3).abs())
            .ADD_PATTERN(LocalPlayerControllerPointer, "48 83 3D ? ? ? ? ? 0F 95 C0 C3"_patt.add(3).abs(5))
            .ADD_PATTERN(ManageGlowSceneObjectPointer, "55 66 48 0F 7E C8"_patt)
            .ADD_PATTERN(SetSceneObjectAttributeFloat4, "55 66 0F 6E D6 48 89 E5 53 48"_patt)
            .ADD_PATTERN(PointerToClientMode, "05 ? ? ? ? ? 89 ? 48 89 05 ? ? ? ? E8 ? ? ? ? ? 8B ? ? C9 C3"_patt.add(1).abs());
    }
};
