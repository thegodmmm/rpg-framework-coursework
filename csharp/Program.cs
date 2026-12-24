using System.Text;

namespace Rpg.Lab07;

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
        DemoContainers();
        DemoItemAlgorithms();
        DemoRentalAlgorithms();
        DemoVariant();
        DemoCapture();
        DemoFunctionField();
        DemoGenericLambda();
    }

    // Тип предмета с одним свойством: общий для всех демонстраций.
    private static EntityType MakeType(string name, string propertyName, double defaultValue, double minimum, double maximum)
    {
        var type = new EntityType(name, "предмет");
        type.AddProperty(propertyName, "ед.", defaultValue, minimum, maximum);
        return type;
    }

    // Фонд гильдии: список полиморфных предметов (оружие, броня, квестовый предмет).
    private static List<BaseItem> MakeFund()
    {
        EntityType weaponType = MakeType("Оружие", "урон", 8.0, 0.0, 50.0);
        EntityType armorType = MakeType("Броня", "защита", 5.0, 0.0, 30.0);
        EntityType questType = MakeType("Квестовый предмет", "вес", 0.5, 0.0, 5.0);

        return new List<BaseItem>
        {
            new Weapon("меч", 6.0, 5.0, weaponType, 8.0, "рубящий"),
            new Armor("щит", 4.0, 8.0, armorType, 5.0, "левая рука"),
            new QuestItem("ключ от подземелья", 0.5, 3.0, questType, "открывает ворота"),
            new Armor("кольчуга", 10.0, 12.0, armorType, 8.0, "корпус"),
        };
    }

    // Журнал выдач гильдии для демонстраций алгоритмов и лямбд.
    private static List<Rental> MakeRentals() => new()
    {
        new Rental("Иванов", "меч", ItemCategory.Weapon, 0, true),
        new Rental("Петров", "кольчуга", ItemCategory.Armor, 12, false),
        new Rental("Сидорова", "ключ от подземелья", ItemCategory.QuestItem, 40, false),
        new Rental("Козлов", "кинжал", ItemCategory.Weapon, 2, false),
    };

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

    // ЛР 7, п. 1. Контейнеры: массив, List, LinkedList, SortedDictionary и ReadOnlySpan.
    private static void DemoContainers()
    {
        PrintHeader("6. Контейнеры: массив, List<T>, LinkedList<T>, SortedDictionary и ReadOnlySpan<T>");

        Console.WriteLine("-- Rubles[] RentalRules.DailyFine: три тарифа по категориям предмета (размер известен при создании):");
        Console.WriteLine($"  оружие: {RentalRules.FineFor(ItemCategory.Weapon)}, броня: {RentalRules.FineFor(ItemCategory.Armor)}, квестовый предмет: {RentalRules.FineFor(ItemCategory.QuestItem)}");

        Console.WriteLine("-- List<BaseItem>: фонд предметов (ссылки на объекты базового и производных классов):");
        {
            List<BaseItem> fund = MakeFund();
            Console.WriteLine($"  в фонде {fund.Count} предметов:");
            foreach (BaseItem item in fund)
            {
                Console.WriteLine($"    {item}");
            }
            Console.WriteLine($"  доступ по номеру: fund[0].Name = «{fund[0].Name}»");
        }

        Console.WriteLine("-- LinkedList<string> waitlist: очередь на редкий предмет «Клинок Зари»:");
        var waitlist = new LinkedList<string>(new[] { "Иванов", "Петров", "Сидорова" });
        Console.WriteLine($"  стартовая очередь: {string.Join(" ", waitlist)}");
        LinkedListNode<string>? petrov = waitlist.Find("Петров");
        if (petrov is not null)
        {
            waitlist.Remove(petrov); // найденный узел удаляется без сдвига остальных элементов
        }
        Console.WriteLine($"  после Find + Remove (Петров передумал): {string.Join(" ", waitlist)}");
        waitlist.AddLast("Козлов");
        Console.WriteLine($"  после AddLast (Козлов встал в конец): {string.Join(" ", waitlist)}");

        Console.WriteLine("-- SortedDictionary<string, Rubles> debts: долги по фамилии (поиск по ключу и обход по алфавиту):");
        var debts = new SortedDictionary<string, Rubles>
        {
            ["Петров"] = new Rubles(120),
            ["Иванов"] = new Rubles(30),
        };
        // В отличие от std::map operator[], индексатор SortedDictionary при отсутствии ключа бросает
        // KeyNotFoundException, поэтому элемент добавляется явным присваиванием
        debts["Сидорова"] = new Rubles(15);
        Console.WriteLine($"  debts.ContainsKey(\"Петров\") = {debts.ContainsKey("Петров")}, debts.ContainsKey(\"Козлов\") = {debts.ContainsKey("Козлов")}");
        foreach (KeyValuePair<string, Rubles> entry in debts)
        {
            Console.WriteLine($"  {entry.Key}: {entry.Value}");
        }

        Console.WriteLine("-- ReadOnlySpan<Rubles>: одна функция TotalFines для массива, списка (через CollectionsMarshal) и их части:");
        Rubles[] fines = { RentalRules.FineFor(ItemCategory.Weapon) * 12, RentalRules.FineFor(ItemCategory.Armor) * 5, RentalRules.FineFor(ItemCategory.QuestItem) * 40 };
        Console.WriteLine($"  fines: {fines[0]}, {fines[1]}, {fines[2]}");
        Console.WriteLine($"  TotalFines(fines) = {RentalRules.TotalFines(fines)}");
        Console.WriteLine($"  TotalFines(fines.AsSpan(0, 2)) = {RentalRules.TotalFines(fines.AsSpan(0, 2))}");
        Console.WriteLine($"  TotalFines(RentalRules.DailyFine) = {RentalRules.TotalFines(RentalRules.DailyFine)}");
    }

    // ЛР 7, пп. 2 и 4. Алгоритмы LINQ и List<T> над фондом предметов; условия и сравнения — лямбды.
    private static void DemoItemAlgorithms()
    {
        PrintHeader("7. Алгоритмы над фондом: MinBy, MaxBy, FirstOrDefault, Any, ToList, Where, Sort, RemoveAll");
        List<BaseItem> fund = MakeFund();
        fund[1].Wear(8.0); // щит изношен до предела и сломан

        Console.WriteLine("-- Состав фонда (щит сломан):");
        foreach (BaseItem item in fund)
        {
            Console.WriteLine($"  {item}");
        }

        Console.WriteLine("-- MinBy / MaxBy с лямбдой-селектором по весу:");
        BaseItem? lightest = ItemAlgorithms.LightestItem(fund);
        BaseItem? heaviest = ItemAlgorithms.HeaviestItem(fund);
        if (lightest is not null)
        {
            Console.WriteLine($"  самый лёгкий: «{lightest.Name}» (вес {lightest.Weight:F1})");
        }
        if (heaviest is not null)
        {
            Console.WriteLine($"  самый тяжёлый: «{heaviest.Name}» (вес {heaviest.Weight:F1})");
        }

        BaseItem? broken = ItemAlgorithms.FindFirstBroken(fund);
        Console.WriteLine("-- FirstOrDefault (первый сломанный) и Any (есть ли сломанные):");
        Console.WriteLine($"  FindFirstBroken: {broken?.Describe() ?? "не найден"}");
        Console.WriteLine($"  HasBroken = {ItemAlgorithms.HasBroken(fund)}");

        List<BaseItem> copies = ItemAlgorithms.CopyFund(fund);
        Console.WriteLine($"-- ToList: копия фонда из ссылок ({copies.Count} шт.): {string.Join(" ", copies.Select(item => $"«{item.Name}»"))}");

        List<BaseItem> brokenCopies = ItemAlgorithms.CopyBroken(fund);
        Console.WriteLine($"-- Where + ToList: подборка только сломанных ({brokenCopies.Count} шт.): {string.Join(" ", brokenCopies.Select(item => $"«{item.Name}»"))}");

        List<string> powerful = ItemAlgorithms.NamesWithPowerAbove(fund, 5.0);
        Console.WriteLine($"-- Where + Select: названия предметов с силой > 5.0: {string.Join(" ", powerful)}");

        ItemAlgorithms.SortByPower(fund);
        Console.WriteLine("-- List<T>.Sort с лямбдой-компаратором (по силе, при равенстве — по названию):");
        foreach (BaseItem item in fund)
        {
            Console.WriteLine($"  «{item.Name}»: сила {item.Power:F1}");
        }

        // copies и brokenCopies больше не используются: ниже список изменяется
        int removed = ItemAlgorithms.RemoveBroken(fund);
        Console.WriteLine($"-- RemoveAll (аналог remove_if + erase): удалено сломанных {removed}, в фонде осталось {fund.Count}:");
        foreach (BaseItem item in fund)
        {
            Console.WriteLine($"  «{item.Name}»");
        }
    }

    // ЛР 7, пп. 2 и 4. Алгоритмы LINQ и List<T> над журналом выдач.
    private static void DemoRentalAlgorithms()
    {
        PrintHeader("8. Алгоритмы над журналом выдач: Sort, Where/Select, FindAll, ConvertAll, Any, MaxBy, RemoveAll");
        List<Rental> rentals = MakeRentals();

        Console.WriteLine("-- Исходный журнал выдач (List<Rental>):");
        foreach (Rental rental in rentals)
        {
            Console.WriteLine($"  {rental}");
        }

        rentals.Sort((left, right) => left.OverdueDays.CompareTo(right.OverdueDays));
        Console.WriteLine("-- List<T>.Sort по дням просрочки (правило сравнения — лямбда):");
        foreach (Rental rental in rentals)
        {
            Console.WriteLine($"  {rental}");
        }

        List<string> debtorNames = rentals
            .Where(rental => !rental.Returned && rental.OverdueDays > 10)
            .Select(rental => rental.Borrower)
            .ToList();
        Console.WriteLine($"-- Where + Select: должники с просрочкой больше 10 дней: {string.Join(" ", debtorNames)}");

        List<Rental> overdue = rentals.FindAll(rental => rental.OverdueDays > 0 && !rental.Returned);
        Console.WriteLine($"-- FindAll: невозвращённые просроченные выдачи ({overdue.Count} шт.):");
        foreach (Rental rental in overdue)
        {
            Console.WriteLine($"  {rental}");
        }

        List<Rubles> fines = rentals.ConvertAll(rental => RentalRules.FineFor(rental.Category) * rental.OverdueDays);
        Console.WriteLine($"-- ConvertAll: штраф по каждой выдаче: {string.Join(" ", fines)}");
        Console.WriteLine($"  TotalFines(fines) = {RentalRules.TotalFines(System.Runtime.InteropServices.CollectionsMarshal.AsSpan(fines))}");

        bool callNeeded = rentals.Any(rental => rental.OverdueDays > 30);
        Console.WriteLine($"-- Any: есть ли просрочка больше 30 дней: {callNeeded}");

        Rental? mostLate = rentals.MaxBy(rental => rental.OverdueDays);
        if (mostLate is not null)
        {
            Console.WriteLine($"-- MaxBy: самая долгая просрочка — {mostLate}");
        }

        int removed = rentals.RemoveAll(rental => rental.Returned);
        Console.WriteLine($"-- RemoveAll: убраны возвращённые выдачи ({removed}), осталось {rentals.Count}:");
        foreach (Rental rental in rentals)
        {
            Console.WriteLine($"  {rental}");
        }
    }

    // ЛР 7, п. 3. Аналог std::variant: абстрактная запись Payment и switch-выражение.
    private static void DemoVariant()
    {
        PrintHeader("9. Аналог std::variant: оплата штрафа наличными, картой или списанием; switch-выражение");
        List<Payment> payments = new()
        {
            new Cash(new Rubles(120)),
            new Card(new Rubles(400), "4421"),
            new Waiver("сотрудник гильдии"),
        };

        Console.WriteLine("-- PaymentInfo.Describe(payment) — switch-выражение по фактическому типу:");
        foreach (Payment payment in payments)
        {
            Console.WriteLine($"  {PaymentInfo.Describe(payment)}");
        }

        Rubles paid = new(0);
        foreach (Payment payment in payments)
        {
            paid += PaymentInfo.PaidAmount(payment);
        }
        Console.WriteLine($"-- оплачено деньгами: {paid}");
        if (payments[0] is Cash cash)
        {
            Console.WriteLine($"-- payments[0] is Cash cash -> наличные {cash.Amount}");
        }
        Console.WriteLine($"-- payments[0] is Waiver: {payments[0] is Waiver}");
        Console.WriteLine("В C# нет std::visit и проверки полноты вариантов: switch-выражение требует ветку _ (иначе предупреждение компилятора).");
    }

    // ЛР 7, п. 5. Захват переменных в лямбда-функциях.
    private static void DemoCapture()
    {
        PrintHeader("10. Лямбда-функции: захват локальной переменной и неявный захват this");
        List<Rental> rentals = MakeRentals();

        int limit = 10;
        Func<Rental, bool> byReference = rental => rental.OverdueDays > limit;
        limit = 30;

        int count = rentals.Count(byReference);
        Console.WriteLine($"-- После создания лямбды значение limit изменено: 10 -> {limit}");
        Console.WriteLine($"  лямбда rental => rental.OverdueDays > limit видит текущее значение 30: Count = {count}");
        Console.WriteLine("  в C# лямбда захватывает переменную по ссылке (замыкание), копии значения как в C++ [limit] нет:");
        Console.WriteLine($"  после limit = 30 лямбда видит 30 и даёт 1 (Сидорова 40), а не 2, как C++ [limit] с копией 10.");

        var registry = new RentalRegistry(3, rentals);
        Console.WriteLine($"-- неявный захват this в RentalRegistry.CountDebtors(): льготных дней {registry.GraceDays}, должников {registry.CountDebtors()}");
    }

    // ЛР 7, п. 6. Func<int, Rubles> в поле: правило штрафа задаётся лямбдой и заменяется другой лямбдой.
    private static void DemoFunctionField()
    {
        PrintHeader("11. Func<int, Rubles> в поле: правило штрафа задаётся лямбдой и заменяется другой лямбдой");
        var calculator = new FineCalculator(days => new Rubles(10) * days);
        Console.WriteLine("-- Правило «10 руб. за день просрочки» (лямбда в конструкторе):");
        Console.WriteLine($"  FineFor(12) = {calculator.FineFor(12)}");

        calculator.Policy = days => days * 5 <= 100 ? new Rubles(5) * days : new Rubles(100);
        Console.WriteLine("-- После замены Policy: правило «5 руб. в день, но не больше 100 руб.» (другая лямбда):");
        Console.WriteLine($"  FineFor(12) = {calculator.FineFor(12)}");
        Console.WriteLine($"  FineFor(40) = {calculator.FineFor(40)}");
    }

    // ЛР 7, п. 7. Аналог обобщённой лямбды: обобщённые локальная функция и метод.
    private static void DemoGenericLambda()
    {
        PrintHeader("12. Аналог обобщённой лямбды: обобщённые локальная функция и метод");
        List<Rubles> fines = new() { new Rubles(180), new Rubles(50), new Rubles(200) };
        var waitlist = new LinkedList<string>(new[] { "Иванов", "Сидорова", "Козлов" });
        Rubles[] dailyFine = RentalRules.DailyFine;

        // Обобщённая локальная функция: в C# у лямбд нет своих параметров типа, поэтому обобщение выносится в функцию
        void PrintAll<T>(IEnumerable<T> collection)
        {
            foreach (T element in collection)
            {
                Console.Write($"{element}; ");
            }
            Console.WriteLine();
        }

        Console.WriteLine("-- Одна обобщённая функция PrintAll<T>(IEnumerable<T>) для трёх контейнеров:");
        Console.Write("  List<Rubles>: ");
        PrintAll(fines);
        Console.Write("  LinkedList<string>: ");
        PrintAll(waitlist);
        Console.Write("  Rubles[]: ");
        PrintAll(dailyFine);

        Console.WriteLine("-- Обобщённый метод PrintVector<T>(IReadOnlyList<T>) — только списки:");
        Console.Write("  PrintVector(fines): ");
        PrintVector(fines);
    }

    // Обобщённый метод: аналог шаблонной лямбды C++20 []<typename T>(const std::vector<T>&)
    private static void PrintVector<T>(IReadOnlyList<T> values)
    {
        foreach (T value in values)
        {
            Console.Write($"{value}; ");
        }
        Console.WriteLine();
    }
}
