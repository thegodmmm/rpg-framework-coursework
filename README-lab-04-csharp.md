# Лабораторная работа 4. Часть 2. C#: наследование

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 3 (`csharp/`) продолжен иерархией предметов: абстрактный класс
`BaseItem` и наследники `Weapon` (оружие) и `Armor` (броня). Пространство имён — `Rpg.Lab04`,
проект — `Lab04.csproj` (.NET 9).

## Иерархия

| Класс | Роль | Абстрактные члены | Особенности |
| --- | --- | --- | --- |
| `abstract class BaseItem` | единица предмета: имя, вес, прочность, инвентарный номер, тип | `Power`, `Clone()` | `protected`-конструктор и `protected`-метод `Header()`; `virtual Describe()`; `ShallowCopy()` через `MemberwiseClone()`; статические `NextInventoryNumber()` и `IssuedNumberCount`; `Equals`/`GetHashCode` по содержимому |
| `sealed class Weapon : BaseItem` | оружие: урон и тип урона | `Power` (урон), `Clone()` | `override Describe()` вызывает `base.Describe()`; `sealed` запрещает наследование |
| `class Armor : BaseItem` | броня: защита и слот | `Power` (защита), `Clone()` | `override Describe()` без `base.Describe()`, использует `protected`-метод `Header()`; `sealed override Power` запрещает дальнейшее переопределение |

## Что демонстрирует программа

1. Массив `BaseItem[]` из объектов `Weapon` и `Armor`; вызовы `Describe()`, `Power`, `InventoryNumber` через базовый тип.
2. Конструкторы с `: base(...)`, цепочка `: this(...)` в конструкторе по умолчанию и конструкторы копирования.
3. Поверхностная копия `ShallowCopy()` на основе `MemberwiseClone()`: общий объект `EntityType`. Глубокая копия — конструктор копирования и `Clone()`: собственный экземпляр `EntityType`.
4. Сравнение по содержимому: переопределены `Equals` и `GetHashCode` (согласованы между собой).
5. Строки: конкатенация, `IndexOf`, `Substring`, сравнение.
6. `this`: `this._name = name`, `: this(...)`, `ReferenceEquals(this, obj)` в `Equals`, передача `this` в `Inventory.CanPut`.
7. Статические члены `BaseItem.NextInventoryNumber()` и `BaseItem.IssuedNumberCount`.
8. Директивы `using`: псевдоним `ItemCatalog` для `Dictionary<string, BaseItem>` и `using static System.Math` (`Max` без имени класса).
9. Инвентарь из ЛР 3 с полиморфными предметами.

## Сборка и запуск

Из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```
