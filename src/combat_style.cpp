//
// ФАЙЛ combat_style.cpp
//
#include "combat_style.hpp"

namespace rpg
{

std::string_view AggressiveStyle::GetName() const
{
    return "агрессивный";
}

double AggressiveStyle::ModifyDamage(double baseDamage) const
{
    return baseDamage * 1.25;
}

std::string_view DefensiveStyle::GetName() const
{
    return "оборонительный";
}

double DefensiveStyle::ModifyDamage(double baseDamage) const
{
    return baseDamage * 0.75;
}

std::string_view PreciseStyle::GetName() const
{
    return "точный";
}

double PreciseStyle::ModifyDamage(double baseDamage) const
{
    return baseDamage + 3.0;
}

} // namespace rpg
