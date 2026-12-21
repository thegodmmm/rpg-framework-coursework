//
// ФАЙЛ entity_type.cpp
//
#include "entity_type.hpp"

#include <iostream>

namespace rpg
{

EntityType::EntityType(std::string_view name, std::string_view kind)
    : m_name{ name }
    , m_kind{ kind }
{
    std::cout << "EntityType: создан тип «" << m_name << "» (" << m_kind << ").\n";
}

EntityType::~EntityType()
{
    std::cout << "~EntityType: тип «" << m_name << "» начинает уничтожение, его свойства уходят вместе с ним.\n";
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i].reset();
    }
    m_propertyCount = 0;
    std::cout << "~EntityType: тип «" << m_name << "» уничтожен.\n";
}

bool EntityType::AddProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                             double maximum)
{
    if (m_propertyCount >= kMaxProperties)
    {
        std::cout << "[Отказ] Тип «" << m_name << "»: достигнут предел " << kMaxProperties << " свойств.\n";
        return false;
    }
    if (FindProperty(name) != nullptr)
    {
        std::cout << "[Отказ] Тип «" << m_name << "»: свойство «" << name << "» уже добавлено.\n";
        return false;
    }
    m_properties[m_propertyCount] = std::make_unique<Property>(name, unit, defaultValue, minimum, maximum);
    ++m_propertyCount;
    return true;
}

bool EntityType::AddProperty(const Property& property)
{
    if (m_propertyCount >= kMaxProperties)
    {
        std::cout << "[Отказ] Тип «" << m_name << "»: достигнут предел " << kMaxProperties << " свойств.\n";
        return false;
    }
    if (FindProperty(property.GetName()) != nullptr)
    {
        std::cout << "[Отказ] Тип «" << m_name << "»: свойство «" << property.GetName() << "» уже добавлено.\n";
        return false;
    }
    m_properties[m_propertyCount] = std::make_unique<Property>(property);
    ++m_propertyCount;
    return true;
}

const Property* EntityType::FindProperty(std::string_view name) const
{
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        if (m_properties[i]->GetName() == name)
        {
            return m_properties[i].get();
        }
    }
    return nullptr;
}

bool EntityType::MakeDefaultValue(std::string_view name, double& outValue) const
{
    const Property* property = FindProperty(name);
    if (property == nullptr)
    {
        std::cout << "[Отказ] Тип «" << m_name << "»: свойство «" << name << "» не найдено.\n";
        return false;
    }
    outValue = property->GetDefaultValue();
    return property->IsInRange(outValue);
}

} // namespace rpg
