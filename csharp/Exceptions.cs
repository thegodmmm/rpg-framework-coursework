namespace Rpg.Lab07;

/// <summary>
/// Нарушение правил предметной области при создании или изменении объекта:
/// неверные аргументы, границы, дубликаты, лимиты.
/// </summary>
public class InvalidItemException : Exception
{
    public InvalidItemException(string message)
        : base(message)
    {
    }
}

/// <summary>Попытка использовать или экипировать сломанный предмет.</summary>
public class ItemBrokenException : Exception
{
    public ItemBrokenException(string message)
        : base(message)
    {
    }
}

/// <summary>Нарушение правил экипировки: предмет уже надет или ещё не надет.</summary>
public class EquipmentException : Exception
{
    public EquipmentException(string message)
        : base(message)
    {
    }
}

/// <summary>Нарушение правил инвентаря: предмет уже лежит или его нет в инвентаре.</summary>
public class InventoryException : Exception
{
    public InventoryException(string message)
        : base(message)
    {
    }
}

/// <summary>Частный случай InventoryException: превышена вместимость или предел числа предметов.</summary>
public sealed class InventoryOverflowException : InventoryException
{
    public InventoryOverflowException(string message)
        : base(message)
    {
    }
}
