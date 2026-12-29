#pragma once

#include "DefusingAlertPanelFactory.h"
#include "DefusingCountdownTextPanel.h"
#include <GameClient/Panorama/PanoramaLabel.h>

template <typename HookContext>
class DefusingAlertPanel {
public:
    HookContext& hookContext;

    void showAndUpdate() const noexcept
    {
        defusingAlertContainerPanel().show();
        decltype(auto) c4BeingDefused{hookContext.plantedC4()};
        defusingCountdownTextPanel()
            .setTimeToDefuseEnd(c4BeingDefused.getTimeToDefuseEnd())
            .setCanBeDefused(c4BeingDefused.canBeDefused());
    }

    void hide() const noexcept
    {
        defusingAlertContainerPanel().hide();
    }

private:
    [[nodiscard]] decltype(auto) defusingAlertContainerPanel() const noexcept
    {
        if (auto&& panel = uiEngine().getPanelFromHandle(state().defusingAlertContainerPanelHandle))
            return VALUE_OR_REF(panel);

        updatePanelHandles();
        return uiEngine().getPanelFromHandle(state().defusingAlertContainerPanelHandle);
    }

    [[nodiscard]] auto defusingCountdownTextPanel() const noexcept
    {
        return DefusingCountdownTextPanel{uiEngine().getPanelFromHandle(state().defusingTimerPanelHandle).clientPanel().template as<PanoramaLabel>()};
    }

    [[nodiscard]] auto& state() const noexcept
    {
        return hookContext.featuresStates().hudFeaturesStates.defusingAlertState;
    }

    [[nodiscard]] decltype(auto) uiEngine() const noexcept
    {
        return hookContext.template make<PanoramaUiEngine>();
    }

    void updatePanelHandles() const noexcept
    {
        if (uiEngine().getPanelFromHandle(state().defusingTimerPanelHandle))
            return;

        auto&& factory = hookContext.template make<DefusingAlertPanelFactory>();
        auto&& defusingAlertContainer = factory.createContainerPanel(hookContext.hud().scoreAndTimeAndBomb());
        factory.createIconPanel(defusingAlertContainer);
        auto&& defusingTimer = factory.createTimerPanel(defusingAlertContainer);
        state().defusingAlertContainerPanelHandle = defusingAlertContainer.getHandle();
        state().defusingTimerPanelHandle = defusingTimer.getHandle();
    }
};
