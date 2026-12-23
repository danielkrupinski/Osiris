#pragma once

#include <Utils/ValueOrRef.h>

#include "DefusingAlertPanelParams.h"

template <typename HookContext>
class DefusingAlertPanelFactory {
public:
    explicit DefusingAlertPanelFactory(HookContext& hookContext) noexcept
        : hookContext{hookContext}
    {
    }

    decltype(auto) createContainerPanel() const
    {
        auto&& hudTeamCounter = hookContext.hud().hudTeamCounter();
        if (hudTeamCounter) {
            hookContext.template make<PanoramaUiEngine>().runScript(hudTeamCounter,
                R"(
(function() {
  $.CreatePanel('Panel', $.GetContextPanel().FindChildInLayoutFile('ScoreAndTimeAndBomb'), 'DefusingAlertContainer', {
    style: 'border-radius: 3px; world-blur: hudWorldBlur; background-image: url( "s2r://panorama/images/backgrounds/bluedots_large_png.vtex"); background-size: auto 390px; background-img-opacity: 0.04; background-color: #0000007f;'
  });
})();
)");
        }

        auto&& panel = hudTeamCounter.findChildInLayoutFile("DefusingAlertContainer");
        panel.setVisible(false);
        panel.setFlowChildren(cs2::k_EFlowRight);
        panel.setWidth(cs2::CUILength::percent(100));
        panel.setHeight(cs2::CUILength::pixels(35));
        panel.setPosition(cs2::CUILength::pixels(0), cs2::CUILength::pixels(100));
        panel.setMargin(PanelMarginParams{.marginLeft = cs2::CUILength::pixels(1), .marginRight = cs2::CUILength::pixels(1)});
        return utils::valueOrRef<decltype(panel)>(panel);
    }

    decltype(auto) createIconPanel(auto&& containerPanel) const
    {
        using namespace defusing_alert_panel_params::defuse_icon_panel_params;

        auto&& imagePanel = hookContext.panelFactory().createImagePanel(containerPanel);
        imagePanel.setImageSvg(SvgImageParams{.imageUrl = kImageUrl, .textureHeight = kTextureHeight, .fillColor = kColor});

        auto&& uiPanel = imagePanel.uiPanel();
        uiPanel.setAlign(kAlignment);
        uiPanel.setMargin(kMargin);
        return utils::valueOrRef<decltype(uiPanel)>(uiPanel);
    }

    decltype(auto) createTimerPanel(auto&& containerPanel) const
    {
        using namespace defusing_alert_panel_params::timer_text_panel_params;

        auto&& panel = hookContext.panelFactory().createLabelPanel(containerPanel).uiPanel();
        panel.setWidth(kWidth);
        panel.setFont(kFont);
        panel.setMixBlendMode(kMixBlendMode);
        panel.setColor(kColor);
        panel.setAlign(kAlignment);
        panel.setTextAlign(kTextAlign);
        return utils::valueOrRef<decltype(panel)>(panel);
    }

private:
    HookContext& hookContext;
};
