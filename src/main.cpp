//
// ФАЙЛ main.cpp
//
#include "armor.hpp"
#include "base_item.hpp"
#include "entity_type.hpp"
#include "equippable.hpp"
#include "fine_calculator.hpp"
#include "item_algorithms.hpp"
#include "item_search.hpp"
#include "item_storage.hpp"
#include "numeric_utils.hpp"
#include "payment.hpp"
#include "quest_item.hpp"
#include "rental.hpp"
#include "rental_registry.hpp"
#include "rubles.hpp"
#include "weapon.hpp"

#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <variant>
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

// Фонд гильдии: владеющий вектор полиморфных предметов (оружие, броня, квестовый предмет).
ItemList MakeFund()
{
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    const auto questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

    ItemList items;
    items.push_back(std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"));
    items.push_back(std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука"));
    items.push_back(std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"));
    items.push_back(std::make_unique<Armor>("кольчуга", 10.0, 12.0, armorType, 8.0, "корпус"));
    return items;
}

// Журнал выдач гильдии для демонстраций алгоритмов и лямбд.
std::vector<Rental> MakeRentals()
{
    return {
        Rental{ "Иванов", "меч", ItemCategory::eWeapon, 0, true },
        Rental{ "Петров", "кольчуга", ItemCategory::eArmor, 12, false },
        Rental{ "Сидорова", "ключ от подземелья", ItemCategory::eQuestItem, 40, false },
        Rental{ "Козлов", "кинжал", ItemCategory::eWeapon, 2, false },
    };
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

    // Массив из пункта 12 ЛР 4 переведён в std::vector (ЛР 7, п. 1)
    ItemList items;
    items.push_back(std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"));
    items.push_back(std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука"));
    items.push_back(std::make_unique<QuestItem>("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"));

    std::cout << "-- operator<<(std::ostream&, const BaseItem&) через ссылку на абстрактный класс:\n";
    std::ranges::for_each(items, [](const auto& item) {
        const BaseItem& reference = *item;
        // оператор вывода выбран при компиляции по типу BaseItem,
        // а Describe() внутри него — виртуальный, поэтому печатается настоящий тип объекта
        std::cout << reference << "\n";
    });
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

// ЛР 7, п. 1. Контейнеры: std::array, std::vector, std::list, std::map, std::span.
void DemoContainers()
{
    PrintHeader("6. Контейнеры: std::array, std::vector, std::list, std::map и std::span");

    std::cout << "-- std::array<Rubles, 3> kDailyFine: три тарифа по категориям предмета (размер известен при "
                 "компиляции):\n";
    std::cout << "  оружие: " << DailyFine(ItemCategory::eWeapon) << ", броня: " << DailyFine(ItemCategory::eArmor)
              << ", квестовый предмет: " << DailyFine(ItemCategory::eQuestItem) << "\n";

    std::cout << "-- std::vector<std::unique_ptr<BaseItem>>: фонд предметов (владеет объектами базового и производных "
                 "классов):\n";
    {
        ItemList fund = MakeFund();
        std::cout << "  в фонде " << fund.size() << " предметов:\n";
        std::ranges::for_each(fund, [](const auto& item) { std::cout << "    " << *item << "\n"; });
        std::cout << "  доступ по номеру: fund[0]->GetName() = «" << fund[0]->GetName() << "»\n";
    }

    std::cout << "-- std::list<std::string> waitlist: очередь на редкий предмет «Клинок Зари»:\n";
    std::list<std::string> waitlist{ "Иванов", "Петров", "Сидорова" };
    std::cout << "  стартовая очередь:";
    std::ranges::for_each(waitlist, [](const std::string& name) { std::cout << " " << name; });
    std::cout << "\n";
    const auto petrov = std::ranges::find(waitlist, std::string{ "Петров" });
    if (petrov != waitlist.end())
    {
        waitlist.erase(petrov); // найденная позиция удаляется без сдвига остальных элементов
    }
    std::cout << "  после std::find + erase (Петров передумал):";
    std::ranges::for_each(waitlist, [](const std::string& name) { std::cout << " " << name; });
    std::cout << "\n";
    waitlist.push_back("Козлов");
    std::cout << "  после push_back (Козлов встал в конец):";
    std::ranges::for_each(waitlist, [](const std::string& name) { std::cout << " " << name; });
    std::cout << "\n";

    std::cout << "-- std::map<std::string, Rubles> debts: долги по фамилии (поиск по ключу и обход по алфавиту):\n";
    std::map<std::string, Rubles> debts{
        { "Петров", Rubles{ 120 } },
        { "Иванов", Rubles{ 30 } },
    };
    debts["Сидорова"] += Rubles{ 15 }; // ключа не было — operator[] создал Rubles{} и прибавил 15 руб.
    std::cout << "  debts.contains(\"Петров\") = " << debts.contains("Петров")
              << ", debts.find(\"Козлов\") == debts.end(): " << (debts.find("Козлов") == debts.end()) << "\n";
    std::ranges::for_each(debts, [](const auto& entry) {
        std::cout << "  " << entry.first << ": " << entry.second << "\n";
    });

    std::cout << "-- std::span<const Rubles>: одна функция TotalFines для vector, array и их части:\n";
    const std::vector<Rubles> fines{ DailyFine(ItemCategory::eWeapon) * 12, DailyFine(ItemCategory::eArmor) * 5,
                                     DailyFine(ItemCategory::eQuestItem) * 40 };
    std::cout << "  fines: " << fines[0] << ", " << fines[1] << ", " << fines[2] << "\n";
    std::cout << "  TotalFines(fines) = " << TotalFines(fines) << "\n";
    std::cout << "  TotalFines(std::span{ fines }.first(2)) = " << TotalFines(std::span{ fines }.first(2)) << "\n";
    std::cout << "  TotalFines(kDailyFine) = " << TotalFines(kDailyFine) << "\n";
}

// ЛР 7, пп. 2 и 4. Алгоритмы над фондом предметов; условия и сравнения — лямбды.
void DemoItemAlgorithms()
{
    PrintHeader("7. Алгоритмы над фондом: min_element, max_element, find_if, any_of, copy, copy_if, sort, views, erase_if");
    ItemList fund = MakeFund();
    fund[1]->Wear(8.0); // щит изношен до предела и сломан

    std::cout << "-- Состав фонда (щит сломан):\n";
    std::ranges::for_each(fund, [](const auto& item) { std::cout << "  " << *item << "\n"; });

    std::cout << "-- std::ranges::min_element / max_element с лямбдой-сравнением по весу:\n";
    const BaseItem* lightest = LightestItem(fund);
    const BaseItem* heaviest = HeaviestItem(fund);
    if (lightest != nullptr)
    {
        std::cout << "  самый лёгкий: «" << lightest->GetName() << "» (вес " << lightest->GetWeight() << ")\n";
    }
    if (heaviest != nullptr)
    {
        std::cout << "  самый тяжёлый: «" << heaviest->GetName() << "» (вес " << heaviest->GetWeight() << ")\n";
    }

    const BaseItem* broken = FindFirstBroken(fund);
    std::cout << "-- std::ranges::find_if (первый сломанный) и std::ranges::any_of (есть ли сломанные):\n";
    std::cout << "  FindFirstBroken: " << (broken != nullptr ? broken->Describe() : std::string{ "не найден" }) << "\n";
    std::cout << "  HasBroken = " << HasBroken(fund) << "\n";

    // Подборки из наблюдающих указателей действительны, пока жив фонд и пока он не изменён
    const std::vector<const BaseItem*> copies = CopyFund(fund);
    std::cout << "-- std::ranges::copy + views::transform: копия фонда из наблюдающих указателей (" << copies.size()
              << " шт.):";
    std::ranges::for_each(copies, [](const BaseItem* item) { std::cout << " «" << item->GetName() << "»"; });
    std::cout << "\n";

    const std::vector<const BaseItem*> brokenCopies = CopyBroken(fund);
    std::cout << "-- std::ranges::copy_if: подборка только сломанных (" << brokenCopies.size() << " шт.):";
    std::ranges::for_each(brokenCopies, [](const BaseItem* item) { std::cout << " «" << item->GetName() << "»"; });
    std::cout << "\n";

    const std::vector<std::string> powerful = NamesWithPowerAbove(fund, 5.0);
    std::cout << "-- std::views::filter + std::views::transform: названия предметов с силой > 5.0:";
    std::ranges::for_each(powerful, [](const std::string& name) { std::cout << " " << name; });
    std::cout << "\n";

    SortByPower(fund);
    std::cout << "-- std::ranges::sort с лямбдой (по силе, при равенстве — по названию):\n";
    std::ranges::for_each(fund, [](const auto& item) {
        std::cout << "  «" << item->GetName() << "»: сила " << item->GetPower() << "\n";
    });

    // copies и brokenCopies больше не используются: ниже контейнер изменяется,
    // а после изменения контейнера старые указатели и итераторы на его элементы применять нельзя
    const std::size_t removed = RemoveBroken(fund);
    std::cout << "-- std::erase_if (remove_if + erase): удалено сломанных " << removed << ", в фонде осталось "
              << fund.size() << ":\n";
    std::ranges::for_each(fund, [](const auto& item) { std::cout << "  «" << item->GetName() << "»\n"; });
}

// ЛР 7, пп. 2 и 4. Алгоритмы над журналом выдач: sort, views, copy_if, transform, any_of, max_element, remove_if.
void DemoRentalAlgorithms()
{
    PrintHeader("8. Алгоритмы над журналом выдач: sort, views, copy_if, transform, any_of, max_element, remove_if + erase");
    std::vector<Rental> rentals = MakeRentals();

    std::cout << "-- Исходный журнал выдач (std::vector<Rental>):\n";
    std::ranges::for_each(rentals, [](const Rental& rental) { std::cout << "  " << rental << "\n"; });

    std::ranges::sort(rentals, [](const Rental& left, const Rental& right) {
        return left.overdueDays < right.overdueDays;
    });
    std::cout << "-- std::ranges::sort по дням просрочки (правило сравнения — лямбда):\n";
    std::ranges::for_each(rentals, [](const Rental& rental) { std::cout << "  " << rental << "\n"; });

    std::cout << "-- std::views::filter + std::views::transform: должники с просрочкой больше 10 дней:\n";
    auto debtorNames = rentals
        | std::views::filter([](const Rental& rental) { return !rental.returned && rental.overdueDays > 10; })
        | std::views::transform([](const Rental& rental) { return rental.borrower; });
    std::ranges::for_each(debtorNames, [](const std::string& name) { std::cout << " " << name; });
    std::cout << "\n";

    std::vector<Rental> overdue;
    std::ranges::copy_if(rentals, std::back_inserter(overdue), [](const Rental& rental) {
        return rental.overdueDays > 0 && !rental.returned;
    });
    std::cout << "-- std::ranges::copy_if: невозвращённые просроченные выдачи (" << overdue.size() << " шт.):\n";
    std::ranges::for_each(overdue, [](const Rental& rental) { std::cout << "  " << rental << "\n"; });

    std::vector<Rubles> fines;
    fines.reserve(rentals.size());
    std::ranges::transform(rentals, std::back_inserter(fines), [](const Rental& rental) {
        return DailyFine(rental.category) * rental.overdueDays;
    });
    std::cout << "-- std::ranges::transform: штраф по каждой выдаче:";
    std::ranges::for_each(fines, [](Rubles fine) { std::cout << " " << fine; });
    std::cout << "\n  TotalFines(fines) = " << TotalFines(fines) << "\n";

    const bool callNeeded = std::ranges::any_of(rentals, [](const Rental& rental) { return rental.overdueDays > 30; });
    std::cout << "-- std::ranges::any_of: есть ли просрочка больше 30 дней: " << callNeeded << "\n";

    const auto mostLate = std::ranges::max_element(rentals, [](const Rental& left, const Rental& right) {
        return left.overdueDays < right.overdueDays;
    });
    if (mostLate != rentals.end())
    {
        std::cout << "-- std::ranges::max_element: самая долгая просрочка — " << *mostLate << "\n";
    }

    const auto removed = std::ranges::remove_if(rentals, [](const Rental& rental) { return rental.returned; });
    rentals.erase(removed.begin(), removed.end());
    std::cout << "-- std::ranges::remove_if + erase: убраны возвращённые выдачи, осталось " << rentals.size() << ":\n";
    std::ranges::for_each(rentals, [](const Rental& rental) { std::cout << "  " << rental << "\n"; });
}

// ЛР 7, п. 3. std::variant: способы оплаты штрафа и обработка через std::visit.
void DemoVariant()
{
    PrintHeader("9. std::variant: оплата штрафа наличными, картой или списанием; обработка через std::visit");
    const std::vector<Payment> payments{
        Cash{ Rubles{ 120 } },
        Card{ Rubles{ 400 }, "4421" },
        Waiver{ "сотрудник гильдии" },
    };

    std::cout << "-- std::visit(Overloaded{...}, payment) — для каждого варианта своя лямбда:\n";
    std::ranges::for_each(payments, [](const Payment& payment) {
        std::cout << "  " << DescribePayment(payment) << "\n";
    });

    Rubles paid{};
    std::ranges::for_each(payments, [&paid](const Payment& payment) { paid += PaidAmount(payment); });
    std::cout << "-- оплачено деньгами (обобщённая лямбда в std::visit: поле amount есть у Cash и Card): " << paid
              << "\n";
    if (const Cash* cash = std::get_if<Cash>(&payments[0]))
    {
        std::cout << "-- std::get_if<Cash>(&payments[0]) -> наличные " << cash->amount << "\n";
    }
    std::cout << "-- std::get_if<Waiver>(&payments[0]) == nullptr: " << (std::get_if<Waiver>(&payments[0]) == nullptr)
              << "\n";
}

// ЛР 7, п. 5. Захват переменных: по значению, по ссылке и [this].
void DemoCapture()
{
    PrintHeader("10. Лямбда-функции: захват по значению [limit], по ссылке [&limit] и указателя [this]");
    const std::vector<Rental> rentals = MakeRentals();

    int limit = 10;
    const auto byValue = [limit](const Rental& rental) { return rental.overdueDays > limit; };
    const auto byReference = [&limit](const Rental& rental) { return rental.overdueDays > limit; };
    limit = 30;

    const auto countByValue = std::ranges::count_if(rentals, byValue);
    const auto countByReference = std::ranges::count_if(rentals, byReference);
    std::cout << "-- После создания обеих лямбд значение limit изменено: 10 -> " << limit << "\n";
    std::cout << "  захват по значению [limit] (копия 10 на момент создания): count_if = " << countByValue << "\n";
    std::cout << "  захват по ссылке [&limit] (видит текущее значение 30): count_if = " << countByReference << "\n";
    std::cout << "  разница: по значению сравнение с 10 даёт 2 (Петров 12, Сидорова 40), по ссылке с 30 — 1 "
                 "(Сидорова 40)\n";

    const RentalRegistry registry{ 3, rentals };
    std::cout << "-- [this] в методе RentalRegistry::CountDebtors(): льготных дней " << registry.GetGraceDays()
              << ", должников " << registry.CountDebtors() << "\n";
}

// ЛР 7, п. 6. std::function в поле: правило штрафа задаётся лямбдой и заменяется другой лямбдой.
void DemoFunctionField()
{
    PrintHeader("11. std::function в поле: правило штрафа задаётся лямбдой и заменяется другой лямбдой");
    FineCalculator calculator{ [](int days) { return Rubles{ 10 } * days; } };
    std::cout << "-- Правило «10 руб. за день просрочки» (лямбда в конструкторе):\n";
    std::cout << "  FineFor(12) = " << calculator.FineFor(12) << "\n";

    calculator.SetPolicy([](int days) { return std::min(Rubles{ 5 } * days, Rubles{ 100 }); });
    std::cout << "-- После SetPolicy: правило «5 руб. в день, но не больше 100 руб.» (другая лямбда):\n";
    std::cout << "  FineFor(12) = " << calculator.FineFor(12) << "\n";
    std::cout << "  FineFor(40) = " << calculator.FineFor(40) << "\n";
}

// ЛР 7, п. 7. Обобщённая лямбда: параметр auto и вызов с контейнерами разных типов.
void DemoGenericLambda()
{
    PrintHeader("12. Обобщённая лямбда: параметр auto и вызов с контейнерами разных типов");
    const auto printAll = [](const auto& container) {
        for (const auto& element : container)
        {
            std::cout << element << "; ";
        }
        std::cout << "\n";
    };

    const std::vector<Rubles> fines{ Rubles{ 180 }, Rubles{ 50 }, Rubles{ 200 } };
    const std::list<std::string> waitlist{ "Иванов", "Сидорова", "Козлов" };
    const std::array<Rubles, 3> dailyFine{ kDailyFine };

    std::cout << "-- Одна лямбда printAll с параметром const auto& для трёх контейнеров:\n";
    std::cout << "  std::vector<Rubles>: ";
    printAll(fines);
    std::cout << "  std::list<std::string>: ";
    printAll(waitlist);
    std::cout << "  std::array<Rubles, 3>: ";
    printAll(dailyFine);

    const auto printVector = [&printAll]<typename T>(const std::vector<T>& values) { printAll(values); };
    std::cout << "-- Шаблонная лямбда C++20 []<typename T>(const std::vector<T>&):\n";
    std::cout << "  printVector(fines): ";
    printVector(fines);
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
    DemoContainers();
    DemoItemAlgorithms();
    DemoRentalAlgorithms();
    DemoVariant();
    DemoCapture();
    DemoFunctionField();
    DemoGenericLambda();
    return 0;
}
