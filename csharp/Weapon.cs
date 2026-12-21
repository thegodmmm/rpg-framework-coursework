namespace Rpg.Lab04;

/// <summary>
/// Оружие — наследник BaseItem с уроном и типом урона.
/// sealed: от Weapon наследоваться нельзя, продолжение иерархии для него не имеет смысла.
/// </summary>
public sealed class Weapon : BaseItem
{
    private readonly double _damage;
    private readonly string _damageType;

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
        this._damage = damage;
        this._damageType = damageType;

        if (_damage < 0.0)
        {
            Console.WriteLine(FormattableString.Invariant(
                $"[Ошибка] Weapon «{Name}»: урон {_damage} отрицательный, принят 0."));
            _damage = 0.0;
        }

        if (string.IsNullOrEmpty(_damageType))
        {
            Console.WriteLine($"[Ошибка] Weapon «{Name}»: тип урона не задан, принят «рубящий».");
            _damageType = "рубящий";
        }

        Console.WriteLine(FormattableString.Invariant(
            $"Weapon(): создан предмет «{Name}» (урон {_damage}, {_damageType})."));
    }

    // Конструктор копирования: глубокая копия (базовая часть копирует вложенный тип).
    public Weapon(Weapon other)
        : base(other)
    {
        _damage = other._damage;
        _damageType = other._damageType;
        Console.WriteLine(FormattableString.Invariant(
            $"Weapon(копия): создан предмет «{Name}» с уроном {_damage}."));
    }

    public double Damage => _damage;
    public string DamageType => _damageType;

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
