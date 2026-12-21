//
// ФАЙЛ main.cpp
//
#include "armor.hpp"
#include "base_item.hpp"
#include "entity_type.hpp"
#include "inventory.hpp"
#include "weapon.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

using namespace rpg;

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

// Массив unique_ptr<BaseItem>: разные наследники, работа через указатель на базовый класс.
void DemoHierarchy()
{
    PrintHeader("Иерархия: массив std::unique_ptr<BaseItem> и вызовы через базовый указатель");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);

    std::unique_ptr<BaseItem> items[3];
    items[0] = std::make_unique<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    items[1] = std::make_unique<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
    items[2] = std::make_unique<Weapon>("кинжал", 1.5, 3.0, weaponType, 4.0, "колющий");

    std::cout << std::fixed << std::setprecision(1);
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "items[" << i << "]: " << items[i]->Describe() << "\n";
        std::cout << "  сила через BaseItem: " << items[i]->GetPower() << ", инв. № " << items[i]->GetInventoryNumber()
                  << ", тип «" << items[i]->GetType().GetName() << "»\n";
    }
    std::cout << "-- выход из функции: unique_ptr<BaseItem> уничтожает наследников через виртуальный деструктор\n";
}

// Виртуальный деструктор: удаление наследника через указатель на базовый класс.
void DemoVirtualDestructor()
{
    PrintHeader("Виртуальный деструктор: удаление наследника через unique_ptr<BaseItem>");
    const auto type = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    std::unique_ptr<BaseItem> item = std::make_unique<Weapon>("кинжал", 1.5, 3.0, type, 4.0, "колющий");
    std::cout << "Перед reset(): " << item->Describe() << "\n";
    std::cout << "-- item.reset(): сначала ~Weapon, затем ~BaseItem\n";
    item.reset();
    std::cout << "После reset() указатель пуст: " << (item ? "нет" : "да") << "\n";
}

// Порядок вызова конструкторов и деструкторов для наследника Weapon.
void DemoConstructors()
{
    PrintHeader("Конструкторы: по умолчанию, с параметрами, копирования, перемещения");
    const auto type = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    {
        std::cout << "-- конструктор по умолчанию:\n";
        Weapon defaultWeapon;
        std::cout << "-- конструктор с параметрами (базовый — в списке инициализации):\n";
        Weapon sword{ "меч", 6.0, 5.0, type, 8.0, "рубящий" };
        std::cout << "-- конструктор копирования (глубокая копия):\n";
        Weapon copy{ sword };
        std::cout << "-- конструктор перемещения:\n";
        Weapon moved{ std::move(copy) };
        std::cout << "moved: " << moved.Describe() << "\n";
        std::cout << "copy после перемещения: имя «" << copy.GetName() << "»\n";
        std::cout << "-- выход из блока: деструкторы в обратном порядке\n";
    }
}

// Поверхностная копия делит вложенный тип, глубокая — создаёт собственный экземпляр.
void DemoCopyAndClone()
{
    PrintHeader("Поверхностная и глубокая копия: shared_ptr, конструктор копирования, Clone()");
    const auto type = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    Weapon original{ "меч", 6.0, 5.0, type, 8.0, "рубящий" };
    std::cout << "Оригинал: " << original.Describe() << "; свойств в типе: " << original.GetType().GetPropertyCount()
              << "\n";

    std::cout << "-- поверхностная копия: новый предмет, но общий вложенный тип\n";
    std::unique_ptr<BaseItem> shallow = original.ShallowCopy();
    shallow->AddTypeProperty("редкость", "ур.", 1.0, 0.0, 5.0);
    std::cout << "Свойств в типе оригинала после изменения у поверхностной копии: "
              << original.GetType().GetPropertyCount() << " (общий тип)\n";
    std::cout << "Свойств в типе поверхностной копии: " << shallow->GetType().GetPropertyCount() << "\n";

    std::cout << "-- глубокая копия: собственный экземпляр типа\n";
    std::unique_ptr<BaseItem> deep = original.Clone();
    deep->AddTypeProperty("качество", "ур.", 2.0, 0.0, 5.0);
    std::cout << "Свойств в типе оригинала после изменения у глубокой копии: "
              << original.GetType().GetPropertyCount() << " (оригинал не изменился)\n";
    std::cout << "Свойств в типе глубокой копии: " << deep->GetType().GetPropertyCount() << "\n";

    std::cout << "-- прямое копирование конструктором: Weapon direct{ original };\n";
    Weapon direct{ original };
    direct.AddTypeProperty("вес_в_руке", "ед.", 1.0, 0.0, 3.0);
    std::cout << "Свойств у оригинала: " << original.GetType().GetPropertyCount() << ", у direct: "
              << direct.GetType().GetPropertyCount() << "\n";
    std::cout << "-- выход из функции: direct, deep, shallow, original, затем общий тип\n";
}

