//
// ФАЙЛ property.cpp
//
#include "property.hpp"

#include <iostream>

namespace rpg
{

Property::Property(std::string_view name, std::string_view unit, double defaultValue, double minimum, double maximum)
    : m_name{ name }
    , m_unit{ unit }
    , m_defaultValue{ defaultValue }
    , m_minimum{ minimum }
    , m_maximum{ maximum }
{
    if (m_maximum < m_minimum)
    {
        std::cout << "[Ошибка] Свойство «" << m_name << "»: максимум " << m_maximum << " меньше минимума "
                  << m_minimum << ", границы исправлены на [" << m_minimum << ", " << m_minimum << "].\n";
        m_maximum = m_minimum;
    }
    if (!IsInRange(m_defaultValue))
    {
        std::cout << "[Ошибка] Свойство «" << m_name << "»: значение по умолчанию " << m_defaultValue
                  << " вне диапазона [" << m_minimum << ", " << m_maximum << "], принято " << m_minimum
                  << ".\n";
        m_defaultValue = m_minimum;
    }
    std::cout << "  Property: создано свойство «" << m_name << "» (" << m_unit << "), диапазон ["
              << m_minimum << ", " << m_maximum << "], по умолчанию " << m_defaultValue << ".\n";
}

Property::~Property()
{
    std::cout << "  ~Property: свойство «" << m_name << "» уничтожено.\n";
}

bool Property::IsInRange(double value) const
{
    return value >= m_minimum && value <= m_maximum;
}

} // namespace rpg
