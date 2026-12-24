namespace Rpg.Lab07;

/// <summary>
/// Квестовый предмет: наследник BaseItem, который нельзя экипировать
/// (не реализует IEquippable). sealed: продолжение иерархии не предполагается.
/// </summary>
public sealed class QuestItem : BaseItem
{
    private readonly string _purpose;

    public QuestItem(string name, double weight, double strengthLimit, EntityType type, string purpose)
        : base(name, weight, strengthLimit, type)
    {
        if (string.IsNullOrEmpty(purpose))
        {
            throw new InvalidItemException($"QuestItem «{Name}»: назначение не может быть пустым.");
        }

        _purpose = purpose;
        Console.WriteLine($"QuestItem(): создан квестовый предмет «{Name}» (назначение «{_purpose}»).");
    }

    public QuestItem(QuestItem other)
        : base(other)
    {
        ArgumentNullException.ThrowIfNull(other);

        _purpose = other._purpose;
        Console.WriteLine($"QuestItem(копия): создан квестовый предмет «{Name}».");
    }

    public string Purpose => _purpose;

    // Невиртуальный метод: скрывает BaseItem.Category() — раннее связывание (new)
    public new string Category() => "квестовый предмет";

    public override double Power => 0.0;

    public override string Describe() => FormattableString.Invariant(
        $"Квестовый предмет {Header()}, назначение «{_purpose}», вес {Weight:F1}, прочность {Strength:F1}/{StrengthLimit:F1}, {(IsBroken ? "сломан" : "цел")}");

    public override BaseItem Clone() => new QuestItem(this);

    public override bool Equals(object? obj)
    {
        if (ReferenceEquals(this, obj))
        {
            return true;
        }

        if (obj is not QuestItem other)
        {
            return false;
        }

        return base.Equals(other) && _purpose == other._purpose;
    }

    public override int GetHashCode() => HashCode.Combine(base.GetHashCode(), _purpose);

    public override string ToString() => Describe();
}
