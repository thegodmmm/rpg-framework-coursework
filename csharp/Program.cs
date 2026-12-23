using System.Text;

namespace Rpg.Lab06;

internal static class Program
{
    private static void PrintHeader(string text) => Console.WriteLine($"\n=== {text} ===");

    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;

        DemoOverload();
        DemoOperators();
        DemoInternalAccess();
        DemoGenericMethod();
        DemoGenericClass();
    }

    // Тип предмета с одним свойством: общий для всех демонстраций.
    private static EntityType MakeType(string name, string propertyName, double defaultValue, double minimum, double maximum)
    {
        var type = new EntityType(name, "предмет");
        type.AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
        return type;
    }

    // 1. Перегрузка методов: поиск по названию и по инвентарному номеру.
    private static void DemoOverload()
    {
        PrintHeader("1. Перегрузка методов: поиск предмета по названию и по инвентарному номеру");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
        var key = new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");
        List<BaseItem> items = new() { sword, shield, key };

        BaseItem? byName = ItemSearch.Find(items, "меч");
        BaseItem? byNumber = ItemSearch.Find(items, sword.InventoryNumber);
        BaseItem? missing = ItemSearch.Find(items, "нет такого предмета");

        Console.WriteLine("-- ItemSearch.Find(items, string) — версия для названия:");
        Console.WriteLine($"Find(items, \"меч\") -> {byName?.Describe() ?? "не найден"}");
        Console.WriteLine("-- ItemSearch.Find(items, int) — версия для инвентарного номера:");
        Console.WriteLine($"Find(items, {sword.InventoryNumber}) -> {byNumber?.Describe() ?? "не найден"}");
        Console.WriteLine($"Find(items, \"нет такого предмета\") -> {missing?.Describe() ?? "не найден"}");
        Console.WriteLine("Оба метода — один Find, компилятор выбрал перегрузку по типу второго аргумента.");
    }

    // 2. Перегрузка операторов: Rubles и BaseItem.
    private static void DemoOperators()
    {
        PrintHeader("2. Перегрузка операторов: Rubles (арифметика, ==/!=) и BaseItem (==/!= поверх Equals)");
        var fine = new Rubles(10);
        var deposit = new Rubles(250, 50);

        Console.WriteLine("-- Rubles: operator+, operator* (арифметика), CompareTo и ToString:");
        Rubles total = fine * 12 + deposit;
        Console.WriteLine($"fine = {fine}, deposit = {deposit}");
        Console.WriteLine($"fine * 12 + deposit = {total}");
        total += new Rubles(0, 99); // += компилятор выводит из operator+
        Console.WriteLine($"total += new Rubles(0, 99) -> {total}");
        Console.WriteLine($"3 * fine = {3 * fine}");
        Rubles scaled = deposit * 2;
        scaled *= 3; // *= компилятор выводит из operator*
        Console.WriteLine($"scaled = (deposit * 2) *= 3 -> {scaled}");
        Console.WriteLine($"fine.CompareTo(deposit) = {fine.CompareTo(deposit)} (< 0)");

        Console.WriteLine("-- Rubles: ==, !=, <, >, <=, >= согласованы с Equals/GetHashCode/CompareTo:");
        Console.WriteLine($"fine < deposit: {fine < deposit}");
        Console.WriteLine($"fine <= deposit: {fine <= deposit}");
        Console.WriteLine($"deposit > fine: {deposit > fine}");
        Console.WriteLine($"deposit >= fine: {deposit >= fine}");
        Console.WriteLine($"fine == new Rubles(10, 0): {fine == new Rubles(10, 0)}");
        Console.WriteLine($"fine.Equals(new Rubles(10, 0)): {fine.Equals(new Rubles(10, 0))}");
        Console.WriteLine($"fine != deposit: {fine != deposit}");
        Console.WriteLine($"хеши равных сумм совпадают: {fine.GetHashCode() == new Rubles(10, 0).GetHashCode()}");

        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var sameSword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука");

        BaseItem first = sword;
        BaseItem second = sameSword;
        BaseItem third = shield;
        Console.WriteLine("-- BaseItem: operator== и operator!= вызывают Equals/GetHashCode из ЛР4:");
        Console.WriteLine($"меч == такой же меч: {first == second}");
        Console.WriteLine($"меч != щит: {first != third}");
        Console.WriteLine($"first.Equals(second): {first.Equals(second)}");
        Console.WriteLine($"хеши равных предметов совпадают: {first.GetHashCode() == second.GetHashCode()}");
        Console.WriteLine($"ToString() меча: {sword}");
    }

    // 3. Аналог дружественного доступа: internal.
    private static void DemoInternalAccess()
    {
        PrintHeader("3. Аналог дружественного доступа: internal");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        Console.WriteLine("WarehouseAudit.Inspect(sword) — другой класс той же сборки читает internal-метод BaseItem:");
        Console.WriteLine($"  {WarehouseAudit.Inspect(sword)}");
        Console.WriteLine("В C# friend нет: internal открывает член не одной функции, а всем классам сборки (проекта).");
    }

    // 4. Обобщённый метод с ограничением типа.
    private static void DemoGenericMethod()
    {
        PrintHeader("4. Обобщённый метод Percent<T> с ограничением where T : INumber<T>");
        Console.WriteLine(FormattableString.Invariant($"Percent(6, 10)    = {NumericMath.Percent(6, 10):F1} %  (T = int)"));
        Console.WriteLine(FormattableString.Invariant($"Percent(1.5, 6.0) = {NumericMath.Percent(1.5, 6.0):F1} %  (T = double)"));
        Console.WriteLine(FormattableString.Invariant($"Percent(3L, 18L)  = {NumericMath.Percent(3L, 18L):F1} %  (T = long)"));
    }

    // 5. Обобщённый класс с ограничением типа и обобщённый метод внутри него.
    private static void DemoGenericClass()
    {
        PrintHeader("5. Обобщённый класс ItemStorage<T> where T : IEquippable и обобщённый метод TakeAll<U>");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);

        var weapons = new ItemStorage<Weapon>("Оружейная");
        weapons.Add(new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"));
        weapons.Add(new Weapon("кинжал", 1.5, 3.0, weaponType, 4.0, "колющий"));
        Console.WriteLine($"-- ItemStorage<Weapon> «{weapons.Name}»: Count = {weapons.Count}, IsEmpty = {weapons.IsEmpty}");
        Console.WriteLine($"weapons[0].Damage = {weapons[0].Damage} (weapons[0] имеет тип Weapon, без приведения)");
        Equipment.EquipItem(weapons[0], "Иван");
        Console.WriteLine($"CountEquipped() = {weapons.CountEquipped()}, CountAvailable() = {weapons.CountAvailable()}");

        var armors = new ItemStorage<Armor>("Броня");
        armors.Add(new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука"));
        armors.Add(new Armor("кольчуга", 10.0, 12.0, armorType, 8.0, "корпус"));
        Console.WriteLine($"-- ItemStorage<Armor>: Count = {armors.Count}, armors[1].Defense = {armors[1].Defense}");
        Equipment.EquipItem(armors[1], "Пётр");

        var common = new ItemStorage<IEquippable>("Общий склад");
        Console.WriteLine($"-- ItemStorage<IEquippable> «{common.Name}»: IsEmpty до переноса = {common.IsEmpty}");
        common.TakeAll(weapons); // обобщённый метод: U = Weapon, T = IEquippable
        common.TakeAll(armors);  // обобщённый метод: U = Armor, T = IEquippable
        Console.WriteLine($"после TakeAll: common.Count = {common.Count}, weapons.Count = {weapons.Count}, armors.Count = {armors.Count}");
        Console.WriteLine($"common.CountEquipped() = {common.CountEquipped()}, CountAvailable() = {common.CountAvailable()}");
        for (int i = 0; i < common.Count; ++i)
        {
            IEquippable item = common[i];
            Console.WriteLine($"  common[{i}]: слот «{item.EquipmentSlot}», экипировано: {(item.IsEquipped ? "да" : "нет")}");
        }
        List<IEquippable> released = common.ReleaseAll();
        Console.WriteLine($"ReleaseAll(): получено {released.Count} предметов, common.Count = {common.Count}, common.IsEmpty = {common.IsEmpty}");
        // var quests = new ItemStorage<QuestItem>("Квестовые"); // не компилируется: QuestItem не реализует IEquippable
    }
}
