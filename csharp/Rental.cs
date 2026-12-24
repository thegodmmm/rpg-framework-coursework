namespace Rpg.Lab07;

/// <summary>Категория предмета проката: от неё зависит дневной штраф за просрочку.</summary>
public enum ItemCategory
{
    Weapon,
    Armor,
    QuestItem,
}

/// <summary>
/// Выдача предмета из фонда гильдии напрокат: кто взял, что взял,
/// сколько дней просрочил и вернул ли предмет.
/// </summary>
public sealed record Rental(string Borrower, string ItemName, ItemCategory Category, int OverdueDays, bool Returned)
{
    public override string ToString() => FormattableString.Invariant(
        $"{Borrower} — «{ItemName}», просрочка {OverdueDays} дн., {(Returned ? "возвращён" : "не возвращён")}");
}

/// <summary>
/// Тарифы штрафа за просрочку и аналог std::span: функция TotalFines принимает
/// ReadOnlySpan&lt;Rubles&gt; — массив, его часть или другой непрерывный диапазон без копирования.
/// </summary>
public static class RentalRules
{
    // Три категории предметов — ровно три тарифа: аналог std::array<Rubles, 3> — массив T[]
    public static Rubles[] DailyFine { get; } = { new Rubles(15), new Rubles(10), new Rubles(5) };

    // Сумма штрафа за одни сутки просрочки по категории предмета
    public static Rubles FineFor(ItemCategory category) => DailyFine[(int)category];

    // Сумма всех штрафов: ReadOnlySpan<T> — «окно» на подряд лежащие суммы
    public static Rubles TotalFines(ReadOnlySpan<Rubles> amounts)
    {
        Rubles total = default;
        foreach (Rubles amount in amounts)
        {
            total += amount;
        }

        return total;
    }
}
