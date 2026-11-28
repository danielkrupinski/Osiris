#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>

#include "VmtCopy.h"
#include "VmtLengthCalculator.h"

#include <Utils/GenericFunctionPointer.h>

class VmtSwapper {
public:
    [[nodiscard]] bool wasEverInstalled() const noexcept
    {
        return vmtCopy.has_value();
    }

    [[nodiscard]] bool isInstalled(const std::uintptr_t* vmt) const noexcept
    {
        assert(wasEverInstalled());
        return vmtCopy.has_value() && vmt == vmtCopy->getReplacementVmt();
    }

    bool install(const VmtLengthCalculator& vmtLengthCalculator, std::uintptr_t*& vmt) noexcept
    {
        if (!vmtCopy.has_value()) {
            const auto length = vmtLengthCalculator(vmt);
            if (static_cast<std::size_t>(length) == 0)
                return false;
            vmtLength = length;
            vmtCopy.emplace(vmt, length);
        }

        if (const auto replacementVmt = vmtCopy->getReplacementVmt())
            vmt = replacementVmt;
        return true;
    }

    void uninstall(std::uintptr_t*& vmt) const noexcept
    {
        assert(wasEverInstalled());
        if (!vmtCopy.has_value())
            return;
        vmt = vmtCopy->getOriginalVmt();
    }

    [[nodiscard]] GenericFunctionPointer hook(std::size_t index, GenericFunctionPointer replacementFunction) const noexcept
    {
        assert(wasEverInstalled());
        if (!vmtCopy.has_value() || !vmtLength || index >= static_cast<std::size_t>(*vmtLength))
            return GenericFunctionPointer{static_cast<void(*)()>(nullptr)};

        if (const auto replacementVmt = vmtCopy->getReplacementVmt())
            replacementVmt[index] = std::uintptr_t(static_cast<void(*)()>(replacementFunction));

        return reinterpret_cast<void(*)()>(vmtCopy->getOriginalVmt()[index]);
    }

private:
    std::optional<VmtCopy> vmtCopy;
    std::optional<VmtLength> vmtLength;
};
