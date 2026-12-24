//
// ФАЙЛ fine_calculator.cpp
//
#include "fine_calculator.hpp"

#include <utility>

namespace rpg
{

FineCalculator::FineCalculator(std::function<Rubles(int)> policy)
    : m_policy{ std::move(policy) }
{
}

void FineCalculator::SetPolicy(std::function<Rubles(int)> policy)
{
    m_policy = std::move(policy);
}

Rubles FineCalculator::FineFor(int overdueDays) const
{
    return m_policy(overdueDays);
}

} // namespace rpg
