#pragma once

#include <utility>

#include <CS2/Panorama/CUIPanel.h>
#include <Features/Visuals/PlayerInfoInWorld/PlayerInfoPanelCacheEntry.h>
#include <GameClient/Panorama/PanoramaUiPanel.h>

#include "ActiveWeaponIcon/PlayerActiveWeaponIconPanel.h"
#include "BombIcon/PlayerBombIconPanel.h"

template <typename HookContext>
class PlayerWeaponIconPanel {
public:
    PlayerWeaponIconPanel(HookContext& hookContext, cs2::CUIPanel* uiPanel, PlayerInfoPanelCacheEntry&) noexcept
        : hookContext{hookContext}
        , uiPanel{uiPanel}
    {
    }

    void update(auto&& playerPawn) const noexcept
    {
        auto&& panel = hookContext.template make<PanoramaUiPanel>(uiPanel);
        auto&& childPanels = panel.children();

        const auto bombIconPanelVisibility = hookContext.template make<PlayerBombIconPanel>(childPanels[1]).update(playerPawn);
        hookContext.template make<PlayerActiveWeaponIconPanel>(childPanels[0]).update(playerPawn, bombIconPanelVisibility);
    }

private:
    HookContext& hookContext;
    cs2::CUIPanel* uiPanel;
};
