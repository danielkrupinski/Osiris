#include <type_traits>

#include <Utils/ValueOrRef.h>

void testValueOrRef()
{
    struct S {};
    auto&& rvalueRef = S{};
    auto& lvalueRef = rvalueRef;
    static_assert(std::is_same_v<S, decltype(utils::valueOrRef<decltype(rvalueRef)>(rvalueRef))>);
    static_assert(std::is_same_v<S&, decltype(utils::valueOrRef<decltype(lvalueRef)>(lvalueRef))>);

    [](auto value) {
        static_assert(!requires { utils::valueOrRef<decltype(value)>(value); }, "Should accept only references");
    }(S{});
}
