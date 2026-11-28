#pragma once

#include <cstdint>

#include <CS2/Classes/CViewRender.h>
#include <Vmt/VmtLengthCalculator.h>
#include <Vmt/VmtSwapper.h>

void ViewRenderHook_onRenderStart(cs2::CViewRender* thisptr) noexcept;

class ViewRenderHook {
public:
    ViewRenderHook(cs2::CViewRender** viewRender, const VmtLengthCalculator& vmtLengthCalculator) noexcept
        : viewRender{viewRender}
        , vmtLengthCalculator{vmtLengthCalculator}
    {
    }

    [[nodiscard]] cs2::CViewRender::OnRenderStart* getOriginalOnRenderStart() const noexcept
    {
        return originalOnRenderStart;
    }

    void uninstall() const noexcept
    {
        if (viewRender && *viewRender && hook.wasEverInstalled())
            hook.uninstall(*reinterpret_cast<std::uintptr_t**>(*viewRender));
    }

    [[nodiscard]] bool isInstalled() const noexcept
    {
        return hook.wasEverInstalled() && viewRender && *viewRender && hook.isInstalled(*reinterpret_cast<std::uintptr_t**>(*viewRender));
    }

    void install() noexcept
    {
        if (!viewRender || !*viewRender)
            return;

        auto** vmt = reinterpret_cast<std::uintptr_t**>(*viewRender);
        if (!vmt || !*vmt)
            return;

        if (hook.install(vmtLengthCalculator, *vmt)) {
            originalOnRenderStart = hook.hook(4, &ViewRenderHook_onRenderStart);
            if (!originalOnRenderStart)
                hook.uninstall(*vmt);
        }
    }

    cs2::CViewRender** viewRender;
    VmtLengthCalculator vmtLengthCalculator;
    VmtSwapper hook;
    cs2::CViewRender::OnRenderStart* originalOnRenderStart{ nullptr };
};
