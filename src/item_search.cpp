//
// ФАЙЛ item_search.cpp
//
#include "item_search.hpp"

#include "base_item.hpp"

namespace rpg
{

const BaseItem* FindItem(const ItemList& items, std::string_view name)
{
    for (const auto& item : items)
    {
        if (item && item->GetName() == name)
        {
            return item.get();
        }
    }
    return nullptr;
}

const BaseItem* FindItem(const ItemList& items, int inventoryNumber)
{
    for (const auto& item : items)
    {
        if (item && item->GetInventoryNumber() == inventoryNumber)
        {
            return item.get();
        }
    }
    return nullptr;
}

} // namespace rpg
