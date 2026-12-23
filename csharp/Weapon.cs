namespace Rpg.Lab06;

/// <summary>
/// Оружие — наследник BaseItem с уроном и типом урона.
/// Множественное наследование в C#: один базовый класс BaseItem и интерфейс IEquippable.
/// sealed: от Weapon наследоваться нельзя, продолжение иерархии для него не имеет смысла.
/// </summary>
public sealed class Weapon : BaseItem, IEquippable
{
    private readonly double _damage;
    private readonly string _damageType;
    private bool _equipped;
    private string _owner = string.Empty;

    public Weapon()
        : base()
    {
        _damage = 5.0;
        _damageType = "рубящий";
        Console.WriteLine(FormattableString.Invariant(
            $"Weapon(): создан предмет по умолчанию «{Name}» (урон {_damage}, {_damageType})."));
    }

    public Weapon(string name, double weight, double strengthLimit, EntityType type, double damage, string damageType)
        : base(name, weight, strengthLimit, type)
    {
        if (damage < 0.0)
        {
            throw new InvalidItemException(FormattableString.Invariant(
                $"Weapon «{Name}»: урон {damage} не может быть отрицательным."));
        }

        if (string.IsNullOrEmpty(damageType))
        {
            throw new InvalidItemException($"Weapon «{Name}»: тип урона не может быть пустым.");
        }

        _damage = damage;
        _damageType = damageType;
        Console.WriteLine(FormattableString.Invariant(
            $"Weapon(): создан предмет «{Name}» (урон {_damage}, {_damageType})."));
    }

    // Конструктор копирования: глубокая копия (базовая часть копирует вложенный тип).
    public Weapon(Weapon other)
        : base(other)
    {
        _damage = other._damage;
        _damageType = other._damageType;
        _equipped = other._equipped;
        _owner = other._owner;
        Console.WriteLine(FormattableString.Invariant(
            $"Weapon(копия): создан предмет «{Name}» с уроном {_damage}."));
    }

    public double Damage => _damage;
    public string DamageType => _damageType;

    // Невиртуальный метод: скрывает BaseItem.Category() — раннее связывание (new)
    public new string Category() => "оружие";

    // Контракт IEquippable
    public string EquipmentSlot => "правая рука";
    public bool IsEquipped => _equipped;

    public void Equip(string owner)
    {
        if (IsBroken)
        {
            throw new ItemBrokenException($"Weapon «{Name}»: сломанный предмет нельзя экипировать.");
        }

        if (_equipped)
        {
            throw new EquipmentException($"Weapon «{Name}»: уже экипирован на {_owner}.");
        }

        if (string.IsNullOrEmpty(owner))
        {
            throw new InvalidItemException($"Weapon «{Name}»: не указан владелец.");
        }

        _equipped = true;
        _owner = owner;
        Console.WriteLine($"Weapon: «{Name}» экипирован на {_owner} (слот «правая рука»).");
    }

    public void Unequip()
    {
        if (!_equipped)
        {
            throw new EquipmentException($"Weapon «{Name}»: предмет не экипирован.");
        }

        Console.WriteLine($"Weapon: «{Name}» снят с {_owner}.");
        _equipped = false;
        _owner = string.Empty;
    }

    public override double Power => _damage;

    // Переопределение с вызовом метода базового класса.
    public override string Describe() => FormattableString.Invariant(
        $"{base.Describe()}, урон {_damage:F1} ({_damageType})");

    public override BaseItem Clone() => new Weapon(this);

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is not Weapon other)
        {
            return false;
        }

        return base.Equals(other) && _damage == other._damage && _damageType == other._damageType;
    }

    public override int GetHashCode() => HashCode.Combine(base.GetHashCode(), _damage, _damageType);

    public override string ToString() => Describe();
}
