//
// ФАЙЛ equippable.cpp
//
#include "equippable.hpp"

#include "exceptions.hpp"

#include <iostream>
#include <string>

namespace rpg
{

void EquipItem(IEquippable& item, std::string_view owner)
{
    if (owner.empty())
    {
        throw InvalidItemError("EquipItem: не указан владелец предмета.");
    }
    item.Equip(owner);
    std::cout << "EquipItem (через IEquippable): слот «" << item.GetEquipmentSlot() << "», экипировано: "
              << (item.IsEquipped() ? "да" : "нет") << "\n";
}

void UnequipItem(IEquippable& item)
{
    item.Unequip();
    std::cout << "UnequipItem (через IEquippable): слот «" << item.GetEquipmentSlot() << "», экипировано: "
              << (item.IsEquipped() ? "да" : "нет") << "\n";
}

} // namespace rpg
