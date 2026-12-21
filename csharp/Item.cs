namespace Rpg.Lab03;

/// <summary>
/// Предмет — экземпляр сущности вида «Предмет» (меч, щит, сундук).
/// Существует сам по себе: создаётся вне инвентаря и им же не уничтожается.
/// </summary>
public class Item
{
    public const double DefaultWeight = 1.0;
    private const string DefaultName = "предмет";
    private const double DefaultStrengthLimit = 5.0;

    private readonly string _name;
    private readonly double _weight;
    private readonly double _strengthLimit;
    private double _strength;
    private bool _broken;

    public Item(string name, double weight, double strengthLimit)
    {
        _name = name;
        _weight = weight;
        _strengthLimit = strengthLimit;
        _strength = strengthLimit;

        if (_weight < 0.0)
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Ошибка] Предмет «{_name}»: вес {_weight} отрицательный, принят 0."));
            _weight = 0.0;
        }

        if (_strengthLimit <= 0.0)
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Ошибка] Предмет «{_name}»: предел прочности {_strengthLimit} должен быть больше 0, принят {DefaultStrengthLimit}."));
            _strengthLimit = DefaultStrengthLimit;
            _strength = DefaultStrengthLimit;
        }

        Console.WriteLine(FormattableString.Invariant(
            $"Item: создан предмет «{_name}» (вес {_weight}, прочность {_strength}/{_strengthLimit}, цел)."));
    }

    public Item()
        : this(DefaultName, DefaultWeight, DefaultStrengthLimit)
    {
    }

    public string Name => _name;
    public double Weight => _weight;
    public double Strength => _strength;
    public double StrengthLimit => _strengthLimit;
    public bool IsBroken => _broken;

    // Взять предмет: предмет должен быть цел и помещаться в инвентарь персонажа.
    public bool TakeFrom(Inventory inventory)
    {
        ArgumentNullException.ThrowIfNull(inventory);

        if (_broken)
        {
            Console.WriteLine($"[Отказ] Предмет «{_name}» сломан, его нельзя взять (правило 3).");
            return false;
        }

        if (inventory.CanPut(this))
        {
            Console.WriteLine(FormattableString.Invariant(
                $"Item: предмет «{_name}» (вес {_weight}) помещается в инвентарь."));
            return true;
        }

        Console.WriteLine(FormattableString.Invariant(
            $"[Отказ] Предмет «{_name}» (вес {_weight}) не помещается в инвентарь (правило 2)."));
        return false;
    }

    // Износить предмет на прочность: при исчерпании прочности предмет ломается (правило 5).
    public bool Wear(double amount)
    {
        if (_broken)
        {
            Console.WriteLine($"[Отказ] Предмет «{_name}» уже сломан.");
            return false;
        }

        if (amount <= 0.0)
        {
            Console.WriteLine($"[Отказ] Предмет «{_name}»: износ должен быть больше 0.");
            return false;
        }

        double oldStrength = _strength;
        _strength -= amount;
        if (_strength <= 0.0)
        {
            _strength = 0.0;
            _broken = true;
            Console.WriteLine(FormattableString.Invariant(
                $"Item: предмет «{_name}» изношен на {amount}, прочность стала 0, предмет перешёл в состояние «сломан» (правило 5)."));
        }
        else
        {
            Console.WriteLine(FormattableString.Invariant(
                $"Item: предмет «{_name}» изношен на {amount}, прочность {oldStrength} -> {_strength}."));
        }

        return true;
    }

    // Починить предмет: прочность восстанавливается до предела, состояние «сломан» снимается.
    public bool Repair()
    {
        if (!_broken)
        {
            Console.WriteLine($"[Отказ] Предмет «{_name}» не сломан, ремонт не нужен.");
            return false;
        }

        _broken = false;
        _strength = _strengthLimit;
        Console.WriteLine(FormattableString.Invariant(
            $"Item: предмет «{_name}» отремонтирован, прочность {_strength}/{_strengthLimit}, состояние «цел»."));
        return true;
    }

    // Строка состояния: «меч (вес 6.0, прочность 5.0/5.0, цел)».
    public override string ToString() => FormattableString.Invariant(
        $"{_name} (вес {_weight:F1}, прочность {_strength:F1}/{_strengthLimit:F1}, {(_broken ? "сломан" : "цел")})");
}
