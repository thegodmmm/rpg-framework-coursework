//
// ФАЙЛ item_search.hpp
//
#pragma once

#include "item_list.hpp"

#include <string_view>

namespace rpg
{

// Найти предмет по названию (первая версия перегруженной функции)
[[nodiscard]] const BaseItem* FindItem(const ItemList& items, std::string_view name);

// Найти предмет по инвентарному номеру (вторая версия перегруженной функции)
[[nodiscard]] const BaseItem* FindItem(const ItemList& items, int inventoryNumber);

} // namespace rpg
