#pragma once

#include <MemoryPatterns/PatternTypes/ClientPatternTypes.h>
#include <MemorySearch/CodePattern.h>

struct ClientPatterns {
    [[nodiscard]] static consteval auto addClientPatterns(auto clientPatterns) noexcept
    {
        return clientPatterns
            .template addPattern<MainMenuPanelPointer, "EC ? 48 8B 05 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B 48"_patt.add(5).abs()>()
            .template addPattern<HudPanelPointer, "48 89 35 ? ? ? ? E8 ? ? ? ? 48 85"_patt.add(3).abs()>()
            .template addPattern<GlobalVarsPointer, "48 8B 05 ? ? ? ? 0F 57 C0 8B 48"_patt.add(3).abs()>()
            .template addPattern<TransformTranslate3dVMT, "00 00 80 00 48 8D 05 ? ? ? ? 48 C7 42 ? 00"_patt.add(7).abs()>()
            .template addPattern<TransformScale3dVMT, "48 8D 0D ? ? ? ? F3 0F 10 4B ? F3 0F 10 43"_patt.add(3).abs()>()
            .template addPattern<WorldToProjectionMatrixPointer, "48 8D 0D ? ? ? ? 48 C1 E0 06"_patt.add(3).abs()>()
            .template addPattern<ViewToProjectionMatrixPointer, "48 89 4C 24 ? 4C 8D 0D ? ? ? ? 48 8B 0D"_patt.add(8).abs()>()
            .template addPattern<ViewRenderPointer, "48 89 05 ? ? ? ? 48 8B C8 48 85 C0"_patt.add(3).abs()>()
            .template addPattern<LocalPlayerControllerPointer, "48 83 3D ? ? ? ? 00 0F 95"_patt.add(3).abs(5)>()
            .template addPattern<ManageGlowSceneObjectPointer, "E8 ? ? ? ? 48 8B 4F ? 0F 28 7C"_patt.add(1).abs()>()
            .template addPattern<SetSceneObjectAttributeFloat4, "0F ? 74 24 ? E8 ? ? ? ? FF C6 48 ? C3"_patt.add(6).abs()>()
            .template addPattern<PointerToClientMode, "57 48 83 EC ? 33 DB 48 8D 3D ? ? ? ? 48 8D"_patt.add(10).abs()>();
    }
};
