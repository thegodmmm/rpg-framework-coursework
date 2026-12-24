//
// ФАЙЛ item_list.hpp
//
#pragma once

#include <memory>
#include <vector>

namespace rpg
{

class BaseItem;

// Владеющий список предметов фонда: полиморфные объекты (Weapon, Armor, QuestItem)
// хранятся по указателю std::unique_ptr<BaseItem>, поэтому копировать список нельзя —
// только переместить; при уничтожении вектора уничтожаются и предметы.
using ItemList = std::vector<std::unique_ptr<BaseItem>>;

} // namespace rpg
