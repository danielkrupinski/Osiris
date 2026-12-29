#pragma once

#include <GameClient/Panorama/ImagePanel.h>
#include <GameClient/Panorama/PanoramaUiEngine.h>
#include <Utils/ValueOrRef.h>

#include "DefusingAlertPanelParams.h"

template <typename HookContext>
class DefusingAlertPanelFactory {
public:
    explicit DefusingAlertPanelFactory(HookContext& hookContext) noexcept
        : hookContext{hookContext}
    {
    }

    decltype(auto) createContainerPanel(auto&& parentPanel) const
    {
        auto&& panel = hookContext.panelFactory().createPanel(parentPanel, "DefusingAlertContainer").uiPanel();
        panel.setVisible(false);
        panel.setFlowChildren(cs2::k_EFlowRight);
        panel.setWidth(cs2::CUILength::percent(100));
        panel.setHeight(cs2::CUILength::pixels(35));
        panel.setPosition(cs2::CUILength::pixels(0), cs2::CUILength::pixels(100));
        panel.setMargin(PanelMarginParams{.marginLeft = cs2::CUILength::pixels(1), .marginRight = cs2::CUILength::pixels(1)});
        // todo: implement setting below style properties in C++
        hookContext.template make<PanoramaUiEngine>().runScript(parentPanel,
            R"(
(function() {
  var panel = $.GetContextPanel().FindChildInLayoutFile('DefusingAlertContainer');
  panel.style.borderRadius = '3px';
  panel.style.worldBlur = 'gaussian(2, 2, 2)';
  panel.style.backgroundImage = 'url("s2r://panorama/images/backgrounds/bluedots_large_png.vtex")';
  panel.style.backgroundSize = 'auto 390px';
  panel.style.backgroundImgOpacity = '0.04';
  panel.style.backgroundColor = '#0000007f';
})();
)");
        return VALUE_OR_REF(panel);
    }

    decltype(auto) createIconPanel(auto&& containerPanel) const
    {
        using namespace defusing_alert_panel_params::defuse_icon_panel_params;

        auto&& imagePanel = hookContext.panelFactory().createImagePanel(containerPanel);
        imagePanel.setImageSvg(SvgImageParams{.imageUrl = kImageUrl, .textureHeight = kTextureHeight, .fillColor = kColor});

        auto&& uiPanel = imagePanel.uiPanel();
        uiPanel.setAlign(kAlignment);
        uiPanel.setMargin(kMargin);
        return VALUE_OR_REF(uiPanel);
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
        return VALUE_OR_REF(panel);
    }

private:
    HookContext& hookContext;
};
