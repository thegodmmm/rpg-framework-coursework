namespace Rpg.Lab05;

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
        if (string.IsNullOrEmpty(name))
        {
            throw new InvalidItemException("EntityType: имя типа не может быть пустым.");
        }

        if (string.IsNullOrEmpty(kind))
        {
            throw new InvalidItemException($"EntityType «{name}»: вид типа не может быть пустым.");
        }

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

    // Добавить свойство по описанию; нарушение правила (предел, дубликат, диапазон) — исключение.
    public void AddProperty(string name, string unit, double defaultValue, double minimum, double maximum)
    {
        if (_properties.Count >= MaxProperties)
        {
            throw new InvalidItemException($"Тип «{_name}»: достигнут предел {MaxProperties} свойств.");
        }

        if (FindProperty(name) is not null)
        {
            throw new InvalidItemException($"Тип «{_name}»: свойство «{name}» уже добавлено.");
        }

        // Property проверяет имя, границы и значение по умолчанию; при ошибке список не меняется.
        _properties.Add(new Property(name, unit, defaultValue, minimum, maximum));
    }

    // Добавить свойство, передав готовое описание: тип создаёт собственную часть-копию.
    public void AddProperty(Property property)
    {
        ArgumentNullException.ThrowIfNull(property);

        if (_properties.Count >= MaxProperties)
        {
            throw new InvalidItemException($"Тип «{_name}»: достигнут предел {MaxProperties} свойств.");
        }

        if (FindProperty(property.Name) is not null)
        {
            throw new InvalidItemException($"Тип «{_name}»: свойство «{property.Name}» уже добавлено.");
        }

        _properties.Add(property.Copy());
    }

    // Значение свойства по умолчанию; если свойства нет — исключение.
    public double MakeDefaultValue(string name)
    {
        Property? property = FindProperty(name);
        if (property is null)
        {
            throw new InvalidItemException($"Тип «{_name}»: свойство «{name}» не найдено.");
        }

        return property.DefaultValue;
    }

    public override string ToString() => $"Тип «{_name}» ({_kind}), свойств: {PropertyCount}";

    // Поиск только внутри типа: наружу объект Property не отдаётся.
    private Property? FindProperty(string name) => _properties.Find(p => p.Name == name);
}
