namespace Rpg.Lab06;

/// <summary>
/// Абстрактная единица предмета: общее состояние (имя, вес, прочность, инвентарный номер, тип)
/// и поведение. Наследники — Weapon, Armor и QuestItem; создать объект BaseItem напрямую нельзя.
/// Реализует IComparable&lt;BaseItem&gt;: стандартный интерфейс упорядочивания по имени.
/// </summary>
public abstract class BaseItem : IComparable<BaseItem>
{
    public const double DefaultWeight = 1.0;
    private const string DefaultName = "предмет";
    private const double DefaultStrengthLimit = 5.0;
    private static int _lastNumber;

    private readonly int _inventoryNumber;
    private readonly string _name;
    private readonly double _weight;
    private readonly double _strengthLimit;
    private double _strength;
    private bool _broken;
    private readonly EntityType _type;

    // protected: конструктор доступен только наследникам
    protected BaseItem(string name, double weight, double strengthLimit, EntityType type)
    {
        if (string.IsNullOrEmpty(name))
        {
            throw new InvalidItemException("BaseItem: имя предмета не может быть пустым.");
        }

        ArgumentNullException.ThrowIfNull(type);

        if (weight < 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"BaseItem «{name}»: вес {weight} не может быть отрицательным."));
        }

        if (strengthLimit <= 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"BaseItem «{name}»: предел прочности {strengthLimit} должен быть больше 0."));
        }

        _inventoryNumber = NextInventoryNumber();
        _name = name;
        _weight = weight;
        _strengthLimit = strengthLimit;
        _strength = strengthLimit;
        _type = type;

        Console.WriteLine(FormattableString.Invariant(
            $"BaseItem: создан предмет «{_name}» (инв. № {_inventoryNumber}, вес {_weight}, прочность {_strength}/{_strengthLimit}, тип «{_type.Name}», цел)."));
    }

    // : this(...) вызывает другой конструктор этого же класса.
    protected BaseItem()
        : this(DefaultName, DefaultWeight, DefaultStrengthLimit, new EntityType("Предмет", "предмет"))
    {
    }

    // Конструктор копирования: глубокая копия, вложенный тип создаётся заново.
    protected BaseItem(BaseItem other)
    {
        ArgumentNullException.ThrowIfNull(other);

        _inventoryNumber = NextInventoryNumber();
        _name = other._name;
        _weight = other._weight;
        _strengthLimit = other._strengthLimit;
        _strength = other._strength;
        _broken = other._broken;
        _type = new EntityType(other._type);

        Console.WriteLine(FormattableString.Invariant(
            $"BaseItem(копия): предмет «{_name}» скопирован глубоко (новый инв. № {_inventoryNumber}, собственный тип «{_type.Name}»)."));
    }

    // Статические члены: счётчик и генератор инвентарных номеров общие для всей иерархии.
    public static int NextInventoryNumber() => ++_lastNumber;
    public static int IssuedNumberCount => _lastNumber;

    public int InventoryNumber => _inventoryNumber;
    public string Name => _name;
    public double Weight => _weight;
    public double Strength => _strength;
    public double StrengthLimit => _strengthLimit;
    public bool IsBroken => _broken;
    public EntityType Type => _type;

    // Невиртуальный метод: наследники скрывают его словом new, поэтому вызов через
    // ссылку BaseItem выбирается при компиляции (раннее связывание).
    public string Category() => "предмет";

    // Изменить тип предмета: у поверхностной копии он общий, у глубокой — собственный;
    // нарушение правил типа (предел, дубликат, диапазон) — исключение.
    public void AddTypeProperty(string name, string unit, double defaultValue, double minimum, double maximum) =>
        _type.AddProperty(name, unit, defaultValue, minimum, maximum);

    // Сила предмета: у оружия — урон, у брони — защита.
    public abstract double Power { get; }

    // Описание предмета; наследник может дополнить или полностью заменить его.
    public virtual string Describe() => FormattableString.Invariant(
        $"{Header()}, вес {_weight:F1}, прочность {_strength:F1}/{_strengthLimit:F1}, {(_broken ? "сломан" : "цел")}");

    // Глубокая копия нужного наследника.
    public abstract BaseItem Clone();

    // Поверхностная копия: MemberwiseClone() копирует поля как есть, вложенный тип остаётся общим.
    public BaseItem ShallowCopy()
    {
        BaseItem copy = (BaseItem)MemberwiseClone();
        Console.WriteLine($"BaseItem(поверхностная копия): предмет «{copy._name}» использует общий тип «{copy._type.Name}».");
        return copy;
    }

    // protected: общая часть описания нужна наследникам, но не внешнему коду.
    protected string Header() => $"«{_name}» [инв. № {_inventoryNumber}, тип «{_type.Name}»]";

    // Аналог friend в C#: internal виден всем классам этой сборки (проекта), но не другим сборкам.
    internal string AuditSummary() => FormattableString.Invariant(
        $"аудит сборки: «{_name}», инв. № {_inventoryNumber}, прочность {_strength:F1}/{_strengthLimit:F1}, тип «{_type.Name}»");

    // Взять предмет: сломанный предмет или нехватка вместимости — исключение.
    // this передаётся другому объекту — инвентарь проверяет именно текущий предмет.
    public void TakeFrom(Inventory inventory)
    {
        ArgumentNullException.ThrowIfNull(inventory);

        if (_broken)
        {
            throw new ItemBrokenException($"BaseItem «{_name}» сломан, его нельзя взять (правило 3).");
        }

        if (!inventory.CanPut(this))
        {
            throw new InventoryOverflowException(FormattableString.Invariant(
                $"BaseItem «{_name}» (вес {_weight}) не помещается в инвентарь (правило 2)."));
        }

        Console.WriteLine(FormattableString.Invariant(
            $"BaseItem: предмет «{_name}» (вес {_weight}) помещается в инвентарь."));
    }

    // Износить предмет на прочность: при исчерпании прочности предмет ломается (правило 5).
    // Сломанный предмет или неположительный износ — исключение.
    public void Wear(double amount)
    {
        if (_broken)
        {
            throw new ItemBrokenException($"BaseItem «{_name}» уже сломан.");
        }

        if (amount <= 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"BaseItem «{_name}»: износ {amount} должен быть больше 0."));
        }

        double oldStrength = _strength;
        _strength -= amount;
        if (_strength <= 0.0)
        {
            _strength = 0.0;
            _broken = true;
            Console.WriteLine(FormattableString.Invariant(
                $"BaseItem: предмет «{_name}» изношен на {amount}, прочность стала 0, предмет перешёл в состояние «сломан» (правило 5)."));
        }
        else
        {
            Console.WriteLine(FormattableString.Invariant(
                $"BaseItem: предмет «{_name}» изношен на {amount}, прочность {oldStrength} -> {_strength}."));
        }
    }

    // Починить предмет: прочность восстанавливается до предела, состояние «сломан» снимается.
    // Попытка починить целый предмет — исключение.
    public void Repair()
    {
        if (!_broken)
        {
            throw new InvalidItemException($"BaseItem «{_name}» не сломан, ремонт не нужен.");
        }

        _broken = false;
        _strength = _strengthLimit;
        Console.WriteLine(FormattableString.Invariant(
            $"BaseItem: предмет «{_name}» отремонтирован, прочность {_strength}/{_strengthLimit}, состояние «цел»."));
    }

    // Стандартный интерфейс IComparable<BaseItem>: упорядочивание по имени.
    // Отрицательное число — этот предмет меньше, 0 — равны, положительное — больше.
    public int CompareTo(BaseItem? other)
    {
        if (other is null)
        {
            return 1;
        }

        return string.Compare(Name, other.Name, StringComparison.CurrentCulture);
    }

    // == и != поверх Equals/GetHashCode из ЛР4: вызывают виртуальный Equals,
    // поэтому для Weapon, Armor и QuestItem сравниваются их собственные поля.
    public static bool operator ==(BaseItem? left, BaseItem? right) => object.Equals(left, right);

    public static bool operator !=(BaseItem? left, BaseItem? right) => !(left == right);

    // Сравнение по содержимому: инвентарный номер не учитывается, наследники добавляют свои поля.
    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is not BaseItem other || GetType() != other.GetType())
        {
            return false;
        }

        return _name == other._name
            && _weight == other._weight
            && _strengthLimit == other._strengthLimit
            && _strength == other._strength
            && _broken == other._broken
            && _type.Name == other._type.Name
            && _type.Kind == other._type.Kind;
    }

    public override int GetHashCode() =>
        HashCode.Combine(GetType(), _name, _weight, _strengthLimit, _strength, _broken, _type.Name, _type.Kind);

    // Строка состояния: «меч (вес 6.0, прочность 5.0/5.0, цел)».
    public override string ToString() => FormattableString.Invariant(
        $"{_name} (вес {_weight:F1}, прочность {_strength:F1}/{_strengthLimit:F1}, {(_broken ? "сломан" : "цел")})");
}
