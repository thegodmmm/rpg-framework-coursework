//
// ФАЙЛ main.cpp
//
#include "armor.hpp"
#include "base_item.hpp"
#include "combat_style.hpp"
#include "entity_type.hpp"
#include "equippable.hpp"
#include "exceptions.hpp"
#include "fighter.hpp"
#include "inventory.hpp"
#include "quest_item.hpp"
#include "weapon.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

using namespace rpg;

// Деструкторы и перемещающие операции помечены noexcept — проверка на этапе компиляции.
static_assert(std::is_nothrow_destructible_v<BaseItem>);
static_assert(std::is_nothrow_move_constructible_v<EntityType>);
static_assert(std::is_nothrow_move_assignable_v<EntityType>);
static_assert(std::is_nothrow_move_constructible_v<Weapon>);
static_assert(std::is_nothrow_move_assignable_v<Weapon>);
static_assert(std::is_nothrow_move_constructible_v<Armor>);
static_assert(std::is_nothrow_move_assignable_v<Armor>);
static_assert(std::is_nothrow_move_constructible_v<QuestItem>);
static_assert(std::is_nothrow_move_constructible_v<Fighter>);

namespace
{

void PrintHeader(const char* text)
{
    std::cout << "\n=== " << text << " ===\n";
}

// Тип предмета с одним свойством: общий для демонстрации наследования и копирования.
std::shared_ptr<EntityType> MakeType(std::string_view name, std::string_view propertyName, double defaultValue,
                                     double minimum, double maximum)
{
    auto type = std::make_shared<EntityType>(name, "предмет");
    type->AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
    return type;
}

// Защищённый блок с полной цепочкой обработчиков: от частных типов к общим.
template <typename Action>
void RunGuarded(const char* label, Action action)
{
    std::cout << "-- " << label << ":\n";
    try
    {
        action();
        std::cout << "   результат: действие выполнено успешно\n";
    }
    catch (const InventoryOverflowError& error)
    {
        std::cout << "   catch (InventoryOverflowError): " << error.what() << "\n";
        std::cout << "   обработчик: предмет оставлен у торговца\n";
    }
    catch (const InventoryError& error)
    {
        std::cout << "   catch (InventoryError): " << error.what() << "\n";
        std::cout << "   обработчик: повторная операция пропущена\n";
    }
    catch (const ItemBrokenError& error)
    {
        std::cout << "   catch (ItemBrokenError): " << error.what() << "\n";
        std::cout << "   обработчик: предмет отправлен в ремонт\n";
    }
    catch (const EquipmentError& error)
    {
        std::cout << "   catch (EquipmentError): " << error.what() << "\n";
        std::cout << "   обработчик: экипировка не изменена\n";
    }
    catch (const std::runtime_error& error)
    {
        std::cout << "   catch (std::runtime_error): " << error.what() << "\n";
    }
    catch (const InvalidItemError& error)
    {
        std::cout << "   catch (InvalidItemError): " << error.what() << "\n";
        std::cout << "   обработчик: неверные данные отклонены\n";
    }
    catch (const std::logic_error& error)
    {
        std::cout << "   catch (std::logic_error): " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "   catch (std::exception): " << error.what() << "\n";
    }
}

// 1. Интерфейс IEquippable и множественное наследование.
void DemoInterface()
{
    PrintHeader("1. Интерфейс IEquippable и множественное наследование");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    auto sword = std::make_shared<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    auto shield = std::make_shared<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
    auto key = std::make_shared<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

    std::cout << "class Weapon final : public BaseItem, public IEquippable\n";
    std::cout << "class Armor : public BaseItem, public IEquippable\n";
    std::cout << "class QuestItem final : public BaseItem  (IEquippable не реализует)\n";
    std::cout << "Один объект Weapon одновременно является BaseItem и IEquippable:\n";
    std::cout << "  как BaseItem:    " << static_cast<BaseItem&>(*sword).Describe() << "\n";
    std::cout << "  как IEquippable: слот «" << static_cast<IEquippable&>(*sword).GetEquipmentSlot() << "»\n";

    // Код ниже работает только через интерфейс и не знает конкретных классов предметов.
    std::cout << "-- код через интерфейс IEquippable (не знает, Weapon это или Armor):\n";
    EquipItem(*sword, "Иван");
    EquipItem(*shield, "Иван");
    std::cout << "  меч: слот «" << static_cast<IEquippable&>(*sword).GetEquipmentSlot() << "», экипирован: "
              << (sword->IsEquipped() ? "да" : "нет") << "\n";
    std::cout << "  щит: слот «" << static_cast<IEquippable&>(*shield).GetEquipmentSlot() << "», экипирован: "
              << (shield->IsEquipped() ? "да" : "нет") << "\n";
    UnequipItem(*sword);
    std::cout << "Квестовый предмет «" << key->GetName() << "» интерфейс не реализует: " << key->Describe() << "\n";
}

// 2. Раннее и позднее связывание.
void DemoBinding()
{
    PrintHeader("2. Раннее и позднее связывание");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    auto sword = std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    auto shield = std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
    auto key = std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

    BaseItem* base = sword.get();
    std::cout << "-- указатель BaseItem* на объект Weapon:\n";
    std::cout << "base->GetCategory() — невиртуальный, раннее связывание: \"" << base->GetCategory() << "\"\n";
    std::cout << "base->Describe()    — виртуальный, позднее связывание: " << base->Describe() << "\n";
    Weapon* direct = sword.get();
    std::cout << "direct->GetCategory() — тип Weapon*, раннее связывание: \"" << direct->GetCategory() << "\"\n";

    std::cout << "-- ссылка BaseItem& на объект Armor:\n";
    BaseItem& baseArmor = *shield;
    std::cout << "baseArmor.GetCategory() — раннее связывание: \"" << baseArmor.GetCategory() << "\"\n";
    std::cout << "baseArmor.Describe()    — позднее связывание: " << baseArmor.Describe() << "\n";

    std::cout << "-- ссылка BaseItem& на объект QuestItem:\n";
    BaseItem& baseQuest = *key;
    std::cout << "baseQuest.GetCategory() — раннее связывание: \"" << baseQuest.GetCategory() << "\"\n";
    std::cout << "baseQuest.Describe()    — позднее связывание: " << baseQuest.Describe() << "\n";
}

// 3. Проверка типа во время выполнения: dynamic_cast.
void DemoDynamicCast()
{
    PrintHeader("3. Проверка типа во время выполнения: dynamic_cast");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    std::unique_ptr<BaseItem> items[3];
    items[0] = std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    items[1] = std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
    items[2] = std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

    for (int i = 0; i < 3; ++i)
    {
        BaseItem& item = *items[i];
        if (auto* equippable = dynamic_cast<IEquippable*>(&item))
        {
            std::cout << "dynamic_cast<IEquippable*>(«" << item.GetName() << "») != nullptr: слот «"
                      << equippable->GetEquipmentSlot() << "»\n";
            EquipItem(*equippable, "Иван");
        }
        else
        {
            std::cout << "dynamic_cast<IEquippable*>(«" << item.GetName() << "») == nullptr: «" << item.GetName()
                      << "» нельзя экипировать\n";
        }
    }
}

// 4. Конфигурирование: объект поведения ICombatStyle в std::unique_ptr.
void DemoConfiguration()
{
    PrintHeader("4. Конфигурирование: объект поведения ICombatStyle в std::unique_ptr");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    auto sword = std::make_shared<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");

    std::cout << "-- статическое конфигурирование: стиль задан при создании Fighter\n";
    Fighter fighter{ "Иван", sword, std::make_unique<AggressiveStyle>() };
    std::cout << "Стиль: " << fighter.GetStyleName() << "\n";
    double damage = fighter.Attack();
    std::cout << "Урон удара: " << damage << "\n";

    std::cout << "-- динамическое конфигурирование: SetStyle(std::make_unique<DefensiveStyle>())\n";
    fighter.SetStyle(std::make_unique<DefensiveStyle>());
    std::cout << "Стиль: " << fighter.GetStyleName() << "\n";
    damage = fighter.Attack();
    std::cout << "Урон удара: " << damage << "\n";

    std::cout << "-- динамическое конфигурирование: SetStyle(std::make_unique<PreciseStyle>())\n";
    fighter.SetStyle(std::make_unique<PreciseStyle>());
    std::cout << "Стиль: " << fighter.GetStyleName() << "\n";
    damage = fighter.Attack();
    std::cout << "Урон удара: " << damage << "\n";

    std::cout << "Базовый урон оружия при смене стиля не менялся: " << sword->GetPower() << "\n";
}

// 5. Исключения: правила предметной области, try/catch, порядок обработчиков, свёртка стека.
void DemoExceptions()
{
    PrintHeader("5. Исключения: правила предметной области, try/catch, порядок обработчиков");
    std::cout << "static_assert: деструкторы и перемещающие операции помечены noexcept — проверено при компиляции\n";

    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    Inventory bag{ 10.0 };
    auto sword = std::make_shared<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    auto shield = std::make_shared<Armor>("тяжёлый щит", 8.0, 10.0, armorType, 7.0, "левая рука");
    auto broken = std::make_shared<Weapon>("сломанный кинжал", 1.0, 2.0, weaponType, 3.0, "колющий");

    RunGuarded("успешное действие: положить меч в инвентарь", [&] { bag.Put(sword); });
    RunGuarded("нарушение правила 2: щит не помещается (6 + 8 > 10)", [&] { bag.Put(shield); });
    RunGuarded("повторное добавление: меч уже лежит", [&] { bag.Put(sword); });
    RunGuarded("успешное действие: надеть меч на Ивана", [&] { EquipItem(*sword, "Иван"); });
    RunGuarded("нарушение: повторная экипировка меча", [&] { EquipItem(*sword, "Пётр"); });
    RunGuarded("успешное действие: износ кинжала до поломки", [&] { broken->Wear(2.0); });
    RunGuarded("нарушение правила 3: экипировка сломанного кинжала", [&] { EquipItem(*broken, "Пётр"); });
    RunGuarded("нарушение: износ сломанного кинжала", [&] { broken->Wear(1.0); });
    RunGuarded("нарушение: отрицательный износ", [&] { sword->Wear(-1.0); });
    RunGuarded("нарушение: пустое имя нового предмета", [&] {
        Weapon bad{ "", 1.0, 5.0, weaponType, 3.0, "рубящий" };
        (void)bad;
    });
    RunGuarded("нарушение: значение свойства вне диапазона", [&] {
        weaponType->AddProperty("крит", "%", 200.0, 0.0, 100.0);
    });
    RunGuarded("нарушение: свойство не найдено", [&] { (void)weaponType->MakeDefaultValue("неизвестное"); });
    RunGuarded("нарушение: ремонт целого предмета", [&] { sword->Repair(); });
    RunGuarded("свёртка стека: локальный предмет уничтожается при исключении", [&] {
        Weapon temp{ "временный клинок", 1.0, 3.0, weaponType, 2.0, "колющий" };
        (void)temp;
        bag.Put(shield);
    });
    RunGuarded("успешное действие: ремонт сломанного кинжала", [&] { broken->Repair(); });
    RunGuarded("успешное действие: изъять меч из инвентаря", [&] { bag.Take(sword); });
}

} // namespace

int main()
{
    std::cout << std::fixed << std::setprecision(1);
    DemoInterface();
    DemoBinding();
    DemoDynamicCast();
    DemoConfiguration();
    DemoExceptions();
    return 0;
}
