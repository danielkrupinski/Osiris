#pragma once

#include <utility>

#include "DefusingAlertConfigVariables.h"
#include "DefusingAlertPanel.h"
#include <HookContext/HookContextMacros.h>

template <typename HookContext>
class DefusingAlert {
public:
    HookContext& hookContext;

    void run() const noexcept
    {
        if (!enabled())
            return;

        if (shouldShowDefuseAlert())
            defusingAlertPanel().showAndUpdate();
        else
            defusingAlertPanel().hide();
    }

    void onDisable() const noexcept
    {
        defusingAlertPanel().hide();
    }

    void onUnload() const noexcept
    {
        hookContext.template make<PanoramaUiEngine>().deletePanelByHandle(state().defusingAlertContainerPanelHandle);
    }

private:
    [[nodiscard]] bool enabled() const noexcept
    {
        return GET_CONFIG_VAR(DefusingAlertEnabled);
    }

    [[nodiscard]] bool shouldShowDefuseAlert() const noexcept
    {
        const auto plantedC4{hookContext.plantedC4()};
        return plantedC4 && plantedC4.isBeingDefused();
    }

    [[nodiscard]] auto defusingAlertPanel() const noexcept
    {
        return hookContext.template make<DefusingAlertPanel>();
    }

    [[nodiscard]] auto& state() const noexcept
    {
        return hookContext.featuresStates().hudFeaturesStates.defusingAlertState;
    }
};
