//
// ФАЙЛ weapon.hpp
//
#pragma once

#include "base_item.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Оружие — наследник BaseItem с уроном и типом урона.
// final: от оружия наследоваться нельзя, продолжение иерархии для него не имеет смысла.
class Weapon final : public BaseItem
{
public:
    Weapon();
    Weapon(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type, double damage,
           std::string_view damageType);
    Weapon(const Weapon& other);
    Weapon(const Weapon& other, ShallowCopyTag tag);
    Weapon(Weapon&& other) noexcept;
    Weapon& operator=(const Weapon& other);
    Weapon& operator=(Weapon&& other) noexcept;
    ~Weapon() override;

    [[nodiscard]] double GetDamage() const
    {
        return m_damage;
    }

    [[nodiscard]] std::string_view GetDamageType() const
    {
        return m_damageType;
    }

    [[nodiscard]] double GetPower() const override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> ShallowCopy() const override;

private:
    double m_damage{ 0.0 };
    std::string m_damageType{};
};

} // namespace rpg