// Присваивание с проверкой this, цепочка присваиваний и статический счётчик.
void DemoAssignmentAndThis()
{
    PrintHeader("Присваивание, this и статический счётчик");
    const auto typeA = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto typeB = MakeType("Оружие", "урон", 6.0, 0.0, 50.0);
    Weapon first{ "клинок", 4.0, 5.0, typeA, 7.0, "рубящий" };
    Weapon second{ "топор", 7.0, 6.0, typeB, 9.0, "рубящий" };

    std::cout << "-- глубокое присваивание: first = second\n";
    first = second;
    first.AddTypeProperty("новое", "ед.", 1.0, 0.0, 3.0);
    std::cout << "Свойств у second: " << second.GetType().GetPropertyCount() << ", у first: "
              << first.GetType().GetPropertyCount() << " (тип first — собственная копия)\n";

    std::cout << "-- самоприсваивание через ссылку-псевдоним: alias = first\n";
    Weapon& alias = first;
    alias = first;
    std::cout << "first после самоприсваивания: " << first.Describe() << "\n";

    std::cout << "-- цепочка присваиваний: third = first = second (operator= возвращает *this)\n";
    Weapon third;
    third = first = second;
    std::cout << "third: " << third.Describe() << "\n";

    std::cout << "Выдано инвентарных номеров: " << BaseItem::GetIssuedNumberCount() << "\n";
    std::cout << "Следующий номер без объекта: " << BaseItem::NextInventoryNumber() << "\n";
    std::cout << "Выдано инвентарных номеров после вызова: " << BaseItem::GetIssuedNumberCount() << "\n";
}

// Обработка строк по теме проекта: конкатенация, поиск, подстрока, сравнение.
void DemoStrings()
{
    PrintHeader("Строки: конкатенация, find, substr, сравнение");
    const auto type = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    Weapon sword{ "Стальной меч рассвета", 6.0, 5.0, type, 8.0, "рубящий" };
    const std::string name = std::string(sword.GetName());
    const std::string damageType = std::string(sword.GetDamageType());

    const std::string label = std::string(sword.GetType().GetName()) + ": " + name + " (" + damageType + ")";
    std::cout << "Конкатенация: " << label << "\n";
    std::string full = label;
    full += " — редкий";
    std::cout << "+=: " << full << "\n";

    const std::string word = "меч";
    const std::size_t pos = name.find(word);
    if (pos != std::string::npos)
    {
        std::cout << "find(\"" << word << "\") = " << pos << " (смещение в байтах UTF-8)\n";
        std::cout << "substr(" << pos << ", " << word.size() << ") = «" << name.substr(pos, word.size()) << "»\n";
    }
    const std::string part = "рассвет";
    const std::size_t partPos = name.find(part);
    if (partPos != std::string::npos)
    {
        std::cout << "Выделено слово: «" << name.substr(partPos, part.size()) << "»\n";
    }
    std::cout << "Сравнение name == \"Стальной меч рассвета\": "
              << (name == "Стальной меч рассвета" ? "истина" : "ложь") << "\n";
    std::cout << "Сравнение name.compare(0, 16, \"Стальной\") == 0: "
              << (name.compare(0, 16, "Стальной") == 0 ? "истина" : "ложь") << "\n";
    std::cout << "Сравнение имени предмета с образцом: "
              << (sword.GetName() == "Стальной меч рассвета" ? "истина" : "ложь") << "\n";
}

// Инвентарь из ЛР 3 теперь наблюдает за полиморфными предметами через weak_ptr<BaseItem>.
void DemoInventory()
{
    PrintHeader("Инвентарь: полиморфные предметы через weak_ptr<BaseItem>");
    const auto weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
    const auto armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
    auto bag = std::make_unique<Inventory>(10.0);
    auto sword = std::make_shared<Weapon>("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
    auto shield = std::make_shared<Armor>("щит", 4.0, 8.0, armorType, 5.0, "левая рука");

    if (sword->TakeFrom(*bag))
    {
        bag->Put(sword);
    }
    if (shield->TakeFrom(*bag))
    {
        bag->Put(shield);
    }
    std::cout << "В инвентаре: " << bag->GetContents() << "\n";

    std::shared_ptr<BaseItem> swordBase = sword;
    std::shared_ptr<BaseItem> shieldBase = shield;
    std::cout << "sword через BaseItem: " << swordBase->Describe() << "\n";
    std::cout << "shield через BaseItem: " << shieldBase->Describe() << "\n";

    sword->Wear(1.0);
    std::cout << "После износа: " << sword->GetStatus() << "\n";
    bag->Take(sword);
    std::cout << "После изъятия меча: " << bag->GetContents() << "\n";
}

} // namespace

int main()
{
    DemoHierarchy();
    DemoVirtualDestructor();
    DemoConstructors();
    DemoCopyAndClone();
    DemoAssignmentAndThis();
    DemoStrings();
    DemoInventory();
    return 0;
}
