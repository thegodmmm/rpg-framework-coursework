//
// ФАЙЛ fighter.cpp
//
#include "fighter.hpp"

#include "exceptions.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace rpg
{

Fighter::Fighter(std::string_view name, std::shared_ptr<BaseItem> weapon, std::unique_ptr<ICombatStyle> style)
    : m_name{ name }
    , m_weapon{ std::move(weapon) }
    , m_style{ std::move(style) }
{
    if (m_name.empty())
    {
        throw InvalidItemError("Fighter: имя бойца не может быть пустым.");
    }
    if (!m_weapon)
    {
        throw InvalidItemError("Fighter «" + m_name + "»: не передано оружие.");
    }
    if (!m_style)
    {
        throw InvalidItemError("Fighter «" + m_name + "»: не передан стиль боя.");
    }
    std::cout << "Fighter: создан боец «" << m_name << "» со стилем «" << m_style->GetName()
              << "» (статическое конфигурирование).\n";
}

Fighter::~Fighter() noexcept
{
    std::cout << "~Fighter: боец «" << m_name << "» уничтожен.\n";
}

void Fighter::SetStyle(std::unique_ptr<ICombatStyle> style)
{
    if (!style)
    {
        throw InvalidItemError("Fighter «" + m_name + "»: нельзя заменить стиль на пустой.");
    }
    std::cout << "Fighter: боец «" << m_name << "» меняет стиль «" << m_style->GetName() << "» -> «"
              << style->GetName() << "» (динамическое конфигурирование).\n";
    m_style = std::move(style);
}

double Fighter::Attack() const
{
    const double baseDamage = m_weapon->GetPower();
    const double damage = m_style->ModifyDamage(baseDamage);
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << "Fighter: боец «" << m_name << "» (стиль «" << m_style->GetName() << "») атакует «" << m_weapon->GetName()
        << "»: базовый урон " << baseDamage << " -> " << damage << ".";
    std::cout << out.str() << "\n";
    return damage;
}

std::string_view Fighter::GetStyleName() const
{
    return m_style->GetName();
}

} // namespace rpg
