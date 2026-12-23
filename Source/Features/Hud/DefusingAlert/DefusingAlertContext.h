#pragma once

#include <CS2/Panorama/CUILength.h>
#include <CS2/Panorama/StyleEnums.h>
#include <GameClient/Panorama/PanelMarginParams.h>
#include <GameClient/Panorama/ImagePanel.h>
#include <GameClient/Panorama/PanoramaLabel.h>
#include <GameClient/Panorama/PanoramaUiEngine.h>
#include <Utils/ValueOrRef.h>

#include "DefusingAlertPanel.h"
#include "DefusingAlertPanelFactory.h"
#include "DefusingAlertPanelParams.h"
#include "DefusingAlertState.h"
#include "DefusingCountdownTextPanel.h"

template <typename HookContext>
class DefusingAlertContext {
public:
    DefusingAlertContext(HookContext& context) noexcept
        : context{context}
    {
    }

    [[nodiscard]] decltype(auto) defusingAlertContainerPanel() const noexcept
    {
        if (auto&& panel = uiEngine().getPanelFromHandle(state().defusingAlertContainerPanelHandle))
            return utils::valueOrRef<decltype(panel)>(panel);

        updatePanelHandles();
        return uiEngine().getPanelFromHandle(state().defusingAlertContainerPanelHandle);
    }

    [[nodiscard]] auto defusingAlertPanel() const noexcept
    {
        return DefusingAlertPanel{*this};
    }

    [[nodiscard]] auto c4BeingDefused() const noexcept
    {
        return context.plantedC4();
    }

    [[nodiscard]] bool hasC4BeingDefused() const noexcept
    {
        const auto plantedC4{context.plantedC4()};
        return plantedC4 && plantedC4.isBeingDefused();
    }

    [[nodiscard]] DefusingAlertState& state() const noexcept
    {
        return context.featuresStates().hudFeaturesStates.defusingAlertState;
    }

    [[nodiscard]] auto defusingCountdownTextPanel() const noexcept
    {
        return DefusingCountdownTextPanel{uiEngine().getPanelFromHandle(state().defusingTimerPanelHandle).clientPanel().template as<PanoramaLabel>()};
    }

    [[nodiscard]] decltype(auto) config() const noexcept
    {
        return context.config();
    }

    [[nodiscard]] decltype(auto) uiEngine() const noexcept
    {
        return context.template make<PanoramaUiEngine>();
    }

private:
    void updatePanelHandles() const noexcept
    {
        if (uiEngine().getPanelFromHandle(state().defusingTimerPanelHandle))
            return;

        auto&& factory = context.template make<DefusingAlertPanelFactory>();
        auto&& defusingAlertContainer = factory.createContainerPanel();
        factory.createIconPanel(defusingAlertContainer);
        auto&& defusingTimer = factory.createTimerPanel(defusingAlertContainer);
        state().defusingAlertContainerPanelHandle = defusingAlertContainer.getHandle();
        state().defusingTimerPanelHandle = defusingTimer.getHandle();
    }

    HookContext& context;
};
