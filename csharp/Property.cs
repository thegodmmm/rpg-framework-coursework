namespace Rpg.Lab06;

/// <summary>Свойство типа сущности: именованная величина с единицей измерения и границами.</summary>
public class Property
{
    private readonly string _name;
    private readonly string _unit;
    private readonly double _defaultValue;
    private readonly double _minimum;
    private readonly double _maximum;

    public Property(string name, string unit, double defaultValue, double minimum, double maximum)
    {
        if (string.IsNullOrEmpty(name))
        {
            throw new InvalidItemException("Property: имя свойства не может быть пустым.");
        }

        if (maximum < minimum)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"Свойство «{name}»: максимум {maximum} меньше минимума {minimum}."));
        }

        if (defaultValue < minimum || defaultValue > maximum)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"Свойство «{name}»: значение по умолчанию {defaultValue} вне диапазона [{minimum}, {maximum}]."));
        }

        _name = name;
        _unit = unit;
        _defaultValue = defaultValue;
        _minimum = minimum;
        _maximum = maximum;

        Console.WriteLine(FormattableString.Invariant(
            $"  Property: создано свойство «{_name}» ({_unit}), диапазон [{_minimum}, {_maximum}], по умолчанию {_defaultValue}."));
    }

    // Копия свойства создаётся только внутри EntityType: наружу часть типа не отдаётся.
    private Property(Property other)
    {
        _name = other._name;
        _unit = other._unit;
        _defaultValue = other._defaultValue;
        _minimum = other._minimum;
        _maximum = other._maximum;
    }

    public string Name => _name;
    public string Unit => _unit;
    public double DefaultValue => _defaultValue;
    public double Minimum => _minimum;
    public double Maximum => _maximum;

    // Попадает ли значение в допустимый диапазон [минимум, максимум].
    public bool IsInRange(double value) => value >= _minimum && value <= _maximum;

    internal Property Copy() => new(this);

    public override string ToString() => FormattableString.Invariant(
        $"{_name} ({_unit}): [{_minimum}, {_maximum}], по умолчанию {_defaultValue}");
}
