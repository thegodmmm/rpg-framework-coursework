//
// ФАЙЛ item.cpp
//
#include "item.hpp"

#include "inventory.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace rpg
{

Item::Item(std::string_view name, double weight, double strengthLimit)
    : m_name{ name }
    , m_weight{ weight }
    , m_strength{ strengthLimit }
    , m_strengthLimit{ strengthLimit }
{
    if (m_weight < 0.0)
    {
        std::cout << "[Ошибка] Предмет «" << m_name << "»: вес " << m_weight << " отрицательный, принят 0.\n";
        m_weight = 0.0;
    }
    if (m_strengthLimit <= 0.0)
    {
        std::cout << "[Ошибка] Предмет «" << m_name << "»: предел прочности " << m_strengthLimit
                  << " должен быть больше 0, принят " << kDefaultStrengthLimit << ".\n";
        m_strengthLimit = kDefaultStrengthLimit;
        m_strength = kDefaultStrengthLimit;
    }
    std::cout << "Item: создан предмет «" << m_name << "» (вес " << m_weight << ", прочность " << m_strength
              << "/" << m_strengthLimit << ", цел).\n";
}

Item::Item()
    : Item{ kDefaultName, kDefaultWeight, kDefaultStrengthLimit }
{}

Item::~Item()
{
    std::cout << "~Item: предмет «" << m_name << "» уничтожен" << (m_broken ? " (сломан)." : ".") << "\n";
}

bool Item::TakeFrom(const Inventory& inventory) const
{
    if (m_broken)
    {
        std::cout << "[Отказ] Предмет «" << m_name << "» сломан, его нельзя взять (правило 3).\n";
        return false;
    }
    if (inventory.CanPut(*this))
    {
        std::cout << "Item: предмет «" << m_name << "» (вес " << m_weight << ") помещается в инвентарь.\n";
        return true;
    }
    std::cout << "[Отказ] Предмет «" << m_name << "» (вес " << m_weight << ") не помещается в инвентарь (правило 2).\n";
    return false;
}

bool Item::Wear(double amount)
{
    if (m_broken)
    {
        std::cout << "[Отказ] Предмет «" << m_name << "» уже сломан.\n";
        return false;
    }
    if (amount <= 0.0)
    {
        std::cout << "[Отказ] Предмет «" << m_name << "»: износ должен быть больше 0.\n";
        return false;
    }
    const double oldStrength = m_strength;
    m_strength -= amount;
    if (m_strength <= 0.0)
    {
        m_strength = 0.0;
        m_broken = true;
        std::cout << "Item: предмет «" << m_name << "» изношен на " << amount << ", прочность стала 0, "
                  << "предмет перешёл в состояние «сломан» (правило 5).\n";
    }
    else
    {
        std::cout << "Item: предмет «" << m_name << "» изношен на " << amount << ", прочность " << oldStrength
                  << " -> " << m_strength << ".\n";
    }
    return true;
}

bool Item::Repair()
{
    if (!m_broken)
    {
        std::cout << "[Отказ] Предмет «" << m_name << "» не сломан, ремонт не нужен.\n";
        return false;
    }
    m_broken = false;
    m_strength = m_strengthLimit;
    std::cout << "Item: предмет «" << m_name << "» отремонтирован, прочность " << m_strength << "/"
              << m_strengthLimit << ", состояние «цел».\n";
    return true;
}

std::string Item::GetStatus() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << m_name << " (вес " << m_weight << ", прочность " << m_strength << "/" << m_strengthLimit << ", "
        << (m_broken ? "сломан" : "цел") << ")";
    return out.str();
}

} // namespace rpg
