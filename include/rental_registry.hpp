//
// ФАЙЛ rental_registry.hpp
//
#pragma once

#include "rental.hpp"

#include <cstddef>
#include <vector>

namespace rpg
{

// Журнал выдач напрокат: хранит выдачи в std::vector и считает должников
// по числу льготных дней, которое задаётся при создании журнала.
class RentalRegistry
{
public:
    RentalRegistry(int graceDays, std::vector<Rental> rentals);

    [[nodiscard]] int GetGraceDays() const noexcept
    {
        return m_graceDays;
    }

    // Сколько невозвращённых выдач просрочено сильнее льготного срока
    [[nodiscard]] std::size_t CountDebtors() const;

private:
    int m_graceDays{ 0 };
    std::vector<Rental> m_rentals{};
};

} // namespace rpg
