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
        uiEngine().getPanelFromHandle(state().defusingAlertContainerPanelHandle).hide();
    }

private:
    [[nodiscard]] decltype(auto) defusingAlertContainerPanel() const noexcept
    {
        return hookContext.template make<PanelHandle>(state().defusingAlertContainerPanelHandle).getOrInit(createPanel());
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

    [[nodiscard]] auto createPanel() const noexcept
    {
        return [this]() -> decltype(auto) {
            auto&& factory = hookContext.template make<DefusingAlertPanelFactory>();
            auto&& container = factory.createContainerPanel(hookContext.hud().scoreAndTimeAndBomb());
            state().defusingAlertContainerPanelHandle = container.getHandle();
            factory.createIconPanel(container);
            state().defusingTimerPanelHandle = factory.createTimerPanel(container).getHandle();
            return VALUE_OR_REF(container);
        };
    }
};
