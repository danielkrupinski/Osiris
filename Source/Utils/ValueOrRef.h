#pragma once

#include <type_traits>

namespace utils
{

template <typename T>
[[nodiscard]] decltype(auto) valueOrRef(std::remove_reference_t<T>& t) noexcept
{
    static_assert(std::is_reference_v<T>, "T must be a reference type");
    if constexpr (std::is_rvalue_reference_v<T>)
        return static_cast<std::remove_reference_t<T>>(t);
    else
        return t;
}

}

#define VALUE_OR_REF(variable) utils::valueOrRef<decltype(variable)>(variable)
