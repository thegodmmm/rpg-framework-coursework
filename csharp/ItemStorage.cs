namespace Rpg.Lab06;

/// <summary>
/// Обобщённый склад экипируемых предметов. Ограничение where T : IEquippable —
/// аналог std::derived_from&lt;T, IEquippable&gt; в C++.
/// Обычные методы работают через интерфейс IEquippable, а индексатор возвращает точный тип T.
/// </summary>
public class ItemStorage<T> where T : IEquippable
{
    private readonly List<T> _items = new();

    public ItemStorage(string name)
    {
        if (string.IsNullOrEmpty(name))
        {
            throw new InvalidItemException("ItemStorage: имя склада не может быть пустым.");
        }
        Name = name;
        Console.WriteLine($"ItemStorage<{typeof(T).Name}>: создан склад «{Name}».");
    }

    public string Name { get; }
    public int Count => _items.Count;
    public bool IsEmpty => _items.Count == 0;
    public T this[int index] => _items[index];

    public void Add(T item)
    {
        ArgumentNullException.ThrowIfNull(item);
        _items.Add(item);
        Console.WriteLine($"ItemStorage<{typeof(T).Name}>: «{Name}» принял предмет (слот «{item.EquipmentSlot}»), всего {Count}.");
    }

    public int CountEquipped()
    {
        int count = 0;
        foreach (T item in _items)
        {
            if (item.IsEquipped)
            {
                ++count;
            }
        }
        return count;
    }

    public int CountAvailable() => Count - CountEquipped();

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    // Обобщённый метод внутри обобщённого класса: свой параметр U, помимо T.
    // where U : T — принять можно только склад более частного типа.
    public void TakeAll<U>(ItemStorage<U> other) where U : T
    {
        ArgumentNullException.ThrowIfNull(other);
        List<U> released = other.ReleaseAll();
        foreach (U item in released)
        {
            _items.Add(item);
        }
        Console.WriteLine($"ItemStorage<{typeof(T).Name}>: «{Name}» принял {released.Count} предметов из «{other.Name}» (TakeAll<{typeof(U).Name}>).");
    }
}
