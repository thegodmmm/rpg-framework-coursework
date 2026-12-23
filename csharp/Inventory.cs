namespace Rpg.Lab06;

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
        if (capacity < 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"Инвентарь: вместимость {capacity} не может быть отрицательной."));
        }

        _capacity = capacity;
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

    // Положить предмет; пустая ссылка, дубликат, предел или нехватка вместимости — исключение.
    public void Put(BaseItem? item)
    {
        if (item is null)
        {
            throw new InvalidItemException("Инвентарь: нельзя положить пустую ссылку.");
        }

        if (_items.Contains(item))
        {
            throw new InventoryException($"Инвентарь: предмет «{item.Name}» уже лежит здесь.");
        }

        if (_items.Count >= MaxItems)
        {
            throw new InventoryOverflowException($"Инвентарь: достигнут предел {MaxItems} предметов.");
        }

        if (!CanPut(item))
        {
            throw new InventoryOverflowException(FormattableString.Invariant(
                $"Инвентарь: суммарный вес {TotalWeight} + {item.Weight} = {TotalWeight + item.Weight} превышает вместимость {_capacity} (правило 2)."));
        }

        _items.Add(item);
        Console.WriteLine(FormattableString.Invariant(
            $"Inventory: предмет «{item.Name}» положен, суммарный вес {TotalWeight} из {_capacity}."));
    }

    // Изъять предмет; если предмета нет в инвентаре — исключение.
    public void Take(BaseItem? item)
    {
        if (item is null || !_items.Remove(item))
        {
            throw new InventoryException("Инвентарь: предмета в инвентаре нет.");
        }

        Console.WriteLine(FormattableString.Invariant(
            $"Inventory: предмет «{item.Name}» изъят, суммарный вес {TotalWeight}."));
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
