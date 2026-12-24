namespace Rpg.Lab07;

/// <summary>
/// Интерфейс объекта поведения: правило расчёта урона в бою.
/// Реализации — AggressiveStyle, DefensiveStyle, PreciseStyle.
/// </summary>
public interface ICombatStyle
{
    string Name { get; }

    // Преобразовать базовый урон оружия в урон удара по правилу стиля
    double ModifyDamage(double baseDamage);
}

/// <summary>Агрессивный стиль: +25% к базовому урону.</summary>
public sealed class AggressiveStyle : ICombatStyle
{
    public string Name => "агрессивный";

    public double ModifyDamage(double baseDamage) => baseDamage * 1.25;
}

/// <summary>Оборонительный стиль: 75% от базового урона.</summary>
public sealed class DefensiveStyle : ICombatStyle
{
    public string Name => "оборонительный";

    public double ModifyDamage(double baseDamage) => baseDamage * 0.75;
}

/// <summary>Точный стиль: +3 к базовому урону.</summary>
public sealed class PreciseStyle : ICombatStyle
{
    public string Name => "точный";

    public double ModifyDamage(double baseDamage) => baseDamage + 3.0;
}
