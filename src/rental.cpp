//
// ФАЙЛ rental.cpp
//
#include "rental.hpp"

#include <numeric>
#include <ostream>

namespace rpg
{

Rubles TotalFines(std::span<const Rubles> amounts)
{
    // std::accumulate складывает элементы диапазона через operator+ у Rubles
    return std::accumulate(amounts.begin(), amounts.end(), Rubles{});
}

std::ostream& operator<<(std::ostream& out, const Rental& rental)
{
    out << rental.borrower << " — «" << rental.itemName << "», просрочка " << rental.overdueDays << " дн., "
        << (rental.returned ? "возвращён" : "не возвращён");
    return out;
}

} // namespace rpg
