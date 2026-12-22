namespace Rpg.Lab04;

/// <summary>
/// Инвентарь персонажа: хранит ссылки на предметы, которые созданы вне инвентаря.
/// Предметы — агрегированные части: инвентарь не создаёт их и не уничтожает.
/// </summary>
public class Inventory
{
    public const int MaxItems = 16;

    private readonly double _capacity;
    private readonly List<BaseItem> _items = new();

    public Inventory(double capacity)
    {
        _capacity = capacity;

        if (_capacity < 0.0)
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Ошибка] Инвентарь: вместимость {_capacity} отрицательная, принята 0."));
            _capacity = 0.0;
        }

        Console.WriteLine(FormattableString.Invariant($"Inventory: создан инвентарь вместимостью {_capacity}."));
    }

    public double Capacity => _capacity;
    public int ItemCount => _items.Count;

    public double TotalWeight
    {
        get
        {
            double total = 0.0;
            foreach (BaseItem item in _items)
            {
                total += item.Weight;
            }

            return total;
        }
    }

    // Проверка правила 2: суммарный вес после добавления не больше вместимости.
    public bool CanPut(BaseItem item) => TotalWeight + item.Weight <= _capacity;

    // Положить предмет: false — если предмет null, уже лежит здесь или не хватает вместимости.
    public bool Put(BaseItem? item)
    {
        if (item is null)
        {
            Console.WriteLine("[Отказ] Инвентарь: нельзя положить пустую ссылку.");
            return false;
        }

        if (_items.Count >= MaxItems)
        {
            Console.WriteLine($"[Отказ] Инвентарь: достигнут предел {MaxItems} предметов.");
            return false;
        }

        if (!CanPut(item))
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Отказ] Инвентарь: суммарный вес {TotalWeight} + {item.Weight} = {TotalWeight + item.Weight} превышает вместимость {_capacity} (правило 2)."));
            return false;
        }

        if (_items.Contains(item))
        {
            Console.WriteLine($"[Отказ] Инвентарь: предмет «{item.Name}» уже лежит здесь.");
            return false;
        }

        _items.Add(item);
        Console.WriteLine(FormattableString.Invariant(
            $"Inventory: предмет «{item.Name}» положен, суммарный вес {TotalWeight} из {_capacity}."));
        return true;
    }

    // Изъять предмет: false — если предмета нет в инвентаре.
    public bool Take(BaseItem? item)
    {
        if (item is null || !_items.Remove(item))
        {
            Console.WriteLine("[Отказ] Инвентарь: предмета в инвентаре нет.");
            return false;
        }

        Console.WriteLine(FormattableString.Invariant(
            $"Inventory: предмет «{item.Name}» изъят, суммарный вес {TotalWeight}."));
        return true;
    }

    // Названия лежащих предметов в виде строки «меч, щит (вес 11.0)».
    public override string ToString()
    {
        if (_items.Count == 0)
        {
            return "пусто";
        }

        string names = string.Join(", ", _items.Select(item => item.Name));
        return FormattableString.Invariant($"{names} (вес {TotalWeight:F1})");
    }
}
