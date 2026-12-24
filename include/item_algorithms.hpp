//
// ФАЙЛ item_algorithms.hpp
//
#pragma once

#include "item_list.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace rpg
{

class BaseItem;

// Самый лёгкий предмет фонда (std::ranges::min_element и лямбда-сравнение); nullptr — фонд пуст
[[nodiscard]] const BaseItem* LightestItem(const ItemList& items);

// Самый тяжёлый предмет фонда (std::ranges::max_element и лямбда-сравнение); nullptr — фонд пуст
[[nodiscard]] const BaseItem* HeaviestItem(const ItemList& items);

// Первый сломанный предмет фонда (std::ranges::find_if и лямбда-условие); nullptr — таких нет
[[nodiscard]] const BaseItem* FindFirstBroken(const ItemList& items);

// Есть ли в фонде сломанный предмет (std::ranges::any_of и лямбда-условие)
[[nodiscard]] bool HasBroken(const ItemList& items);

// Копия фонда без передачи владения: только наблюдающие указатели (std::ranges::copy + views::transform)
[[nodiscard]] std::vector<const BaseItem*> CopyFund(const ItemList& items);

// Подборка только сломанных предметов (std::ranges::copy_if по указателям)
[[nodiscard]] std::vector<const BaseItem*> CopyBroken(const ItemList& items);

// Названия предметов с силой больше порога (std::views::filter и std::views::transform)
[[nodiscard]] std::vector<std::string> NamesWithPowerAbove(const ItemList& items, double minPower);

// Упорядочить фонд по силе, при равной силе — по названию (std::ranges::sort с лямбдой)
void SortByPower(ItemList& items);

// Удалить сломанные предметы из фонда (std::erase_if); возвращает число удалённых
[[nodiscard]] std::size_t RemoveBroken(ItemList& items);

} // namespace rpg
