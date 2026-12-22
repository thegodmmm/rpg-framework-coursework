//
// ФАЙЛ exceptions.hpp
//
#pragma once

#include <stdexcept>
#include <string_view>

namespace rpg
{

// Нарушение правил предметной области при создании объекта: неверные аргументы, границы, дубликаты.
class InvalidItemError : public std::logic_error
{
public:
    explicit InvalidItemError(std::string_view message);
};

// Попытка использовать или экипировать сломанный предмет.
class ItemBrokenError : public std::runtime_error
{
public:
    explicit ItemBrokenError(std::string_view message);
};

// Нарушение правил экипировки: предмет уже надет или ещё не надет.
class EquipmentError : public std::runtime_error
{
public:
    explicit EquipmentError(std::string_view message);
};

// Нарушение правил инвентаря: предмет уже лежит или его нет в инвентаре.
class InventoryError : public std::runtime_error
{
public:
    explicit InventoryError(std::string_view message);
};

// Частный случай InventoryError: превышена вместимость или предел числа предметов.
class InventoryOverflowError : public InventoryError
{
public:
    explicit InventoryOverflowError(std::string_view message);
};

} // namespace rpg
