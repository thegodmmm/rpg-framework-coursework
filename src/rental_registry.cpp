//
// ФАЙЛ rental_registry.cpp
//
#include "rental_registry.hpp"

#include "exceptions.hpp"

#include <algorithm>
#include <utility>

namespace rpg
{

RentalRegistry::RentalRegistry(int graceDays, std::vector<Rental> rentals)
    : m_graceDays{ graceDays }
    , m_rentals{ std::move(rentals) }
{
    if (m_graceDays < 0)
    {
        throw InvalidItemError("RentalRegistry: число льготных дней не может быть отрицательным.");
    }
}

std::size_t RentalRegistry::CountDebtors() const
{
    // [this] захватывает указатель на журнал: лямбда читает поле m_graceDays этого объекта
    const auto debtors = std::ranges::count_if(m_rentals, [this](const Rental& rental) {
        return !rental.returned && rental.overdueDays > m_graceDays;
    });
    return static_cast<std::size_t>(debtors);
}

} // namespace rpg
