//
// ФАЙЛ item_search.hpp
//
#pragma once

#include <memory>
#include <string_view>
#include <vector>

namespace rpg
{

class BaseItem;

// Хранилище предметов для демонстрации перегрузки; подробно контейнеры разбираются в ЛР 7.
using ItemList = std::vector<std::unique_ptr<BaseItem>>;

// Найти предмет по названию (первая версия перегруженной функции)
[[nodiscard]] const BaseItem* FindItem(const ItemList& items, std::string_view name);

// Найти предмет по инвентарному номеру (вторая версия перегруженной функции)
[[nodiscard]] const BaseItem* FindItem(const ItemList& items, int inventoryNumber);

} // namespace rpg
