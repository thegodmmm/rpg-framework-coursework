//
// ФАЙЛ exceptions.cpp
//
#include "exceptions.hpp"

#include <string>

namespace rpg
{

InvalidItemError::InvalidItemError(std::string_view message)
    : std::logic_error{ std::string(message) }
{
}

ItemBrokenError::ItemBrokenError(std::string_view message)
    : std::runtime_error{ std::string(message) }
{
}

EquipmentError::EquipmentError(std::string_view message)
    : std::runtime_error{ std::string(message) }
{
}

InventoryError::InventoryError(std::string_view message)
    : std::runtime_error{ std::string(message) }
{
}

InventoryOverflowError::InventoryOverflowError(std::string_view message)
    : InventoryError{ message }
{
}

} // namespace rpg
