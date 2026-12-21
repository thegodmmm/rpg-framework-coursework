namespace Rpg.Lab04;

/// <summary>
/// Тип сущности: шаблон, из которого создаются экземпляры (персонаж, предмет, локация).
/// Свойства — части типа (композиция): без типа свойство не существует.
/// </summary>
public class EntityType
{
    public const int MaxProperties = 8;

    private readonly string _name;
    private readonly string _kind;
    private readonly List<Property> _properties = new();

    public EntityType(string name, string kind)
    {
        _name = name;
        _kind = kind;
        Console.WriteLine($"EntityType: создан тип «{_name}» ({_kind}).");
    }

    // Глубокая копия: каждое свойство создаётся заново, у копии типа свои экземпляры Property.
    public EntityType(EntityType other)
    {
        ArgumentNullException.ThrowIfNull(other);

        _name = other._name;
        _kind = other._kind;
        foreach (Property property in other._properties)
        {
            _properties.Add(property.Copy());
        }

        Console.WriteLine($"EntityType(копия): тип «{_name}» скопирован глубоко ({_properties.Count} свойств).");
    }

    public string Name => _name;
    public string Kind => _kind;
    public int PropertyCount => _properties.Count;

    // Добавить свойство по описанию; false — если превышен предел свойств или имя уже занято.
    public bool AddProperty(string name, string unit, double defaultValue, double minimum, double maximum)
    {
        if (_properties.Count >= MaxProperties)
        {
            Console.WriteLine($"[Отказ] Тип «{_name}»: достигнут предел {MaxProperties} свойств.");
            return false;
        }

        if (FindProperty(name) is not null)
        {
            Console.WriteLine($"[Отказ] Тип «{_name}»: свойство «{name}» уже добавлено.");
            return false;
        }

        _properties.Add(new Property(name, unit, defaultValue, minimum, maximum));
        return true;
    }

    // Добавить свойство, передав готовое описание: тип создаёт собственную часть-копию.
    public bool AddProperty(Property property)
    {
        ArgumentNullException.ThrowIfNull(property);

        if (_properties.Count >= MaxProperties)
        {
            Console.WriteLine($"[Отказ] Тип «{_name}»: достигнут предел {MaxProperties} свойств.");
            return false;
        }

        if (FindProperty(property.Name) is not null)
        {
            Console.WriteLine($"[Отказ] Тип «{_name}»: свойство «{property.Name}» уже добавлено.");
            return false;
        }

        _properties.Add(property.Copy());
        return true;
    }

    // Создать значение свойства по умолчанию и проверить его диапазон.
    public bool MakeDefaultValue(string name, out double value)
    {
        Property? property = FindProperty(name);
        if (property is null)
        {
            Console.WriteLine($"[Отказ] Тип «{_name}»: свойство «{name}» не найдено.");
            value = 0.0;
            return false;
        }

        value = property.DefaultValue;
        return property.IsInRange(value);
    }

    public override string ToString() => $"Тип «{_name}» ({_kind}), свойств: {PropertyCount}";

    // Поиск только внутри типа: наружу объект Property не отдаётся.
    private Property? FindProperty(string name) => _properties.Find(p => p.Name == name);
}
