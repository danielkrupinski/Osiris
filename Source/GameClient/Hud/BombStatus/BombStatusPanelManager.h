#pragma once

#include <utility>

#include <Common/Visibility.h>
#include <Features/Hud/BombTimer/BombTimer.h>
#include <Features/Hud/PostRoundTimer/PostRoundTimer.h>

#include "BombStatusPanel.h"

template <typename HookContext>
class BombStatusPanelManager {
public:
    HookContext& hookContext;

    void run() const
    {
        auto&& bombStatusPanel = hookContext.template make<BombStatusPanel>();
        if (updateFeaturesReplacingBombStatusPanel() == Visibility::Visible)
            bombStatusPanel.hide();
        else
            bombStatusPanel.restore();
    }

private:
    [[nodiscard]] Visibility updateFeaturesReplacingBombStatusPanel() const
    {
        auto&& bombTimer = hookContext.template make<BombTimer>();
        if (hookContext.template make<PostRoundTimer>().update() == Visibility::Visible) {
            bombTimer.forceHide();
            return Visibility::Visible;
        }
        return bombTimer.update();
    }
};
