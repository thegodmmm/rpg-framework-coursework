//
// ФАЙЛ rubles.cpp
//
#include "rubles.hpp"

#include <iomanip>
#include <ostream>

namespace rpg
{

std::ostream& operator<<(std::ostream& out, const Rubles& money)
{
    const bool negative = money.m_kopecks < 0;
    const long long absolute = negative ? -money.m_kopecks : money.m_kopecks;
    if (negative)
    {
        out << '-';
    }
    return out << absolute / 100 << ',' << std::setw(2) << std::setfill('0') << absolute % 100 << std::setfill(' ')
               << " руб.";
}

} // namespace rpg
