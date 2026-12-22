# Лабораторная работа 5. Часть 2. C#: полиморфизм

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 4 (`csharp/`) перенесён на C# с интерфейсами, конфигурированием
объекта поведения и исключениями. Пространство имён — `Rpg.Lab05`, проект — `Lab05.csproj` (.NET 9).

## Интерфейсы и классы

| Класс / интерфейс | Роль |
| --- | --- |
| `interface IEquippable` | контракт «предмет можно экипировать»: `EquipmentSlot`, `IsEquipped`, `Equip(string)`, `Unequip()` |
| `interface ICombatStyle` | контракт объекта поведения: `Name`, `ModifyDamage(double)` |
| `AggressiveStyle`, `DefensiveStyle`, `PreciseStyle` | реализации `ICombatStyle`: ×1.25, ×0.75, +3 к базовому урону |
| `BaseItem : IComparable<BaseItem>` | абстрактный предок; `Category()` — невиртуальный метод (раннее связывание), `virtual Describe()` — позднее; `CompareTo` упорядочивает по имени |
| `sealed class Weapon : BaseItem, IEquippable` | оружие; `new Category()` скрывает базовый метод, `override Describe()` переопределяет |
| `class Armor : BaseItem, IEquippable` | броня; `new Category()` и `override Describe()` |
| `sealed class QuestItem : BaseItem` | квестовый предмет; `IEquippable` не реализует, поэтому `is`/`as` дают `false`/`null` |
| `Equipment` | статические `EquipItem`/`UnequipItem`, работающие только через `IEquippable` |
| `Fighter` | хранит `ICombatStyle` — объект поведения (стиль боя) |
| `InvalidItemException`, `ItemBrokenException`, `EquipmentException`, `InventoryException`, `InventoryOverflowException` | собственные исключения — наследники `Exception`; `InventoryOverflowException` — частный случай `InventoryException` |

## Что демонстрирует программа

1. **Интерфейс и множественное наследование.** `Weapon` и `Armor` реализуют `IEquippable`;
   `Equipment.EquipItem` и `UnequipItem` работают через интерфейс и не знают конкретных классов.
   Один объект `Weapon` используется и как `BaseItem`, и как `IEquippable`.
2. **Раннее и позднее связывание.** `BaseItem.Category()` не виртуален, наследники скрывают его
   словом `new`: вызов через ссылку `BaseItem` даёт `"предмет"` (раннее связывание), через
   `Weapon` — `"оружие"`. `Describe()` объявлен `virtual` и переопределён `override`: вызов через
   `BaseItem` попадает в версию наследника (позднее связывание).
3. **Проверка типа `is` и `as`.** Для массива `BaseItem[]` из `Weapon`, `Armor`, `QuestItem`
   проверка `item is IEquippable equippable` даёт объект для меча и щита (они экипируются через
   интерфейс); для квестового предмета `item as IEquippable` возвращает `null`.
4. **Стандартный интерфейс `IComparable<BaseItem>`.** `BaseItem.CompareTo` сравнивает предметы по
   имени; `Array.Sort(items)` упорядочивает массив: броня, кинжал, ключ от подземелья, меч, щит.
5. **Конфигурирование.** Стиль боя задаётся в конструкторе `Fighter` (статическое конфигурирование)
   и заменяется `SetStyle()` (динамическое). При базовом уроне 8.0 агрессивный стиль даёт 10.0,
   оборонительный — 6.0, точный — 11.0; урон оружия не меняется.
6. **Исключения и `try`/`catch`/`finally`.** Проверки правил переведены с сообщений/`bool` на
   `throw`: пустое имя, отрицательный вес, неположительный предел прочности, отрицательный урон,
   пустой тип урона, пустой слот, отрицательная вместимость, переполнение и дубликат в инвентаре,
   значение свойства вне диапазона, отсутствие свойства, износ сломанного предмета, ремонт целого
   предмета, экипировка сломанного предмета, повторная экипировка. Обработчики идут от частного к
   общему (`InventoryOverflowException` → `InventoryException` → `ItemBrokenException` →
   `EquipmentException` → `InvalidItemException` → `Exception`), без пустых `catch`. Блок
   `finally` в каждом защищённом блоке печатает строку и после успешного действия, и после
   исключения.

## Сборка и запуск

Из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```
