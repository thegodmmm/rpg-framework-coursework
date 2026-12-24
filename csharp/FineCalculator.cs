namespace Rpg.Lab07;

/// <summary>
/// Калькулятор штрафа за просрочку: правило расчёта — одна функция «дни -> сумма»,
/// поэтому поведение хранится в свойстве Func&lt;int, Rubles&gt; и задаётся лямбдой.
/// В отличие от объекта поведения ICombatStyle из ЛР5, отдельный класс под каждое правило не нужен.
/// </summary>
public sealed class FineCalculator
{
    private Func<int, Rubles> _policy;

    public FineCalculator(Func<int, Rubles> policy)
    {
        ArgumentNullException.ThrowIfNull(policy);
        _policy = policy;
    }

    // Заменить правило расчёта: старое поведение заменяется новой лямбдой
    public Func<int, Rubles> Policy
    {
        get => _policy;
        set
        {
            ArgumentNullException.ThrowIfNull(value);
            _policy = value;
        }
    }

    // Штраф за указанное число дней просрочки
    public Rubles FineFor(int overdueDays) => _policy(overdueDays);
}
