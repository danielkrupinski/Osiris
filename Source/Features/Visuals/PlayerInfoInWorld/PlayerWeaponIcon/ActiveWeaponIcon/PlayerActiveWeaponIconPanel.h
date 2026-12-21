#pragma once

#include <utility>

#include <Common/Visibility.h>
#include <GameClient/Entities/C4.h>
#include <GameClient/Panorama/ImagePanel.h>
#include <Utils/CString.h>
#include <Utils/StringBuilder.h>

template <typename HookContext>
class PlayerActiveWeaponIconPanel {
public:
    explicit PlayerActiveWeaponIconPanel(HookContext& hookContext, cs2::CUIPanel* uiPanel) noexcept
        : hookContext{hookContext}
        , uiPanel{uiPanel}
    {
    }

    void update(auto&& playerPawn, Visibility bombIconVisibility) const
    {
        const auto weaponName = getActiveWeaponName(playerPawn, bombIconVisibility);
        auto&& panel = hookContext.template make<PanoramaUiPanel>(uiPanel);
        panel.setVisible(weaponName != nullptr);

        if (weaponName == nullptr)
            return;
  
        StringBuilderStorage<100> weaponIconPathStorage;
        auto weaponIconPathBuilder = weaponIconPathStorage.builder();
        weaponIconPathBuilder.put("s2r://panorama/images/icons/equipment/", weaponName, ".svg");
        const auto weaponIconPath = weaponIconPathBuilder.cstring();

        auto&& weaponIconImagePanel = panel.clientPanel().template as<ImagePanel>();
        if (weaponIconImagePanel.getImagePath() != weaponIconPath)
            weaponIconImagePanel.setImageSvg(weaponIconPath, 24);
    }

private:
    [[nodiscard]] const char* getActiveWeaponName(auto&& playerPawn, Visibility bombIconVisibility) const
    {
        if (!GET_CONFIG_VAR(player_info_vars::ActiveWeaponIconEnabled))
            return nullptr;

        auto&& activeWeapon = playerPawn.getActiveWeapon();
        if (bombIconVisibility == Visibility::Visible && activeWeapon.template is<C4>())
            return nullptr;

        auto weaponName = CString{activeWeapon.getName()};
        if (!weaponName.string)
            return nullptr;

        weaponName.skipPrefix("weapon_");
        return weaponName.string;
    }

    HookContext& hookContext;
    cs2::CUIPanel* uiPanel;
};
