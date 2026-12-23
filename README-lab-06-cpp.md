# Лабораторная работа 6. Часть 1. C++: статический полиморфизм

Максимов Максим Максимович, ПИ-51.

Проект лабораторной работы 5 продолжен: добавлены перегрузка функций и операторов,
дружественные функции, шаблонная функция и шаблонный класс с концептами. Стандарт — C++20.

## Что добавлено и изменено

| Файл | Роль |
| --- | --- |
| `include/item_search.hpp`, `src/item_search.cpp` | перегруженные функции `FindItem(items, std::string_view)` и `FindItem(items, int)` — поиск предмета по названию и по инвентарному номеру |
| `include/rubles.hpp`, `src/rubles.cpp` | значимый класс `Rubles`: `operator+`, `operator+=`, `operator*`, `operator*=`, `operator<=> = default`, дружественный `operator<<` |
| `include/base_item.hpp`, `src/base_item.cpp` | `BaseItem::operator==`, `BaseItem::operator<` по одному ключу (название, вес, тип) и свободный `operator<<(std::ostream&, const BaseItem&)`, вызывающий виртуальный `Describe()` |
| `include/numeric_utils.hpp` | концепт `Numeric` и шаблонная функция `LoadPercent(T load, T capacity)` |
| `include/item_storage.hpp` | шаблонный класс `ItemStorage<T>` с ограничением `std::derived_from<T, IEquippable>`, обычные методы и шаблонный `TakeAll<U>` |
| `src/main.cpp` | демонстрация всех возможностей ЛР6 |

## Что демонстрирует программа

1. **Перегрузка функций.** `FindItem(items, "меч")` выбирает версию со `std::string_view`,
   `FindItem(items, 1)` — версию с `int`; по выводу видно, что найдены меч по названию и он же
   по инвентарному номеру, а отсутствующий предмет не найден.
2. **Перегрузка операторов.** `Rubles`: `fine * 12 + deposit`, `total += Rubles{0, 99}`,
   `3 * fine`, `scaled = (deposit * 2) *= 3`; все шесть сравнений выводятся из `operator<=>`.
   `BaseItem`: `==` и `<` через ссылки `BaseItem&`; оба используют один ключ, поэтому согласованы.
3. **Дружественные функции.** `operator<<` для `Rubles` объявлен другом (нужен доступ к закрытому
   `m_kopecks`); `operator<<` для `BaseItem` другом не является и печатает `Describe()` настоящего
   типа через ссылку на абстрактный класс (статический выбор оператора + позднее связывание метода).
4. **Шаблонная функция.** `LoadPercent` принимает целые и числа с плавающей точкой (концепт
   `Numeric = std::integral<T> || std::floating_point<T>`); вызовы с `int`, `double`, `long`.
   Вызов с `std::string` закомментирован в `main.cpp` и не компилируется.
5. **Шаблонный класс.** `ItemStorage<Weapon>`, `ItemStorage<Armor>` и `ItemStorage<IEquippable>`;
   обычные методы (`Add`, `Size`, `IsEmpty`, `GetName`, `operator[]`, `CountEquipped`,
   `CountAvailable`, `ReleaseAll`) и шаблонный метод `TakeAll<U>` с ограничением
   `std::derived_from<U, T>`. `ItemStorage<Weapon>` возвращает `Weapon&`, поэтому `GetDamage()`
   вызывается без `dynamic_cast`; `ItemStorage<IEquippable>` принимает `weapons` и `armors`
   через `TakeAll<Weapon>` и `TakeAll<Armor>`. `ItemStorage<QuestItem>` не компилируется:
   `QuestItem` не реализует `IEquippable`.

Динамическая память — только через умные указатели, `new`/`delete` нет. Шаблоны целиком находятся
в заголовочных файлах, ограничения заданы концептами.

## Сборка и запуск

Из корня репозитория:

```
g++ -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Iinclude src/*.cpp -o lab06
./lab06
```
