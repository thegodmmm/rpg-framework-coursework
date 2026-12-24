namespace Rpg.Lab07;

/// <summary>
/// Интерфейс-контракт «предмет можно экипировать»: без состояния и реализации.
/// Контракт реализуют Weapon и Armor; QuestItem его не реализует.
/// </summary>
public interface IEquippable
{
    // Слот, в который надевается предмет
    string EquipmentSlot { get; }

    // Надет ли предмет сейчас
    bool IsEquipped { get; }

    // Надеть предмет на персонажа-владельца
    void Equip(string owner);

    // Снять предмет
    void Unequip();
}

/// <summary>
/// Код, который работает через интерфейс IEquippable и не знает конкретных классов предметов.
/// </summary>
public static class Equipment
{
    public static void EquipItem(IEquippable item, string owner)
    {
        ArgumentNullException.ThrowIfNull(item);

        if (string.IsNullOrEmpty(owner))
        {
            throw new InvalidItemException("EquipItem: не указан владелец предмета.");
        }

        item.Equip(owner);
        Console.WriteLine($"EquipItem (через IEquippable): слот «{item.EquipmentSlot}», экипировано: {(item.IsEquipped ? "да" : "нет")}");
    }

    public static void UnequipItem(IEquippable item)
    {
        ArgumentNullException.ThrowIfNull(item);

        item.Unequip();
        Console.WriteLine($"UnequipItem (через IEquippable): слот «{item.EquipmentSlot}», экипировано: {(item.IsEquipped ? "да" : "нет")}");
    }
}
