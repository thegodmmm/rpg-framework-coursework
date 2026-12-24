# Лабораторная работа 7. Часть 2. C#: контейнеры, алгоритмы и лямбда-функции

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 6 перенесён на стандартные коллекции .NET и LINQ: хранение и
обработка предметов и журнала выдач выполняются методами `List<T>`, запросами LINQ и
лямбда-функциями. Пространство имён — `Rpg.Lab07`, проект — `Lab07.csproj` (.NET 9).

## Контейнеры и аналоги STL

| Контейнер C# | Аналог в C++ | Что хранит и почему выбран |
| --- | --- | --- |
| `Rubles[] RentalRules.DailyFine` | `std::array<Rubles, 3>` | тарифы штрафа по трём категориям предмета; размер известен при создании, доступ по индексу |
| `List<BaseItem>` | `std::vector<std::unique_ptr<BaseItem>>` | фонд предметов: `Weapon`, `Armor`, `QuestItem` по ссылке на базовый класс; частые добавление, `Sort`, `RemoveAll`, доступ по индексу |
| `List<Rental>` | `std::vector<Rental>` | журнал выдач; сортировка, фильтрация, удаление по условию |
| `LinkedList<string>` | `std::list<std::string>` | очередь ожидания на «Клинок Зари»: `Find` + `Remove` по найденному узлу без сдвига остальных элементов |
| `SortedDictionary<string, Rubles>` | `std::map<std::string, Rubles>` | долги по фамилии: поиск по ключу, изменение, обход по алфавиту ключей |
| `ReadOnlySpan<Rubles>` | `std::span<const Rubles>` | параметр `RentalRules.TotalFines`: принимает массив, его часть (`AsSpan(0, 2)`) и другой непрерывный диапазон без копирования |

Отличия от C++: `SortedDictionary` при отсутствии ключа в индексаторе бросает
`KeyNotFoundException` (в `std::map` `operator[]` создал бы элемент), поэтому для проверки
используются `ContainsKey`/`TryGetValue`, а новый ключ задаётся присваиванием. `LinkedList<T>`
не даёт доступа по индексу и не подходит для `ReadOnlySpan<T>`: его элементы не лежат подряд.

## Алгоритмы и лямбды

| Метод C# | Аналог в C++ | Где и что делает |
| --- | --- | --- |
| `MinBy` / `MaxBy` | `min_element` / `max_element` | `ItemAlgorithms.LightestItem` / `HeaviestItem` по весу; `MaxBy` в журнале — самая долгая просрочка |
| `FirstOrDefault` | `find_if` | `FindFirstBroken` — первый сломанный предмет; `Find` в `ItemSearch` — по названию и номеру |
| `Any` | `any_of` | `HasBroken(fund)`; `callNeeded` — есть ли просрочка больше 30 дней |
| `ToList` | `copy` | `CopyFund` — копия списка ссылок без копирования предметов |
| `Where` + `ToList` | `copy_if` | `CopyBroken` — только сломанные предметы |
| `Where` + `Select` | `views::filter` + `views::transform` | `NamesWithPowerAbove` — названия с силой больше порога; `debtorNames` — должники с просрочкой больше 10 дней. LINQ ленив: запрос выполняется при перечислении |
| `List<T>.Sort(Comparison<T>)` | `sort` | `SortByPower` — по силе, при равенстве по названию; журнал выдач — по дням просрочки |
| `ConvertAll` | `transform` | `fines` — штраф по каждой выдаче `FineFor(category) * overdueDays` |
| `FindAll` | `copy_if` | `overdue` — невозвращённые просроченные выдачи |
| `RemoveAll` | `remove_if` + `erase`, `erase_if` | `RemoveBroken(fund)` и удаление возвращённых выдач из журнала |

`List<T>.Sort` нестабилен; `OrderBy` LINQ стабилен и возвращает новую последовательность.
После изменения списка (`Sort`, `RemoveAll`) старые ссылки на элементы и перечислители
не используются.

## Аналог std::variant и Func

| Механизм | Где | Что делает |
| --- | --- | --- |
| `abstract record Payment` + `Cash`, `Card`, `Waiver` | `Payment.cs` | способ погашения штрафа: `PaymentInfo.Describe` — `switch`-выражение по фактическому типу, `PaidAmount` — сколько денег поступило, `payments[0] is Cash cash` — сопоставление с образцом. В отличие от `std::variant`/`std::visit` компилятор C# не проверяет полноту вариантов, поэтому нужна ветка `_` |
| `Func<int, Rubles> _policy` | `FineCalculator.cs` | правило расчёта штрафа хранится в поле-делегате; конструктор и свойство `Policy` принимают лямбду, замена меняет поведение `FineFor` |

Как и в C++, `Func` удобен для одной короткой функции: новое правило — новая лямбда.
Интерфейс `ICombatStyle` из ЛР5 лучше, когда у поведения есть имя, состояние или несколько методов.

## Захват переменных и обобщённые функции

1. **Захват локальной переменной.** `int limit = 10; Func<Rental, bool> byReference = r => r.OverdueDays > limit; limit = 30;`
   — лямбда видит текущее значение 30 и `Count` даёт 1 (Сидорова 40). В C# лямбда всегда
   захватывает переменную по ссылке (замыкание); копии значения, как `[limit]` в C++, нет.
2. **Неявный захват `this`.** `RentalRegistry.CountDebtors()` — лямбда `rental => ... > _graceDays`
   обращается к полю экземпляра и тем самым захватывает `this`.
3. **Аналог обобщённой лямбды.** У лямбд C# нет собственных параметров типа, поэтому обобщение
   выносится в локальную функцию `void PrintAll<T>(IEnumerable<T> collection)` и метод
   `PrintVector<T>(IReadOnlyList<T>)`; `PrintAll` печатает `List<Rubles>`, `LinkedList<string>` и
   `Rubles[]`.

## Файлы работы

| Файл | Роль |
| --- | --- |
| `Rental.cs` | `enum ItemCategory`, `record Rental`, `RentalRules` (`DailyFine[]`, `FineFor`, `TotalFines(ReadOnlySpan<Rubles>)`) |
| `Payment.cs` | `abstract record Payment`, `Cash`, `Card`, `Waiver`, `PaymentInfo` со `switch`-выражением |
| `FineCalculator.cs` | класс с `Func<int, Rubles>` в поле и свойством `Policy` |
| `RentalRegistry.cs` | журнал выдач с `CountDebtors()` и захватом `this` |
| `ItemAlgorithms.cs` | `MinBy`, `MaxBy`, `FirstOrDefault`, `Any`, `ToList`, `Where`, `Select`, `Sort`, `RemoveAll` |
| `Program.cs` | демонстрации пунктов 6–12 (контейнеры, алгоритмы, аналог variant, захват, `Func`, аналог обобщённой лямбды) |
| `Lab07.csproj` | проект переименован из `Lab06.csproj`, пространство имён `Rpg.Lab07` |

## Сборка и запуск

Из корня репозитория:

```
dotnet build csharp
dotnet run --project csharp
```
