//
// ФАЙЛ rental.hpp
//
#pragma once

#include "rubles.hpp"

#include <array>
#include <cstddef>
#include <iosfwd>
#include <span>
#include <string>

namespace rpg
{

// Категория предмета проката: от неё зависит дневной штраф за просрочку.
enum class ItemCategory
{
    eWeapon,
    eArmor,
    eQuestItem,
};

// Штраф за каждый день просрочки по категории: категорий ровно три, поэтому
// набор фиксированного размера хранится в std::array.
inline constexpr std::array<Rubles, 3> kDailyFine{ Rubles{ 15 }, Rubles{ 10 }, Rubles{ 5 } };

// Сумма штрафа за одни сутки просрочки по категории предмета
[[nodiscard]] constexpr Rubles DailyFine(ItemCategory category) noexcept
{
    return kDailyFine[static_cast<std::size_t>(category)];
}

// Выдача предмета из фонда гильдии напрокат: кто взял, что взял,
// сколько дней просрочил и вернул ли предмет.
struct Rental
{
    std::string borrower{};
    std::string itemName{};
    ItemCategory category{ ItemCategory::eWeapon };
    int overdueDays{ 0 };
    bool returned{ false };
};

// Сумма всех штрафов: std::span — «окно» на подряд лежащие суммы, поэтому функция
// принимает std::vector, std::array или их часть и ничего не копирует.
[[nodiscard]] Rubles TotalFines(std::span<const Rubles> amounts);

// Строка выдачи для печати: «Иванов — «меч», просрочка 12 дн., не возвращён»
std::ostream& operator<<(std::ostream& out, const Rental& rental);

} // namespace rpg
