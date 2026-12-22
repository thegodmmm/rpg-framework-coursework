namespace Rpg.Lab05;

/// <summary>
/// Боец: хранит оружие и объект поведения — стиль боя (ICombatStyle).
/// Стиль задаётся при создании (статическое конфигурирование) и может быть заменён
/// методом SetStyle() во время работы программы (динамическое конфигурирование).
/// </summary>
public sealed class Fighter
{
    private readonly string _name;
    private readonly BaseItem _weapon;
    private ICombatStyle _style;

    public Fighter(string name, BaseItem weapon, ICombatStyle style)
    {
        if (string.IsNullOrEmpty(name))
        {
            throw new InvalidItemException("Fighter: имя бойца не может быть пустым.");
        }

        ArgumentNullException.ThrowIfNull(weapon);
        ArgumentNullException.ThrowIfNull(style);

        _name = name;
        _weapon = weapon;
        _style = style;

        Console.WriteLine($"Fighter: создан боец «{_name}» со стилем «{_style.Name}» (статическое конфигурирование).");
    }

    public string Name => _name;

    public string StyleName => _style.Name;

    // Динамическое конфигурирование: заменить объект поведения
    public void SetStyle(ICombatStyle style)
    {
        ArgumentNullException.ThrowIfNull(style);

        Console.WriteLine($"Fighter: боец «{_name}» меняет стиль «{_style.Name}» -> «{style.Name}» (динамическое конфигурирование).");
        _style = style;
    }

    // Удар оружием с учётом текущего стиля; возвращает нанесённый урон
    public double Attack()
    {
        double baseDamage = _weapon.Power;
        double damage = _style.ModifyDamage(baseDamage);
        Console.WriteLine(FormattableString.Invariant(
            $"Fighter: боец «{_name}» (стиль «{_style.Name}») атакует «{_weapon.Name}»: базовый урон {baseDamage:F1} -> {damage:F1}."));
        return damage;
    }
}
