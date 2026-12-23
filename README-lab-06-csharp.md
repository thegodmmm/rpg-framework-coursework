# Лабораторная работа 6. Часть 2. C#: статический полиморфизм

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 5 (`csharp/`) перенесён на C# с перегрузкой методов и операторов,
аналогом дружественного доступа `internal`, обобщённым методом и обобщённым классом.
Пространство имён — `Rpg.Lab06`, проект — `Lab06.csproj` (.NET 9).

## Что добавлено и изменено

| Файл | Роль |
| --- | --- |
| `ItemSearch.cs` | перегруженные методы `Find(items, string)` и `Find(items, int)` — поиск по названию и по инвентарному номеру |
| `Rubles.cs` | `readonly struct Rubles`: `operator +`, `operator *`, пары `==`/`!=` и `<`/`>` (и `<=`/`>=`), `Equals`, `GetHashCode`, `CompareTo`, `ToString` |
| `BaseItem.cs` | `operator ==` и `operator !=` поверх `Equals`/`GetHashCode` из ЛР4; `internal`-метод `AuditSummary()` — аналог `friend` |
| `WarehouseAudit.cs` | `internal static class`: другой класс той же сборки читает `internal`-метод `BaseItem` |
| `NumericMath.cs` | обобщённый метод `Percent<T>(T part, T whole) where T : INumber<T>` |
| `ItemStorage.cs` | обобщённый класс `ItemStorage<T> where T : IEquippable` с обычными методами и обобщённым `TakeAll<U>() where U : T` |
| `Program.cs` | демонстрация всех возможностей ЛР6 |

## Что демонстрирует программа

1. **Перегрузка методов.** `ItemSearch.Find(items, "меч")` выбирает версию со `string`,
   `ItemSearch.Find(items, sword.InventoryNumber)` — версию с `int`; отсутствующий предмет
   возвращает `null`.
2. **Перегрузка операторов.** `Rubles`: `fine * 12 + deposit`, `total += new Rubles(0, 99)`
   (`+=` выводится компилятором из `+`), `3 * fine`, `scaled = (deposit * 2) *= 3`, сравнения
   `==`, `!=`, `<`, `>`, `<=`, `>=`, `CompareTo`, `ToString` (`371,49 руб.`). `BaseItem`:
   `==` и `!=` вызывают виртуальный `Equals` и согласованы с `GetHashCode`; для `Weapon`, `Armor`,
   `QuestItem` сравниваются их собственные поля.
3. **Аналог дружественного доступа.** `WarehouseAudit.Inspect(sword)` читает `internal`-метод
   `BaseItem.AuditSummary()`. В C# `internal` открывает член всем классам своей сборки (проекта),
   а не одной выбранной функции; другим сборкам он недоступен.
4. **Обобщённый метод.** `NumericMath.Percent(6, 10)`, `Percent(1.5, 6.0)`, `Percent(3L, 18L)`
   с ограничением `where T : INumber<T>` (.NET 7+).
5. **Обобщённый класс.** `ItemStorage<Weapon>`, `ItemStorage<Armor>` и
   `ItemStorage<IEquippable>`; обычные методы (`Add`, `Count`, `IsEmpty`, индексатор,
   `CountEquipped`, `CountAvailable`, `ReleaseAll`) и обобщённый `TakeAll<U>() where U : T`.
   Индексатор `ItemStorage<Weapon>` возвращает `Weapon`, поэтому `Damage` доступно без приведения;
   `ItemStorage<IEquippable>` принимает `weapons` (`U = Weapon`) и `armors` (`U = Armor`).
   `ItemStorage<QuestItem>` не компилируется: `QuestItem` не реализует `IEquippable`.

Сравнение (`Equals`, `CompareTo`) и вывод (`ToString`) взяты из ЛР3–ЛР5 и новых требований не добавляют.

## Сборка и запуск

Из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```
