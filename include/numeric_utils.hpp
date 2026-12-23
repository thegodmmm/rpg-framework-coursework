//
// ФАЙЛ numeric_utils.hpp
//
#pragma once

#include <concepts>
#include <stdexcept>

namespace rpg
{

// Концепт: тип — целое или число с плавающей точкой
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Доля загрузки в процентах; T выводится из аргументов, ограничение проверяется при компиляции
template <Numeric T>
[[nodiscard]] double LoadPercent(T load, T capacity)
{
    if (capacity == T{})
    {
        throw std::invalid_argument("LoadPercent: вместимость не может быть нулевой.");
    }
    return 100.0 * static_cast<double>(load) / static_cast<double>(capacity);
}

} // namespace rpg
