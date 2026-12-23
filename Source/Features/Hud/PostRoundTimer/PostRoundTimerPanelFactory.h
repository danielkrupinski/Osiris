#pragma once

#include <Utils/ValueOrRef.h>

#include "PostRoundTimerPanelParams.h"

template <typename HookContext>
class PostRoundTimerPanelFactory {
public:
    explicit PostRoundTimerPanelFactory(HookContext& hookContext) noexcept
        : hookContext{hookContext}
    {
    }

    decltype(auto) createCountdownContainerPanel(auto&& parentPanel) const
    {
        using namespace post_round_timer_panel_params::container_panel_params;

        auto&& panel = hookContext.panelFactory().createPanel(parentPanel).uiPanel();
        panel.setWidth(kWidth);
        panel.setHeight(kHeight);
        return utils::valueOrRef<decltype(panel)>(panel);
    }

    decltype(auto) createCountdownTextPanel(auto&& parentPanel) const
    {
        using namespace post_round_timer_panel_params::text_panel_params;

        auto&& panel = hookContext.panelFactory().createLabelPanel(parentPanel).uiPanel();
        panel.setWidth(kWidth);
        panel.setMixBlendMode(kMixBlendMode);
        panel.setFont(kFont);
        panel.setTextAlign(kTextAlign);
        return utils::valueOrRef<decltype(panel)>(panel);
    }

private:
    HookContext& hookContext;
};
