//
// ФАЙЛ item_search.cpp
//
#include "item_search.hpp"

#include "base_item.hpp"

#include <algorithm>

namespace rpg
{

const BaseItem* FindItem(const ItemList& items, std::string_view name)
{
    const auto found = std::ranges::find_if(items, [name](const auto& item) {
        return item && item->GetName() == name;
    });
    return found != items.end() ? found->get() : nullptr;
}

const BaseItem* FindItem(const ItemList& items, int inventoryNumber)
{
    const auto found = std::ranges::find_if(items, [inventoryNumber](const auto& item) {
        return item && item->GetInventoryNumber() == inventoryNumber;
    });
    return found != items.end() ? found->get() : nullptr;
}

} // namespace rpg
