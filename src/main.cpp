//
// ФАЙЛ main.cpp
//
#include "entity_type.hpp"
#include "inventory.hpp"
#include "item.hpp"

#include <iostream>
#include <memory>

using namespace rpg;

namespace
{

void PrintHeader(const char* text)
{
    std::cout << "\n=== " << text << " ===\n";
}

// Композиция: свойства — части типа; тип владеет ими единолично (std::unique_ptr).
void DemoComposition()
{
    PrintHeader("Композиция: тип и его свойства (unique_ptr)");
    {
        EntityType character("Персонаж", "персонаж");
        character.AddProperty("здоровье", "ед.", 100.0, 0.0, 100.0);
        character.AddProperty("сила", "ед.", 10.0, 0.0, 30.0);
        std::cout << "Свойств у типа: " << character.GetPropertyCount() << "\n";
        double health = 0.0;
        if (character.MakeDefaultValue("здоровье", health))
        {
            std::cout << "Здоровье по умолчанию: " << health << "\n";
        }
        std::cout << "-- выход из вложенного блока: сначала части, затем целое\n";
    }
    std::cout << "После блока тип «Персонаж» уничтожен вместе со свойствами.\n";
}

// Агрегация: инвентарь только наблюдает за предметами (std::weak_ptr) и не продлевает им жизнь.
void DemoAggregationLifetime()
{
    PrintHeader("Агрегация: инвентарь наблюдает за предметом (weak_ptr)");
    auto sword = std::make_shared<Item>("меч", 6.0, 5.0);
    {
        auto bag = std::make_unique<Inventory>(10.0);
        bag->Put(sword);
        std::cout << "Владельцев меча (use_count): " << sword.use_count() << " — инвентарь не владелец\n";
        std::cout << "-- выход из вложенного блока: инвентарь уничтожается, предмет остаётся у владельца\n";
    }
    std::cout << "После блока инвентаря предмет жив: " << sword->GetStatus() << "\n";
    sword->Wear(2.0);
    std::cout << "После блока предмет жив и работает: " << sword->GetStatus() << "\n";

    std::cout << "-- предмет исчезает, пока лежит в инвентаре: weak_ptr истекает\n";
    Inventory bag(10.0);
    auto ghost = std::make_shared<Item>("призрак", 2.0, 3.0);
    bag.Put(ghost);
    ghost.reset();
    std::cout << "Инвентарь после исчезновения последнего владельца: " << bag.GetContents() << "\n";
}

// Проверка правил предметной области: корректное действие, затем нарушение правила и отказ.
void DemoRules()
{
    PrintHeader("Проверка правил: корректное действие, затем нарушение правила и отказ");
    Inventory bag(10.0);
    auto sword = std::make_shared<Item>("меч", 10.0, 5.0);
    auto shield = std::make_shared<Item>("щит", 5.0, 8.0);

    std::cout << "-- правило 2 (вместимость 10.0), корректное действие: меч весом 10.0 помещается в пустой инвентарь:\n";
    if (sword->TakeFrom(bag))
    {
        bag.Put(sword);
    }
    std::cout << "Инвентарь: " << bag.GetContents() << "\n";

    std::cout << "-- правило 2, нарушение: щит весом 5.0 не помещается к мечу:\n";
    if (shield->TakeFrom(bag))
    {
        bag.Put(shield);
    }
    std::cout << "Инвентарь после отказа: " << bag.GetContents() << "\n";

    std::cout << "-- правило 5: меч изношен на 5.0 и перешёл в состояние «сломан»:\n";
    sword->Wear(5.0);
    std::cout << "Состояние меча: " << sword->GetStatus() << "\n";

    std::cout << "-- правило 3: сломанный меч нельзя взять:\n";
    if (sword->TakeFrom(bag))
    {
        bag.Put(sword);
    }
    std::cout << "Инвентарь после отказа: " << bag.GetContents() << " (сломанный меч в инвентарь не попал)\n";

    std::cout << "-- ремонт: правило 3 перестаёт срабатывать, меч снова можно взять:\n";
    bag.Take(sword);
    sword->Repair();
    std::cout << "Состояние меча: " << sword->GetStatus() << "\n";
    if (sword->TakeFrom(bag))
    {
        bag.Put(sword);
    }
    std::cout << "Инвентарь: " << bag.GetContents() << "\n";
}

// unique_ptr: единственный владелец; объект уничтожается при выходе из блока.
void DemoUniquePtr()
{
    PrintHeader("unique_ptr: один владелец, уничтожение при выходе из блока");
    {
        auto sword = std::make_unique<Item>("меч", 6.0, 5.0);
        sword->Wear(1.0);
        std::cout << "В блоке: " << sword->GetStatus() << "\n";
        std::cout << "-- выход из блока: unique_ptr сам освободит объект\n";
    }
    std::cout << "После блока предмет «меч» уничтожен (сообщение ~Item выше).\n";

    std::cout << "-- передача владения через std::move:\n";
    auto original = std::make_unique<Item>("щит", 5.0, 8.0);
    std::unique_ptr<Item> moved = std::move(original);
    if (!original)
    {
        std::cout << "original пуст: владение передано в moved\n";
    }
    std::cout << "moved: " << moved->GetStatus() << "\n";
}

// shared_ptr: несколько владельцев; объект уничтожается вместе с последним.
void DemoSharedPtr()
{
    PrintHeader("shared_ptr: счётчик владельцев");
    auto first = std::make_shared<Item>("меч", 6.0, 5.0);
    std::cout << "Владельцев: " << first.use_count() << "\n";
    {
        std::shared_ptr<Item> second = first;
        std::cout << "После копирования: " << first.use_count() << " (second — второй владелец)\n";
        second->Wear(1.0);
        std::cout << "Состояние через second: " << second->GetStatus() << "\n";
        std::cout << "-- выход из блока: second уничтожен\n";
    }
    std::cout << "После уничтожения копии: " << first.use_count() << "\n";
    first.reset();
    std::cout << "После reset последнего владельца предмет уничтожен.\n";
}

// weak_ptr: наблюдатель; не владеет и не продлевает жизнь, перед использованием проверяют lock().
void DemoWeakPtr()
{
    PrintHeader("weak_ptr: наблюдатель не продлевает жизнь объекта");
    std::weak_ptr<Item> observer;
    {
        auto owner = std::make_shared<Item>("сундук", 8.0, 10.0);
        observer = owner;
        std::cout << "Владельцев: " << owner.use_count() << " (weak_ptr не считается)\n";
        if (std::shared_ptr<Item> locked = observer.lock())
        {
            std::cout << "lock(): объект жив: " << locked->GetStatus() << "\n";
        }
        owner.reset();
        if (std::shared_ptr<Item> locked = observer.lock())
        {
            std::cout << "lock(): объект жив: " << locked->GetStatus() << "\n";
        }
        else
        {
            std::cout << "lock(): пустой указатель — объект уничтожен\n";
        }
    }
    std::cout << "После блока observer.lock() " << (observer.lock() ? "жив" : "пуст") << "\n";
}

// Динамический массив объектов: один блок памяти, объекты подряд; освобождает unique_ptr<Item[]>.
void DemoArrayOfObjects()
{
    PrintHeader("Массив объектов: std::unique_ptr<Item[]>");
    auto row = std::make_unique<Item[]>(3);
    row[0].Wear(1.0);
    row[1].Wear(2.0);
    row[2].Wear(3.0);
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "row[" << i << "]: " << row[i].GetStatus() << "\n";
    }
    std::cout << "-- выход из функции: unique_ptr<Item[]> освободит массив\n";
}

// Массив объектов, созданных по отдельности: массив unique_ptr, у каждого элемента свой владелец.
void DemoArrayOfPointers()
{
    PrintHeader("Массив указателей: std::unique_ptr<Item> shelf[3]");
    std::unique_ptr<Item> shelf[3];
    shelf[0] = std::make_unique<Item>("меч", 6.0, 5.0);
    shelf[1] = std::make_unique<Item>("щит", 5.0, 8.0);
    shelf[2] = std::make_unique<Item>("сундук", 8.0, 10.0);
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "shelf[" << i << "]: " << shelf[i]->GetStatus() << "\n";
    }
    std::cout << "-- выход из функции: элементы массива уничтожаются в обратном порядке\n";
}

} // namespace

int main()
{
    DemoComposition();
    DemoAggregationLifetime();
    DemoRules();
    DemoUniquePtr();
    DemoSharedPtr();
    DemoWeakPtr();
    DemoArrayOfObjects();
    DemoArrayOfPointers();
    return 0;
}
