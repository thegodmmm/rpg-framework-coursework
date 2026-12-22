//
// ФАЙЛ armor.hpp
//
#pragma once

#include "base_item.hpp"
#include "equippable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Броня — наследник BaseItem с защитой и слотом экипировки.
// Множественное наследование: BaseItem (состояние и поведение предмета) и IEquippable (контракт).
class Armor : public BaseItem, public IEquippable
{
public:
    Armor();
    Armor(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type, double defense,
          std::string_view slot);
    Armor(const Armor& other);
    Armor(const Armor& other, ShallowCopyTag tag);
    Armor(Armor&& other) noexcept;
    Armor& operator=(const Armor& other);
    Armor& operator=(Armor&& other) noexcept;
    ~Armor() noexcept override;

    [[nodiscard]] double GetDefense() const
    {
        return m_defense;
    }

    [[nodiscard]] std::string_view GetSlot() const
    {
        return m_slot;
    }

    // Невиртуальный метод: скрывает BaseItem::GetCategory() — раннее связывание
    [[nodiscard]] std::string GetCategory() const;

    // Контракт IEquippable
    [[nodiscard]] std::string_view GetEquipmentSlot() const override;
    void Equip(std::string_view owner) override;
    void Unequip() override;
    [[nodiscard]] bool IsEquipped() const override;

    // final у метода: дальше переопределять силу брони нельзя
    [[nodiscard]] double GetPower() const final;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> ShallowCopy() const override;

private:
    double m_defense{ 0.0 };
    std::string m_slot{};
    bool m_equipped{ false };
    std::string m_owner{};
};

} // namespace rpg
