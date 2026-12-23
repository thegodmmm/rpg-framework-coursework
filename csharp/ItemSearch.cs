namespace Rpg.Lab06;

/// <summary>
/// Перегруженные методы поиска предмета в списке: по названию и по инвентарному номеру.
/// Версии различаются типом второго параметра; тип результата в выборе не участвует.
/// </summary>
public static class ItemSearch
{
    // Найти предмет по названию.
    public static BaseItem? Find(IReadOnlyList<BaseItem> items, string name)
    {
        ArgumentNullException.ThrowIfNull(items);
        foreach (BaseItem item in items)
        {
            if (item.Name == name)
            {
                return item;
            }
        }
        return null;
    }

    // Найти предмет по инвентарному номеру.
    public static BaseItem? Find(IReadOnlyList<BaseItem> items, int inventoryNumber)
    {
        ArgumentNullException.ThrowIfNull(items);
        foreach (BaseItem item in items)
        {
            if (item.InventoryNumber == inventoryNumber)
            {
                return item;
            }
        }
        return null;
    }
}
