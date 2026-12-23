//
// ФАЙЛ main.cpp
//
#include "armor.hpp"
#include "base_item.hpp"
#include "entity_type.hpp"
#include "equippable.hpp"
#include "item_search.hpp"
#include "item_storage.hpp"
#include "numeric_utils.hpp"
#include "quest_item.hpp"
#include "rubles.hpp"
#include "weapon.hpp"

#include <compare>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

using namespace rpg;

namespace
{

void PrintHeader(const char* text)
{
    std::cout << "\n=== " << text << " ===\n";
}

// Тип предмета с одним свойством: общий для всех демонстраций.
std::shared_ptr<EntityType> MakeType(std::string_view name, std::string_view propertyName, double defaultValue,
                                     double minimum, double maximum)
{
    auto type = std::make_shared<EntityType>(name, "предмет");
    type->AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
    return type;
}

// 1. Перегрузка функций: поиск по названию и по инвентарному номеру.
void DemoOverload()
{
    PrintHeader("1. Перегрузка функций: поиск предмета по названию и по инвентарному номеру");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    ItemList items;
    items.push_back(std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"));
    items.push_back(std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука"));
    items.push_back(std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"));

    const int swordNumber = items[0]->GetInventoryNumber();
    const BaseItem* byName = FindItem(items, "меч");
    const BaseItem* byNumber = FindItem(items, swordNumber);
    const BaseItem* missing = FindItem(items, "нет такого предмета");

    std::cout << "-- FindItem(items, std::string_view) — версия для названия:\n";
    std::cout << "FindItem(items, \"меч\") -> " << (byName != nullptr ? byName->Describe() : "не найден") << "\n";
    std::cout << "-- FindItem(items, int) — версия для инвентарного номера:\n";
    std::cout << "FindItem(items, " << swordNumber << ") -> " << (byNumber != nullptr ? byNumber->Describe() : "не найден")
              << "\n";
    std::cout << "FindItem(items, \"нет такого предмета\") -> "
              << (missing != nullptr ? missing->Describe() : "не найден") << "\n";
    std::cout << "Обе версии — одна функция FindItem, компилятор выбрал перегрузку по типу второго аргумента.\n";
}

// 2. Перегрузка операторов: деньги Rubles и сравнение предметов.
void DemoOperators()
{
    PrintHeader("2. Перегрузка операторов: Rubles (арифметика и сравнение) и BaseItem (==, <)");
    const Rubles fine{ 10 };         // 10 руб. в день
    const Rubles deposit{ 250, 50 }; // 250 руб. 50 коп.

    std::cout << "-- Rubles: operator+, operator+=, operator*, operator*=:\n";
    Rubles total = fine * 12 + deposit;
    std::cout << "fine = " << fine << ", deposit = " << deposit << "\n";
    std::cout << "fine * 12 + deposit = " << total << "\n";
    total += Rubles{ 0, 99 };
    std::cout << "total += Rubles{0, 99} -> " << total << "\n";
    std::cout << "3 * fine = " << 3 * fine << " (свободный оператор, оба операнда равноправны)\n";
    Rubles scaled = deposit * 2;
    scaled *= 3;
    std::cout << "scaled = (deposit * 2) *= 3 -> " << scaled << "\n";

    std::cout << "-- Rubles: operator<=> с = default даёт все шесть сравнений:\n";
    std::cout << "fine < deposit: " << (fine < deposit) << "\n";
    std::cout << "fine <= deposit: " << (fine <= deposit) << "\n";
    std::cout << "deposit > fine: " << (deposit > fine) << "\n";
    std::cout << "deposit >= fine: " << (deposit >= fine) << "\n";
    std::cout << "fine == Rubles{10, 0}: " << (fine == Rubles{ 10, 0 }) << "\n";
    std::cout << "fine != deposit: " << (fine != deposit) << "\n";
    std::cout << "(total <=> deposit) == std::strong_ordering::greater: "
              << ((total <=> deposit) == std::strong_ordering::greater) << "\n";

    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const Weapon sword{ "меч", 6.0, 5.0, weaponType, 8.0, "рубящий" };
    const Weapon sameSword{ "меч", 6.0, 5.0, weaponType, 8.0, "рубящий" };
    const Armor shield{ "щит", 4.0, 8.0, armorType, 5.0, "левая рука" };

    const BaseItem& first = sword;
    const BaseItem& second = sameSword;
    const BaseItem& third = shield;
    std::cout << "-- Сравнение предметов через BaseItem&: operator== и operator< по одному ключу:\n";
    std::cout << "меч == такой же меч: " << (first == second) << "\n";
    std::cout << "меч != щит: " << (first != third) << "\n";
    std::cout << "меч < щит (по названию: «м» < «щ»): " << (first < third) << "\n";
    std::cout << "согласованность (равные не меньше и не больше друг друга): "
              << ((first == second) && !(first < second) && !(second < first)) << "\n";
}

// 3. Дружественные функции: operator<< для Rubles и для иерархии BaseItem.
void DemoStream()
{
    PrintHeader("3. Дружественные функции: operator<< для Rubles и для иерархии BaseItem");
    const Rubles deposit{ 250, 50 };
    std::cout << "-- friend operator<<(std::ostream&, const Rubles&): " << deposit << "\n";

    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    std::unique_ptr<BaseItem> items[3];
    items[0] = std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    items[1] = std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
    items[2] = std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

    std::cout << "-- operator<<(std::ostream&, const BaseItem&) через ссылку на абстрактный класс:\n";
    for (const auto& item : items)
    {
        const BaseItem& reference = *item;
        // оператор вывода выбран при компиляции по типу BaseItem,
        // а Describe() внутри него — виртуальный, поэтому печатается настоящий тип объекта
        std::cout << reference << "\n";
    }
    std::cout << "operator<< не виртуальный, но внутри вызывает виртуальный Describe(): статический выбор + "
                 "динамический.\n";
}

// 4. Шаблонная функция с концептом Numeric.
void DemoPercent()
{
    PrintHeader("4. Шаблонная функция LoadPercent с концептом Numeric");
    std::cout << "concept Numeric = std::integral<T> || std::floating_point<T>\n";
    std::cout << "LoadPercent(6, 10)        = " << LoadPercent(6, 10) << " %  (T = int)\n";
    std::cout << "LoadPercent(1.5, 6.0)     = " << LoadPercent(1.5, 6.0) << " %  (T = double)\n";
    std::cout << "LoadPercent<long>(3, 18)  = " << LoadPercent<long>(3, 18) << " %  (T = long)\n";
    std::cout << "Компилятор создал отдельную версию функции для каждого типа.\n";
    // Вызов с недопустимым типом не компилируется: std::string не удовлетворяет концепту Numeric.
    // LoadPercent(std::string{ "3" }, std::string{ "12" });
}

// 5. Шаблонный класс ItemStorage<T> с концептом std::derived_from.
void DemoStorage()
{
    PrintHeader("5. Шаблонный класс ItemStorage<T> с ограничением std::derived_from<T, IEquippable>");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);

    // Первый тип-аргумент шаблона: Weapon
    ItemStorage<Weapon> weapons{ "Оружейная" };
    weapons.Add(std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"));
    weapons.Add(std::make_unique<Weapon>("кинжал", 1.5, 3.0, weaponType, 4.0, "колющий"));
    std::cout << "-- ItemStorage<Weapon> «" << weapons.GetName() << "»: Size() = " << weapons.Size()
              << ", IsEmpty() = " << weapons.IsEmpty() << "\n";
    std::cout << "weapons[0].GetDamage() = " << weapons[0].GetDamage()
              << " (weapons[0] имеет тип Weapon&, без dynamic_cast)\n";
    EquipItem(weapons[0], "Иван");
    std::cout << "CountEquipped() = " << weapons.CountEquipped() << ", CountAvailable() = " << weapons.CountAvailable()
              << "\n";

    // Второй тип-аргумент шаблона: Armor
    ItemStorage<Armor> armors{ "Броня" };
    armors.Add(std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука"));
    armors.Add(std::make_unique<Armor>("кольчуга", 10.0, 12.0, armorType, 8.0, "корпус"));
    const ItemStorage<Armor>& constArmors = armors;
    std::cout << "-- ItemStorage<Armor>: Size() = " << armors.Size()
              << ", const armors[1].GetDefense() = " << constArmors[1].GetDefense() << "\n";
    EquipItem(armors[1], "Пётр");

    // Третий тип-аргумент: сам интерфейс IEquippable
    ItemStorage<IEquippable> common{ "Общий склад" };
    std::cout << "-- ItemStorage<IEquippable> «" << common.GetName() << "»: IsEmpty() до переноса = " << common.IsEmpty()
              << "\n";
    common.TakeAll(weapons); // шаблонный метод: U = Weapon, T = IEquippable
    common.TakeAll(armors);  // шаблонный метод: U = Armor, T = IEquippable
    std::cout << "после TakeAll: common.Size() = " << common.Size() << ", weapons.Size() = " << weapons.Size()
              << ", armors.Size() = " << armors.Size() << "\n";
    std::cout << "common.CountEquipped() = " << common.CountEquipped()
              << ", CountAvailable() = " << common.CountAvailable() << "\n";
    const ItemStorage<IEquippable>& constCommon = common;
    for (std::size_t i = 0; i < constCommon.Size(); ++i)
    {
        const IEquippable& item = constCommon[i];
        std::cout << "  common[" << i << "]: слот «" << item.GetEquipmentSlot() << "», экипировано: "
                  << (item.IsEquipped() ? "да" : "нет") << "\n";
    }
    auto released = common.ReleaseAll();
    std::cout << "ReleaseAll(): получено " << released.size() << " предметов, common.Size() = " << common.Size()
              << ", common.IsEmpty() = " << common.IsEmpty() << "\n";
    // ItemStorage<QuestItem> quests{ "Квестовые" }; // не компилируется: QuestItem не реализует IEquippable
}

} // namespace

int main()
{
    std::cout << std::boolalpha << std::fixed << std::setprecision(1);
    DemoOverload();
    DemoOperators();
    DemoStream();
    DemoPercent();
    DemoStorage();
    return 0;
}
