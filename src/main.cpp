//
// ФАЙЛ main.cpp
//
#include "entity_type.hpp"
#include "inventory.hpp"
#include "item.hpp"

#include <iostream>

using namespace rpg;

namespace
{

void PrintHeader(const char* text)
{
    std::cout << "\n=== " << text << " ===\n";
}

// Проверка правил предметной области: корректное действие, затем нарушение правила и отказ.
void DemoRules()
{
    PrintHeader("Проверка правил: корректное действие, затем нарушение правила и отказ");
    Inventory bag(10.0);
    Item sword("меч", 10.0, 5.0);
    Item shield("щит", 5.0, 8.0);

    std::cout << "-- правило 2 (вместимость 10.0), корректное действие: меч весом 10.0 помещается в пустой инвентарь:\n";
    if (sword.TakeFrom(bag))
    {
        bag.Put(&sword);
    }
    std::cout << "Инвентарь: " << bag.GetContents() << "\n";

    std::cout << "-- правило 2, нарушение: щит весом 5.0 не помещается к мечу:\n";
    if (shield.TakeFrom(bag))
    {
        bag.Put(&shield);
    }
    std::cout << "Инвентарь после отказа: " << bag.GetContents() << "\n";

    std::cout << "-- правило 5: меч изношен на 5.0 и перешёл в состояние «сломан»:\n";
    sword.Wear(5.0);
    std::cout << "Состояние меча: " << sword.GetStatus() << "\n";

    std::cout << "-- правило 3: сломанный меч нельзя взять:\n";
    if (sword.TakeFrom(bag))
    {
        bag.Put(&sword);
    }
    std::cout << "Инвентарь после отказа: " << bag.GetContents() << " (сломанный меч в инвентарь не попал)\n";

    std::cout << "-- ремонт: правило 3 перестаёт срабатывать, меч снова можно взять:\n";
    bag.Take(&sword);
    sword.Repair();
    std::cout << "Состояние меча: " << sword.GetStatus() << "\n";
    if (sword.TakeFrom(bag))
    {
        bag.Put(&sword);
    }
    std::cout << "Инвентарь: " << bag.GetContents() << "\n";
}

// Композиция: свойства — части типа, создаются и уничтожаются вместе с типом.
void DemoComposition()
{
    PrintHeader("Композиция: тип и его свойства");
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

// Время жизни: уничтожение инвентаря не уничтожает предметы.
void DemoAggregationLifetime()
{
    PrintHeader("Агрегация: время жизни предмета и инвентаря");
    Item sword("меч", 6.0, 5.0);
    {
        Inventory bag(10.0);
        bag.Put(&sword);
        std::cout << "-- выход из вложенного блока: инвентарь уничтожается\n";
    }
    std::cout << "После блока инвентаря предмет жив: " << sword.GetStatus() << "\n";
    sword.Wear(2.0);
    std::cout << "После блока предмет жив и работает: " << sword.GetStatus() << "\n";
}

// Динамическая инициализация: объект в куче, удаляет его delete.
void DemoDynamic()
{
    PrintHeader("Динамическая инициализация (new/delete)");
    Inventory* bag = new Inventory(10.0);
    Item* sword = new Item("меч", 6.0, 5.0);
    bag->Put(sword);
    std::cout << "Инвентарь: " << bag->GetContents() << "\n";
    bag->Take(sword);
    sword->Wear(2.0);
    delete bag;
    bag = nullptr;
    std::cout << "Инвентарь удалён, предмет жив: " << sword->GetStatus() << "\n";
    delete sword;
    sword = nullptr;
}

// Ссылка и указатель на один и тот же объект.
void DemoRefAndPtr()
{
    PrintHeader("Работа по ссылке и по указателю");
    Item sword("меч", 6.0, 5.0);
    Item& ref = sword;
    Item* ptr = &sword;
    ref.Wear(1.0);
    ptr->Wear(1.0);
    std::cout << "Один объект после двух обращений: " << sword.GetStatus() << "\n";
}

// Динамический массив объектов: один блок памяти, объекты подряд, нужен конструктор по умолчанию.
void DemoArrayOfObjects()
{
    PrintHeader("Динамический массив объектов (new Item[n])");
    Item* row = new Item[3];
    row[0].Wear(1.0);
    row[1].Wear(2.0);
    row[2].Wear(3.0);
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "row[" << i << "]: " << row[i].GetStatus() << "\n";
    }
    delete[] row;
    row = nullptr;
}

// Массив динамических объектов: массив указателей, объекты созданы по отдельности.
void DemoArrayOfPointers()
{
    PrintHeader("Массив динамических объектов (new Item*[n])");
    Item** shelf = new Item*[3];
    shelf[0] = new Item("меч", 6.0, 5.0);
    shelf[1] = new Item("щит", 5.0, 8.0);
    shelf[2] = new Item("сундук", 8.0, 10.0);
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "shelf[" << i << "]: " << shelf[i]->GetStatus() << "\n";
    }
    for (int i = 0; i < 3; ++i)
    {
        delete shelf[i];
        shelf[i] = nullptr;
    }
    delete[] shelf;
    shelf = nullptr;
}

} // namespace

int main()
{
    DemoComposition();
    DemoAggregationLifetime();
    DemoRules();
    DemoDynamic();
    DemoRefAndPtr();
    DemoArrayOfObjects();
    DemoArrayOfPointers();
    return 0;
}
