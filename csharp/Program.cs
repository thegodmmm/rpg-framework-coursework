using System.Text;

namespace Rpg.Lab05;

internal static class Program
{
    private static void PrintHeader(string text) => Console.WriteLine($"\n=== {text} ===");

    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;

        DemoInterface();
        DemoBinding();
        DemoTypeChecks();
        DemoComparable();
        DemoConfiguration();
        DemoExceptions();
    }

    // Тип предмета с одним свойством: общий для всех демонстраций.
    private static EntityType MakeType(string name, string propertyName, double defaultValue, double minimum, double maximum)
    {
        var type = new EntityType(name, "предмет");
        type.AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
        return type;
    }

    // Защищённый блок с полной цепочкой обработчиков от частных типов к общему
    // и блоком finally, который выполняется при любом исходе.
    private static void RunGuarded(string label, Action action)
    {
        Console.WriteLine($"-- {label}:");
        try
        {
            action();
            Console.WriteLine("   результат: действие выполнено успешно");
        }
        catch (InventoryOverflowException error)
        {
            Console.WriteLine($"   catch (InventoryOverflowException): {error.Message}");
            Console.WriteLine("   обработчик: предмет оставлен у торговца");
        }
        catch (InventoryException error)
        {
            Console.WriteLine($"   catch (InventoryException): {error.Message}");
            Console.WriteLine("   обработчик: повторная операция пропущена");
        }
        catch (ItemBrokenException error)
        {
            Console.WriteLine($"   catch (ItemBrokenException): {error.Message}");
            Console.WriteLine("   обработчик: предмет отправлен в ремонт");
        }
        catch (EquipmentException error)
        {
            Console.WriteLine($"   catch (EquipmentException): {error.Message}");
            Console.WriteLine("   обработчик: экипировка не изменена");
        }
        catch (InvalidItemException error)
        {
            Console.WriteLine($"   catch (InvalidItemException): {error.Message}");
            Console.WriteLine("   обработчик: неверные данные отклонены");
        }
        catch (Exception error)
        {
            Console.WriteLine($"   catch (Exception): {error.Message}");
            Console.WriteLine("   обработчик: непредвиденная ошибка, работа продолжена");
        }
        finally
        {
            Console.WriteLine("   finally: выполняется при любом исходе — и после успеха, и после исключения");
        }
    }

    // 1. Интерфейс IEquippable и множественное наследование.
    private static void DemoInterface()
    {
        PrintHeader("1. Интерфейс IEquippable и множественное наследование");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
        var key = new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

        Console.WriteLine("class Weapon : BaseItem, IEquippable");
        Console.WriteLine("class Armor : BaseItem, IEquippable");
        Console.WriteLine("class QuestItem : BaseItem  (IEquippable не реализует)");
        Console.WriteLine("Один объект Weapon одновременно является BaseItem и IEquippable:");
        Console.WriteLine($"  как BaseItem:    {((BaseItem)sword).Describe()}");
        Console.WriteLine($"  как IEquippable: слот «{((IEquippable)sword).EquipmentSlot}»");

        // Код ниже работает только через интерфейс и не знает конкретных классов предметов.
        Console.WriteLine("-- код через интерфейс IEquippable (не знает, Weapon это или Armor):");
        Equipment.EquipItem(sword, "Иван");
        Equipment.EquipItem(shield, "Иван");
        Console.WriteLine($"  меч: слот «{((IEquippable)sword).EquipmentSlot}», экипирован: {(sword.IsEquipped ? "да" : "нет")}");
        Console.WriteLine($"  щит: слот «{((IEquippable)shield).EquipmentSlot}», экипирован: {(shield.IsEquipped ? "да" : "нет")}");
        Equipment.UnequipItem(sword);
        Console.WriteLine($"Квестовый предмет «{key.Name}» интерфейс не реализует: {key.Describe()}");
    }

    // 2. Раннее и позднее связывание: new против override.
    private static void DemoBinding()
    {
        PrintHeader("2. Раннее и позднее связывание: new против override");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука");
        var key = new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота");

        BaseItem baseSword = sword;
        Console.WriteLine("-- ссылка BaseItem на объект Weapon:");
        Console.WriteLine($"baseSword.Category() — невиртуальный (new), раннее связывание: \"{baseSword.Category()}\"");
        Console.WriteLine($"baseSword.Describe() — виртуальный (override), позднее связывание: {baseSword.Describe()}");
        Weapon directSword = sword;
        Console.WriteLine($"directSword.Category() — тип Weapon, раннее связывание: \"{directSword.Category()}\"");

        BaseItem baseArmor = shield;
        Console.WriteLine("-- ссылка BaseItem на объект Armor:");
        Console.WriteLine($"baseArmor.Category() — раннее связывание: \"{baseArmor.Category()}\"");
        Console.WriteLine($"baseArmor.Describe() — позднее связывание: {baseArmor.Describe()}");

        BaseItem baseQuest = key;
        Console.WriteLine("-- ссылка BaseItem на объект QuestItem:");
        Console.WriteLine($"baseQuest.Category() — раннее связывание: \"{baseQuest.Category()}\"");
        Console.WriteLine($"baseQuest.Describe() — позднее связывание: {baseQuest.Describe()}");
    }

    // 3. Проверка типа во время выполнения: is и as.
    private static void DemoTypeChecks()
    {
        PrintHeader("3. Проверка типа во время выполнения: is и as");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        BaseItem[] items =
        {
            new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"),
            new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука"),
            new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"),
        };

        foreach (BaseItem item in items)
        {
            if (item is IEquippable equippable)
            {
                Console.WriteLine($"is IEquippable: «{item.Name}» реализует интерфейс, слот «{equippable.EquipmentSlot}»");
                Equipment.EquipItem(equippable, "Иван");
            }
            else
            {
                IEquippable? maybe = item as IEquippable;
                Console.WriteLine($"as IEquippable: {(maybe is null ? "null" : "не null")} — «{item.Name}» нельзя экипировать");
            }
        }
    }

    // 4. Стандартный интерфейс IComparable<BaseItem>: сортировка по имени.
    private static void DemoComparable()
    {
        PrintHeader("4. Стандартный интерфейс IComparable<BaseItem>: сортировка по имени");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        BaseItem[] items =
        {
            new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"),
            new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука"),
            new Weapon("кинжал", 1.5, 3.0, weaponType, 4.0, "колющий"),
            new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"),
            new Armor("броня", 8.0, 10.0, armorType, 3.0, "корпус"),
        };

        Console.WriteLine("-- до сортировки: " + string.Join(", ", items.Select(item => item.Name)));
        Console.WriteLine($"-- CompareTo: «{items[0].Name}».CompareTo(«{items[1].Name}») = {items[0].CompareTo(items[1])}");
        Array.Sort(items); // сортировка знает только об IComparable<BaseItem>
        Console.WriteLine("-- после Array.Sort (по имени): " + string.Join(", ", items.Select(item => item.Name)));
    }

    // 5. Конфигурирование: объект поведения ICombatStyle.
    private static void DemoConfiguration()
    {
        PrintHeader("5. Конфигурирование: объект поведения ICombatStyle");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");

        Console.WriteLine("-- статическое конфигурирование: стиль задан при создании Fighter");
        var fighter = new Fighter("Иван", sword, new AggressiveStyle());
        Console.WriteLine($"Стиль: {fighter.StyleName}");
        double damage = fighter.Attack();
        Console.WriteLine(FormattableString.Invariant($"Урон удара: {damage:F1}"));

        Console.WriteLine("-- динамическое конфигурирование: SetStyle(new DefensiveStyle())");
        fighter.SetStyle(new DefensiveStyle());
        Console.WriteLine($"Стиль: {fighter.StyleName}");
        damage = fighter.Attack();
        Console.WriteLine(FormattableString.Invariant($"Урон удара: {damage:F1}"));

        Console.WriteLine("-- динамическое конфигурирование: SetStyle(new PreciseStyle())");
        fighter.SetStyle(new PreciseStyle());
        Console.WriteLine($"Стиль: {fighter.StyleName}");
        damage = fighter.Attack();
        Console.WriteLine(FormattableString.Invariant($"Урон удара: {damage:F1}"));

        Console.WriteLine(FormattableString.Invariant(
            $"Базовый урон оружия при смене стиля не менялся: {sword.Power:F1}"));
    }

    // 6. Исключения: правила предметной области, try/catch/finally, порядок обработчиков.
    private static void DemoExceptions()
    {
        PrintHeader("6. Исключения: правила предметной области, try/catch/finally, порядок обработчиков");
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        var bag = new Inventory(10.0);
        var sword = new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий");
        var shield = new Armor("тяжёлый щит", 8.0, 10.0, armorType, 7.0, "левая рука");
        var broken = new Weapon("сломанный кинжал", 1.0, 2.0, weaponType, 3.0, "колющий");

        RunGuarded("успешное действие: положить меч в инвентарь", () => bag.Put(sword));
        RunGuarded("нарушение правила 2: щит не помещается (6 + 8 > 10)", () => bag.Put(shield));
        RunGuarded("повторное добавление: меч уже лежит", () => bag.Put(sword));
        RunGuarded("успешное действие: надеть меч на Ивана", () => Equipment.EquipItem(sword, "Иван"));
        RunGuarded("нарушение: повторная экипировка меча", () => Equipment.EquipItem(sword, "Пётр"));
        RunGuarded("успешное действие: износ кинжала до поломки", () => broken.Wear(2.0));
        RunGuarded("нарушение правила 3: экипировка сломанного кинжала", () => Equipment.EquipItem(broken, "Пётр"));
        RunGuarded("нарушение: износ сломанного кинжала", () => broken.Wear(1.0));
        RunGuarded("нарушение: отрицательный износ", () => sword.Wear(-1.0));
        RunGuarded("нарушение: пустое имя нового предмета", () =>
        {
            var bad = new Weapon(string.Empty, 1.0, 5.0, weaponType, 3.0, "рубящий");
            _ = bad;
        });
        RunGuarded("нарушение: значение свойства вне диапазона", () =>
            weaponType.AddProperty("крит", "%", 200.0, 0.0, 100.0));
        RunGuarded("нарушение: свойство не найдено", () => _ = weaponType.MakeDefaultValue("неизвестное"));
        RunGuarded("нарушение: ремонт целого предмета", () => sword.Repair());
        RunGuarded("finally после исключения: щит снова не помещается", () => bag.Put(shield));
        RunGuarded("успешное действие: ремонт сломанного кинжала", () => broken.Repair());
        RunGuarded("успешное действие: изъять меч из инвентаря", () => bag.Take(sword));
    }
}
