namespace Rpg.Lab07;

/// <summary>
/// Алгоритмы LINQ и методов List&lt;T&gt; над фондом предметов: аналоги алгоритмов STL из части 1.
/// Фонд — List&lt;BaseItem&gt;: ссылки на объекты базового и производных классов (Weapon, Armor, QuestItem).
/// </summary>
public static class ItemAlgorithms
{
    // Самый лёгкий предмет фонда (аналог min_element); null — фонд пуст
    public static BaseItem? LightestItem(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.MinBy(item => item.Weight);
    }

    // Самый тяжёлый предмет фонда (аналог max_element); null — фонд пуст
    public static BaseItem? HeaviestItem(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.MaxBy(item => item.Weight);
    }

    // Первый сломанный предмет (аналог find_if); null — таких нет
    public static BaseItem? FindFirstBroken(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.FirstOrDefault(item => item.IsBroken);
    }

    // Есть ли в фонде сломанный предмет (аналог any_of)
    public static bool HasBroken(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.Any(item => item.IsBroken);
    }

    // Копия списка ссылок без копирования предметов (аналог std::ranges::copy)
    public static List<BaseItem> CopyFund(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.ToList();
    }

    // Подборка только сломанных предметов (аналог copy_if: Where + ToList)
    public static List<BaseItem> CopyBroken(IReadOnlyList<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.Where(item => item.IsBroken).ToList();
    }

    // Названия предметов с силой больше порога (ленивые Where и Select, затем ToList)
    public static List<string> NamesWithPowerAbove(IReadOnlyList<BaseItem> items, double minPower)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.Where(item => item.Power > minPower).Select(item => item.Name).ToList();
    }

    // Упорядочить фонд по силе, при равной силе — по названию (аналог sort с компаратором)
    public static void SortByPower(List<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        items.Sort((left, right) =>
        {
            int byPower = left.Power.CompareTo(right.Power);
            return byPower != 0 ? byPower : string.Compare(left.Name, right.Name, StringComparison.CurrentCulture);
        });
    }

    // Удалить сломанные предметы из фонда (аналог erase_if); возвращает число удалённых
    public static int RemoveBroken(List<BaseItem> items)
    {
        ArgumentNullException.ThrowIfNull(items);
        return items.RemoveAll(item => item.IsBroken);
    }
}
