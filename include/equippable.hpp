//
// ФАЙЛ equippable.hpp
//
#pragma once

#include <string_view>

namespace rpg
{

// Интерфейс-контракт «предмет можно экипировать»: только чисто виртуальные методы
// и виртуальный деструктор, полей нет. Контракт реализуют Weapon и Armor;
// QuestItem его не реализует и экипировать его нельзя.
class IEquippable
{
public:
    virtual ~IEquippable() noexcept = default;

    // Слот, в который надевается предмет
    [[nodiscard]] virtual std::string_view GetEquipmentSlot() const = 0;

    // Надеть предмет на персонажа-владельца
    virtual void Equip(std::string_view owner) = 0;

    // Снять предмет
    virtual void Unequip() = 0;

    [[nodiscard]] virtual bool IsEquipped() const = 0;
};

// Код, который работает через интерфейс и не знает конкретных классов предметов.
void EquipItem(IEquippable& item, std::string_view owner);
void UnequipItem(IEquippable& item);

} // namespace rpg
