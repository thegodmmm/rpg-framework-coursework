namespace Rpg.Lab07;

/// <summary>
/// Броня — наследник BaseItem с защитой и слотом экипировки.
/// Множественное наследование в C#: один базовый класс BaseItem и интерфейс IEquippable.
/// </summary>
public class Armor : BaseItem, IEquippable
{
    private readonly double _defense;
    private readonly string _slot;
    private bool _equipped;
    private string _owner = string.Empty;

    public Armor()
        : base("броня", 8.0, 10.0, new EntityType("Броня", "предмет"))
    {
        _defense = 3.0;
        _slot = "корпус";
        Console.WriteLine(FormattableString.Invariant(
            $"Armor(): создана броня по умолчанию «{Name}» (защита {_defense}, слот «{_slot}»)."));
    }

    public Armor(string name, double weight, double strengthLimit, EntityType type, double defense, string slot)
        : base(name, weight, strengthLimit, type)
    {
        if (defense < 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"Armor «{Name}»: защита {defense} не может быть отрицательной."));
        }

        if (string.IsNullOrEmpty(slot))
        {
            throw new InvalidItemException($"Armor «{Name}»: слот экипировки не может быть пустым.");
        }

        _defense = defense;
        _slot = slot;
        Console.WriteLine(FormattableString.Invariant(
            $"Armor(): создана броня «{Name}» (защита {_defense}, слот «{_slot}»)."));
    }

    // Конструктор копирования: глубокая копия (базовая часть копирует вложенный тип).
    public Armor(Armor other)
        : base(other)
    {
        _defense = other._defense;
        _slot = other._slot;
        _equipped = other._equipped;
        _owner = other._owner;
        Console.WriteLine(FormattableString.Invariant(
            $"Armor(копия): создана броня «{Name}» с защитой {_defense}."));
    }

    public double Defense => _defense;
    public string Slot => _slot;

    // Невиртуальный метод: скрывает BaseItem.Category() — раннее связывание (new)
    public new string Category() => "броня";

    // Контракт IEquippable
    public string EquipmentSlot => _slot;
    public bool IsEquipped => _equipped;

    public void Equip(string owner)
    {
        if (IsBroken)
        {
            throw new ItemBrokenException($"Armor «{Name}»: сломанную броню нельзя экипировать.");
        }

        if (_equipped)
        {
            throw new EquipmentException($"Armor «{Name}»: уже экипирована на {_owner}.");
        }

        if (string.IsNullOrEmpty(owner))
        {
            throw new InvalidItemException($"Armor «{Name}»: не указан владелец.");
        }

        _equipped = true;
        _owner = owner;
        Console.WriteLine($"Armor: «{Name}» экипирована на {_owner} (слот «{_slot}»).");
    }

    public void Unequip()
    {
        if (!_equipped)
        {
            throw new EquipmentException($"Armor «{Name}»: предмет не экипирован.");
        }

        Console.WriteLine($"Armor: «{Name}» снята с {_owner}.");
        _equipped = false;
        _owner = string.Empty;
    }

    // sealed override: дальнейшее переопределение силы брони запрещено.
    public sealed override double Power => _defense;

    // Переопределение без вызова base.Describe(): используется protected-метод Header().
    public override string Describe() => FormattableString.Invariant(
        $"Броня {Header()}, защита {_defense:F1}, слот «{_slot}», вес {Weight:F1}, прочность {Strength:F1}/{StrengthLimit:F1}, {(IsBroken ? "сломана" : "цела")}");

    public override BaseItem Clone() => new Armor(this);

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is not Armor other)
        {
            return false;
        }

        return base.Equals(other) && _defense == other._defense && _slot == other._slot;
    }

    public override int GetHashCode() => HashCode.Combine(base.GetHashCode(), _defense, _slot);

    public override string ToString() => Describe();
}
