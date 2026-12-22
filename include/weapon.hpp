//
// ФАЙЛ weapon.hpp
//
#pragma once

#include "base_item.hpp"
#include "equippable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Оружие — наследник BaseItem с уроном и типом урона.
// Множественное наследование: состояние и поведение предмета берутся у BaseItem,
// контракт «можно экипировать» — у интерфейса IEquippable.
// final: от оружия наследоваться нельзя, продолжение иерархии для него не имеет смысла.
class Weapon final : public BaseItem, public IEquippable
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
    ~Weapon() noexcept override;

    [[nodiscard]] double GetDamage() const
    {
        return m_damage;
    }

    [[nodiscard]] std::string_view GetDamageType() const
    {
        return m_damageType;
    }

    // Невиртуальный метод: скрывает BaseItem::GetCategory() — раннее связывание
    [[nodiscard]] std::string GetCategory() const;

    // Контракт IEquippable
    [[nodiscard]] std::string_view GetEquipmentSlot() const override;
    void Equip(std::string_view owner) override;
    void Unequip() override;
    [[nodiscard]] bool IsEquipped() const override;

    [[nodiscard]] double GetPower() const override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> ShallowCopy() const override;

private:
    double m_damage{ 0.0 };
    std::string m_damageType{};
    bool m_equipped{ false };
    std::string m_owner{};
};

} // namespace rpg
