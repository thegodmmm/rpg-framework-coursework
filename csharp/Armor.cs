namespace Rpg.Lab04;

/// <summary>
/// Броня — наследник BaseItem с защитой и слотом экипировки.
/// </summary>
public class Armor : BaseItem
{
    private readonly double _defense;
    private readonly string _slot;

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
        this._defense = defense;
        this._slot = slot;

        if (_defense < 0.0)
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Ошибка] Armor «{Name}»: защита {_defense} отрицательная, принята 0."));
            _defense = 0.0;
        }

        if (string.IsNullOrEmpty(_slot))
        {
            Console.WriteLine($"[Ошибка] Armor «{Name}»: слот не задан, принят «корпус».");
            _slot = "корпус";
        }

        Console.WriteLine(FormattableString.Invariant(
            $"Armor(): создана броня «{Name}» (защита {_defense}, слот «{_slot}»)."));
    }

    // Конструктор копирования: глубокая копия (базовая часть копирует вложенный тип).
    public Armor(Armor other)
        : base(other)
    {
        _defense = other._defense;
        _slot = other._slot;
        Console.WriteLine(FormattableString.Invariant(
            $"Armor(копия): создана броня «{Name}» с защитой {_defense}."));
    }

    public double Defense => _defense;
    public string Slot => _slot;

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
