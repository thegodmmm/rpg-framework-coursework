# Лабораторная работа 7. Часть 1. C++: контейнеры, алгоритмы и лямбда-функции

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 6 переведён на стандартные контейнеры STL: хранение и обработка
предметов и журнала выдач выполняются алгоритмами `<algorithm>` и `<ranges>`, условия и
преобразования передаются лямбда-функциями. Стандарт — C++20.

## Контейнеры

| Контейнер | Что хранит | Почему выбран |
| --- | --- | --- |
| `std::array<Rubles, 3> kDailyFine` | дневной штраф по трём категориям предмета (`ItemCategory`) | категорий ровно три, размер известен при компиляции, меняться не будет; доступ по номеру |
| `std::vector<std::unique_ptr<BaseItem>>` (`ItemList`) | фонд предметов: `Weapon`, `Armor`, `QuestItem` — объекты базового и производных классов | вектор владеет объектами через `unique_ptr`, часто нужны добавление в конец, доступ по номеру, сортировка и обход; `std::unique_ptr` исключает срезку и ручное освобождение |
| `std::vector<Rental>` | журнал выдач предметов напрокат | частый последовательный обход, сортировка, копирование и удаление по условию; нужен доступ по номеру и непрерывная память |
| `std::list<std::string>` | очередь ожидания на редкий предмет «Клинок Зари» | частые вставка и удаление в середине очереди по уже найденной позиции; элементы не сдвигаются, итераторы остальных элементов остаются действительными |
| `std::map<std::string, Rubles>` | долги по фамилии должника | частый поиск, вставка и изменение по ключу; обход нужен по алфавиту ключей |
| `std::span<const Rubles> amounts` | «окно» на подряд лежащие суммы штрафов | параметр `TotalFines`: принимает `std::vector`, `std::array` и их часть без копирования и владения |

Объекты базового и производного классов лежат в `ItemList` по `std::unique_ptr<BaseItem>`:
`fund[0]->GetName()` или `*item` работают через виртуальные методы `BaseItem` (`Describe()`),
а `Clone()`/`ShallowCopy()` возвращают `std::unique_ptr<BaseItem>`. `std::span` с `std::list`
не работает: элементы списка не лежат подряд. `operator[]` у `std::map` создаёт элемент при
отсутствии ключа, поэтому для проверки используются `contains()` и `find()`.

## Алгоритмы и лямбды

| Алгоритм | Где и что делает | Лямбда |
| --- | --- | --- |
| `std::ranges::min_element` | `LightestItem(fund)` — самый лёгкий предмет фонда | сравнение по `GetWeight()` |
| `std::ranges::max_element` | `HeaviestItem(fund)` — самый тяжёлый предмет; `max_element` в журнале — самая долгая просрочка | сравнение по весу / по `overdueDays` |
| `std::ranges::find` | поиск «Петров» в `std::list` очереди | без лямбды, по `operator==` |
| `std::ranges::find_if` | `FindFirstBroken(fund)` — первый сломанный предмет; `FindItem(items, ...)` — поиск по названию и инвентарному номеру | условие «предмет сломан» / совпадение имени или номера |
| `std::ranges::any_of` | `HasBroken(fund)` — есть ли сломанные предметы; `callNeeded` — есть ли просрочка больше 30 дней | условие-предикат |
| `std::ranges::copy` | `CopyFund(fund)` — копия фонда из наблюдающих `const BaseItem*` (через `std::views::transform`) | преобразование `unique_ptr` → `item.get()` |
| `std::ranges::copy_if` | `CopyBroken(fund)` — только сломанные предметы; `overdue` — невозвращённые просроченные выдачи | условие-предикат |
| `std::ranges::sort` | `SortByPower(fund)` — по силе, при равенстве по названию; журнал выдач — по дням просрочки | правило «левый строго меньше правого» |
| `std::views::filter` + `std::views::transform` | `NamesWithPowerAbove(fund, 5.0)` — названия предметов с силой больше 5; `debtorNames` — должники с просрочкой больше 10 дней | условие фильтра и преобразование |
| `std::ranges::transform` | `fines` — штраф по каждой выдаче `DailyFine(category) * overdueDays` | преобразование записи в `Rubles` |
| `std::ranges::remove_if` + `erase` | удаление возвращённых выдач из журнала | условие `returned` |
| `std::erase_if` | `RemoveBroken(fund)` — удаление сломанных предметов из фонда (аналог `remove_if` + `erase`) | условие `IsBroken()` |

