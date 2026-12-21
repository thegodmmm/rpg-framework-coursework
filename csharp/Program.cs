using System.Runtime.CompilerServices;
using System.Text;

namespace Rpg.Lab03;

internal static class Program
{
    private static void PrintHeader(string text) => Console.WriteLine($"\n=== {text} ===");

    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;

        DemoComposition();
        DemoAggregationLifetime();
        DemoRules();
        DemoReferencesAndCopies();
        DemoResourceRelease();
        DemoGarbageCollector();
    }

    // Композиция: свойства — части типа, тип создаёт их сам и наружу не отдаёт.
    private static void DemoComposition()
    {
        PrintHeader("Композиция: тип и его свойства");
        {
            var character = new EntityType("Персонаж", "персонаж");
            character.AddProperty("здоровье", "ед.", 100.0, 0.0, 100.0);
            character.AddProperty("сила", "ед.", 10.0, 0.0, 30.0);
            Console.WriteLine($"Свойств у типа: {character.PropertyCount}");
            if (character.MakeDefaultValue("здоровье", out double health))
            {
                Console.WriteLine(FormattableString.Invariant($"Здоровье по умолчанию: {health}"));
            }

            Console.WriteLine($"Тип: {character}");
        }

        Console.WriteLine("После блока ссылок на тип нет, но объект ещё не уничтожен: это сделает сборщик мусора позже.");
    }

    // Агрегация: предмет создан снаружи; исчезновение ссылки на инвентарь не уничтожает предмет.
    private static void DemoAggregationLifetime()
    {
        PrintHeader("Агрегация: время жизни предмета и инвентаря");
        var sword = new Item("меч", 6.0, 5.0);
        {
            var bag = new Inventory(10.0);
            bag.Put(sword);
            Console.WriteLine($"Инвентарь: {bag}");
            Console.WriteLine("-- выход из вложенного блока: ссылка на инвентарь исчезает, предмет остаётся");
        }

        Console.WriteLine($"После блока инвентаря предмет жив: {sword}");
        sword.Wear(2.0);
        Console.WriteLine($"После блока предмет жив и работает: {sword}");
    }

    // Проверка правил предметной области: корректное действие, затем нарушение правила и отказ.
    private static void DemoRules()
    {
        PrintHeader("Проверка правил: корректное действие, затем нарушение правила и отказ");
        var bag = new Inventory(10.0);
        var sword = new Item("меч", 10.0, 5.0);
        var shield = new Item("щит", 5.0, 8.0);

        Console.WriteLine("-- правило 2 (вместимость 10.0), корректное действие: меч весом 10.0 помещается в пустой инвентарь:");
        if (sword.TakeFrom(bag))
        {
            bag.Put(sword);
        }

        Console.WriteLine($"Инвентарь: {bag}");

        Console.WriteLine("-- правило 2, нарушение: щит весом 5.0 не помещается к мечу:");
        if (shield.TakeFrom(bag))
        {
            bag.Put(shield);
        }

        Console.WriteLine($"Инвентарь после отказа: {bag}");

        Console.WriteLine("-- правило 5: меч изношен на 5.0 и перешёл в состояние «сломан»:");
        sword.Wear(5.0);
        Console.WriteLine($"Состояние меча: {sword}");

        Console.WriteLine("-- правило 3: сломанный меч нельзя взять:");
        if (sword.TakeFrom(bag))
        {
            bag.Put(sword);
        }

        Console.WriteLine($"Инвентарь после отказа: {bag} (сломанный меч в инвентарь не попал)");

        Console.WriteLine("-- ремонт: правило 3 перестаёт срабатывать, меч снова можно взять:");
        bag.Take(sword);
        sword.Repair();
        Console.WriteLine($"Состояние меча: {sword}");
        if (sword.TakeFrom(bag))
        {
            bag.Put(sword);
        }

        Console.WriteLine($"Инвентарь: {bag}");
    }

    // Ссылки и копии: переменная класса хранит ссылку на объект, а переменная структуры — значение.
    private static void DemoReferencesAndCopies()
    {
        PrintHeader("Ссылки и копии: класс и структура");
        var sword = new Item("меч", 6.0, 5.0);
        Item alias = sword; // вторая ссылка на тот же объект
        alias.Wear(2.0);
        Console.WriteLine($"После изменения через alias: {sword}");
        Console.WriteLine($"sword и alias — один объект: {ReferenceEquals(sword, alias)}");

        var original = new Durability { Current = 5.0, Limit = 5.0 };
        Durability copy = original; // копия значения, а не ссылка
        copy.Current -= 2.0;
        Console.WriteLine($"Структура: original = {original}, copy = {copy} — изменилась только копия");
    }

    // Освобождение ресурса без деструктора: IDisposable и using.
    private static void DemoResourceRelease()
    {
        PrintHeader("Освобождение ресурса: IDisposable и using");
        using (var log = new InventoryLog("Журнал инвентаря"))
        {
            var bag = new Inventory(10.0);
            var sword = new Item("меч", 6.0, 5.0);
            if (sword.TakeFrom(bag))
            {
                bag.Put(sword);
            }

            log.Write($"в инвентаре: {bag}");
            log.Write("выходим из блока using — дальше Dispose()");
        }

        Console.WriteLine("После блока using: журнал закрыт, предмет «меч» жив (его уберёт только сборщик мусора).");
    }

    // Сборщик мусора: объект без ссылок уничтожается не при выходе из блока, а после сборки.
    private static void DemoGarbageCollector()
    {
        PrintHeader("Сборщик мусора: WeakReference и GC.Collect");
        WeakReference<Item> watcher = CreateTemporaryItem();
        Console.WriteLine($"После выхода из метода объект ещё жив: {IsAlive(watcher)}");
        GC.Collect();
        GC.WaitForPendingFinalizers();
        Console.WriteLine($"После GC.Collect объект жив: {IsAlive(watcher)}");
    }

    // Объект создаётся в отдельном невстраиваемом методе, чтобы локальная переменная не удерживала его.
    [MethodImpl(MethodImplOptions.NoInlining)]
    private static WeakReference<Item> CreateTemporaryItem()
    {
        var temp = new Item("списанный предмет", 1.0, 5.0);
        return new WeakReference<Item>(temp);
    }

    // Проверка вынесена в отдельный метод: сильная ссылка из out-параметра не должна оставаться в кадре вызывающего.
    [MethodImpl(MethodImplOptions.NoInlining)]
    private static bool IsAlive(WeakReference<Item> watcher) => watcher.TryGetTarget(out _);
}
