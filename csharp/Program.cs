using System.Text;
using static System.Math;
using ItemCatalog = System.Collections.Generic.Dictionary<string, Rpg.Lab04.BaseItem>;

namespace Rpg.Lab04;

internal static class Program
{
    private static void PrintHeader(string text) => Console.WriteLine($"\n=== {text} ===");

    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;

        DemoHierarchy();
        DemoConstructorsAndCopies();
        DemoEquality();
        DemoStrings();
        DemoStaticAndThis();
    }

    // Тип предмета с одним свойством: общий для демонстрации наследования и копирования.
    private static EntityType MakeType(string name, string propertyName, double defaultValue, double minimum, double maximum)
    {
        var type = new EntityType(name, "предмет");
        type.AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
        return type;
    }

    // Массив BaseItem[]: разные наследники, работа через ссылку на базовый класс.
    private static void DemoHierarchy()
    {
        PrintHeader("Иерархия: массив BaseItem[] и вызовы через базовый класс");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);

        BaseItem[] items =
        {
            new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"),
            new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука"),
            new Weapon("кинжал", 1.5, 3.0, weaponType, 4.0, "колющий"),
        };

        // Псевдоним типа из директивы using: ItemCatalog вместо длинного имени Dictionary.
        ItemCatalog catalog = new();
        foreach (BaseItem item in items)
        {
            Console.WriteLine(item.Describe());
            Console.WriteLine(FormattableString.Invariant(
                $"  сила через BaseItem: {item.Power:F1}, инв. № {item.InventoryNumber}, тип «{item.Type.Name}»"));
            catalog[item.Name] = item;
        }

        if (catalog.TryGetValue("меч", out BaseItem? found) && found is not null)
        {
            Console.WriteLine($"Из каталога (псевдоним using): {found.Describe()}");
        }

        // using static System.Math: Max вызывается без имени класса.
        double reduced = Max(0.0, ((Weapon)items[0]).Damage - 2.0);
        Console.WriteLine(FormattableString.Invariant(
            $"Урон меча после снижения на 2: {reduced:F1} (Max из using static System.Math)"));
    }

    // Конструкторы с вызовом base(...) / this(...) и два вида копирования.
    private static void DemoConstructorsAndCopies()
    {
        PrintHeader("Конструкторы и копирование: MemberwiseClone(), конструктор копирования, Clone()");
        EntityType type = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);

        Console.WriteLine("-- конструктор по умолчанию Weapon():");
        var defaultWeapon = new Weapon();
        Console.WriteLine($"defaultWeapon: {defaultWeapon.Describe()}");

        Console.WriteLine("-- конструктор с параметрами (вызов base(...)):");
        var original = new Weapon("меч", 6.0, 5.0, type, 8.0, "рубящий");
        Console.WriteLine($"Оригинал: {original.Describe()}; свойств в типе: {original.Type.PropertyCount}");

        Console.WriteLine("-- поверхностная копия MemberwiseClone(): общий вложенный тип");
        BaseItem shallow = original.ShallowCopy();
        Console.WriteLine($"Один и тот же объект типа: {ReferenceEquals(original.Type, shallow.Type)}");
        shallow.AddTypeProperty("редкость", "ур.", 1.0, 0.0, 5.0);
        Console.WriteLine($"Свойств в типе оригинала после изменения у поверхностной копии: {original.Type.PropertyCount}");
        Console.WriteLine($"Свойств в типе поверхностной копии: {shallow.Type.PropertyCount}");

        Console.WriteLine("-- глубокая копия Clone(): собственный экземпляр типа");
        BaseItem deep = original.Clone();
        Console.WriteLine($"Один и тот же объект типа: {ReferenceEquals(original.Type, deep.Type)}");
        deep.AddTypeProperty("качество", "ур.", 2.0, 0.0, 5.0);
        Console.WriteLine($"Свойств в типе оригинала после изменения у глубокой копии: {original.Type.PropertyCount}");
        Console.WriteLine($"Свойств в типе глубокой копии: {deep.Type.PropertyCount}");

        Console.WriteLine("-- прямое копирование конструктором: new Weapon(original)");
        var direct = new Weapon(original);
        direct.AddTypeProperty("вес_в_руке", "ед.", 1.0, 0.0, 3.0);
        Console.WriteLine($"Свойств у оригинала: {original.Type.PropertyCount}, у direct: {direct.Type.PropertyCount}");
    }

    // Сравнение по содержимому: Equals и GetHashCode согласованы между собой.
    private static void DemoEquality()
    {
        PrintHeader("Сравнение по содержимому: Equals и GetHashCode");
        var first = new Weapon("меч", 6.0, 5.0, MakeType("Оружие", "урон", 8.0, 0.0, 50.0), 8.0, "рубящий");
        var same = new Weapon("меч", 6.0, 5.0, MakeType("Оружие", "урон", 8.0, 0.0, 50.0), 8.0, "рубящий");
        var other = new Weapon("меч", 6.0, 5.0, MakeType("Оружие", "урон", 8.0, 0.0, 50.0), 4.0, "колющий");

        Console.WriteLine($"first.Equals(same): {first.Equals(same)}");
        Console.WriteLine($"first == same по ссылкам (ReferenceEquals): {ReferenceEquals(first, same)}");
        Console.WriteLine($"first.GetHashCode() == same.GetHashCode(): {first.GetHashCode() == same.GetHashCode()}");
        Console.WriteLine($"first.Equals(other): {first.Equals(other)}");
        Console.WriteLine($"first.Equals(null): {first.Equals(null)}");
    }

    // Обработка строк по теме проекта: конкатенация, поиск, подстрока, сравнение.
    private static void DemoStrings()
    {
        PrintHeader("Строки: конкатенация, IndexOf, Substring, сравнение");
        var sword = new Weapon("Стальной меч рассвета", 6.0, 5.0, MakeType("Оружие", "урон", 8.0, 0.0, 50.0), 8.0,
            "рубящий");
        string name = sword.Name;
        string damageType = sword.DamageType;

        string label = sword.Type.Name + ": " + name + " (" + damageType + ")";
        Console.WriteLine($"Конкатенация: {label}");
        label += " — редкий";
        Console.WriteLine($"+=: {label}");

        string word = "меч";
        int pos = name.IndexOf(word, StringComparison.Ordinal);
        if (pos >= 0)
        {
            Console.WriteLine($"IndexOf(\"{word}\") = {pos} (позиция в символах UTF-16)");
            Console.WriteLine($"Substring({pos}, {word.Length}) = «{name.Substring(pos, word.Length)}»");
        }

        string part = "рассвет";
        int partPos = name.IndexOf(part, StringComparison.Ordinal);
        if (partPos >= 0)
        {
            Console.WriteLine($"Выделено слово: «{name.Substring(partPos, part.Length)}»");
        }

        Console.WriteLine($"name == \"Стальной меч рассвета\": {name == "Стальной меч рассвета"}");
        Console.WriteLine($"name.Equals(\"Стальной меч рассвета\"): {name.Equals("Стальной меч рассвета", StringComparison.Ordinal)}");
        Console.WriteLine($"name.StartsWith(\"Стальной\"): {name.StartsWith("Стальной", StringComparison.Ordinal)}");
    }

    // Статические члены, передача this в Inventory и полиморфные предметы в инвентаре.
    private static void DemoStaticAndThis()
    {
        PrintHeader("Статические члены, this и инвентарь");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        var bag = new Inventory(10.0);
        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука");

        if (sword.TakeFrom(bag))
        {
            bag.Put(sword);
        }

        if (shield.TakeFrom(bag))
        {
            bag.Put(shield);
        }

        Console.WriteLine($"В инвентаре: {bag}");
        Console.WriteLine($"sword через BaseItem: {((BaseItem)sword).Describe()}");
        Console.WriteLine($"shield через BaseItem: {((BaseItem)shield).Describe()}");

        sword.Wear(1.0);
        Console.WriteLine($"После износа: {sword}");
        bag.Take(sword);
        Console.WriteLine($"После изъятия меча: {bag}");

        Console.WriteLine($"Выдано инвентарных номеров: {BaseItem.IssuedNumberCount}");
        Console.WriteLine($"Следующий номер без объекта: {BaseItem.NextInventoryNumber()}");
        Console.WriteLine($"Выдано инвентарных номеров после вызова: {BaseItem.IssuedNumberCount}");
    }
}
