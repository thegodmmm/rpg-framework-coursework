namespace Rpg.Lab07;

/// <summary>
/// Аналог дружественного доступа в C#: internal открывает члены BaseItem всем классам
/// этой сборки (проекта), но не другим сборкам. В отличие от C++ friend, доступ получает
/// не одна выбранная функция, а вся сборка.
/// </summary>
internal static class WarehouseAudit
{
    public static string Inspect(BaseItem item)
    {
        ArgumentNullException.ThrowIfNull(item);
        return item.AuditSummary();
    }
}
