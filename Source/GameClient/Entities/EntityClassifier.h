#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <tuple>
#include <type_traits>

#include <CS2/Classes/Entities/C_BaseCSGrenadeProjectile.h>
#include <CS2/Classes/Entities/C_BaseModelEntity.h>
#include <CS2/Classes/Entities/C_CSWeaponBase.h>
#include <CS2/Classes/EntitySystem/CEntityClass.h>
#include <CS2/Constants/EntityClasses.h>
#include <GameClient/EntitySystem/EntitySystem.h>
#include <Utils/TypeIndex.h>

struct EntityTypeInfo {
    using Index = std::uint8_t;
    static_assert((std::numeric_limits<Index>::max)() >= std::tuple_size_v<cs2::EntityClasses>, "Index type is too small");

    Index typeIndex{(std::numeric_limits<Index>::max)()};

    [[nodiscard]] constexpr bool isWeapon() const noexcept
    {
        return EntityBaseTypeInfo<cs2::C_CSWeaponBase>::isBaseOf(typeIndex);
    }

    [[nodiscard]] constexpr bool isGrenadeProjectile() const noexcept
    {
        return EntityBaseTypeInfo<cs2::C_BaseCSGrenadeProjectile>::isBaseOf(typeIndex);
    }

    [[nodiscard]] constexpr bool isModelEntity() const noexcept
    {
        return EntityBaseTypeInfo<cs2::C_BaseModelEntity>::isBaseOf(typeIndex);
    }

    template <typename EntityType>
    [[nodiscard]] constexpr bool is() const noexcept
    {
        return typeIndex == indexOf<EntityType>();
    }

    template <typename EntityType>
    [[nodiscard]] static constexpr auto indexOf() noexcept
    {
        return utils::typeIndex<EntityType, cs2::EntityClasses>();
    }

private:
    template <typename BaseEntityType>
    struct EntityBaseTypeInfo {
        [[nodiscard]] static constexpr bool isBaseOf(Index typeIndex) noexcept
        {
            if (typeIndex < kIsBase.size())
                return kIsBase[typeIndex];
            return false;
        }

        static constexpr auto kIsBase{
            []<typename... EntityTypes>(std::type_identity<std::tuple<EntityTypes...>>) {
                return std::array<bool, sizeof...(EntityTypes)>{
                    std::is_base_of_v<BaseEntityType, EntityTypes>...
                };
            }(std::type_identity<cs2::EntityClasses>{})
        };
    };
};

class EntityClassifier {
public:
    void init(auto& hookContext) noexcept
    {
        cs2::kEntityClassNames.forEach([i = 0u, &hookContext, this](const auto typeName) mutable {
            const auto entityClass = hookContext.template make<EntitySystem>().findEntityClass(typeName);
            entityClasses[i] = entityClass;

            if (entityClass != nullptr) {
                auto slot = hash(entityClass);
                while (keys[slot] != nullptr)
                    slot = modNumSlots(slot + 1);

                keys[slot] = entityClass;
                values[slot] = EntityTypeInfo{static_cast<EntityTypeInfo::Index>(i)};
            }
            ++i;
        });
    }

    template <typename EntityType>
    [[nodiscard]] bool entityIs(const cs2::CEntityClass* entityClass) const noexcept
    {
        return entityClass != nullptr && entityClass == entityClasses[utils::typeIndex<EntityType, cs2::EntityClasses>()];
    }

    [[nodiscard]] EntityTypeInfo classifyEntity(const cs2::CEntityClass* entityClass) const noexcept
    {
        if (entityClass == nullptr)
            return {};

        auto slot = hash(entityClass);
        while (const auto key = keys[slot]) {
            if (key == entityClass)
                return values[slot];
            slot = modNumSlots(slot + 1);
        }
        return {};
    }

private:
    static constexpr std::size_t kNumSlots = 256;
    static_assert(kNumSlots >= std::tuple_size_v<cs2::EntityClasses>);

    [[nodiscard]] static constexpr std::size_t modNumSlots(std::size_t x) noexcept
    {
        static_assert(std::has_single_bit(kNumSlots), "kNumSlots must be a power of 2");
        return x & (kNumSlots - 1);
    }

    [[nodiscard]] static constexpr std::size_t hash(const cs2::CEntityClass* entityClass) noexcept
    {
        return modNumSlots((reinterpret_cast<std::uintptr_t>(entityClass) * 0x9E3779B97F4A7C15ULL) >> 56);
    }

    std::array<const cs2::CEntityClass*, std::tuple_size_v<cs2::EntityClasses>> entityClasses{};
    std::array<const cs2::CEntityClass*, kNumSlots> keys{};
    std::array<EntityTypeInfo, kNumSlots> values{};
};