`std::sort` требует доступа по номеру, поэтому с `std::list` не используется: в списке
выполняются `std::ranges::find` и `erase` по найденной позиции. Представления ленивы: строка с `|`
ничего не копирует, фильтр и преобразование выполняются при обходе. После изменения `std::vector`
(сортировка, `erase`, `erase_if`) сохранённые ранее указатели и итераторы на его элементы больше не
используются.

## std::variant и std::function

| Механизм | Где | Что делает |
| --- | --- | --- |
| `std::variant<Cash, Card, Waiver>` (`Payment`) | `include/payment.hpp`, `src/payment.cpp` | оплата штрафа наличными, картой или списанием; `DescribePayment` обрабатывает все три варианта через `std::visit(Overloaded{...})`, `PaidAmount` — обобщённой лямбдой с `if constexpr (requires { concrete.amount; })`; `std::get_if` достаёт конкретный вариант |
| `std::function<Rubles(int)> m_policy` | `include/fine_calculator.hpp`, `src/fine_calculator.cpp` | правило штрафа хранится в поле; конструктор и `SetPolicy` принимают лямбду, замена лямбды меняет поведение `FineFor` |

`std::function` удобен для одной короткой функции без имени: новое правило — новая лямбда.
Объект поведения `ICombatStyle` из ЛР5 (интерфейс + класс на правило) лучше, когда у поведения
есть имя (`GetName()`), состояние или несколько методов. Сравнение приведено в отчёте.

## Захват переменных и обобщённые лямбды

1. **Захват по значению и по ссылке.** `limit = 10`; созданы `byValue = [limit](...)` и
   `byReference = [&limit](...)`; после `limit = 30` `count_if` с `byValue` даёт 2 (сравнение с
   копией 10), с `byReference` — 1 (сравнение с текущим 30). Ссылка в лямбде не должна переживать
   переменную.
2. **Захват `[this]`.** `RentalRegistry::CountDebtors()` сравнивает просрочку с полем
   `m_graceDays` через `[this]` и `std::ranges::count_if`.
3. **Обобщённая лямбда.** `printAll = [](const auto& container)` печатает `std::vector<Rubles>`,
   `std::list<std::string>` и `std::array<Rubles, 3>`; шаблонная лямбда C++20
   `[&printAll]<typename T>(const std::vector<T>&)` принимает только вектор. Обобщённая лямбда
   также работает в `std::visit` (`PaidAmount`).

## Файлы работы

| Файл | Роль |
| --- | --- |
| `include/item_list.hpp` | псевдоним `ItemList = std::vector<std::unique_ptr<BaseItem>>` |
| `include/item_search.hpp`, `src/item_search.cpp` | `FindItem` переведён на `std::ranges::find_if` |
| `include/item_storage.hpp` | `CountEquipped` и `TakeAll` переведены на `std::ranges::count_if` и `std::ranges::move` |
| `include/item_algorithms.hpp`, `src/item_algorithms.cpp` | алгоритмы над фондом предметов |
| `include/rental.hpp`, `src/rental.cpp` | `ItemCategory`, `Rental`, `kDailyFine`, `DailyFine`, `TotalFines(std::span)`, `operator<<` |
| `include/rental_registry.hpp`, `src/rental_registry.cpp` | журнал выдач с методом `CountDebtors()` и захватом `[this]` |
| `include/payment.hpp`, `src/payment.cpp` | `std::variant` способов оплаты и `std::visit` |
| `include/fine_calculator.hpp`, `src/fine_calculator.cpp` | `std::function` в поле калькулятора штрафа |
| `src/main.cpp` | демонстрация ЛР7 (пункты 6–12 программы) и перевод массива из ЛР6 в `ItemList` |

`new` и `delete` не используются. Ручных циклов там, где подходит алгоритм из списка, нет.

## Сборка и запуск

Из корня репозитория:

```
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Iinclude src/*.cpp -o lab07
./lab07
```
