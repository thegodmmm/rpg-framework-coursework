//
// ФАЙЛ entity_type.cpp
//
#include "entity_type.hpp"

#include "exceptions.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace rpg
{

EntityType::EntityType(std::string_view name, std::string_view kind)
    : m_name{ name }
    , m_kind{ kind }
{
    if (m_name.empty())
    {
        throw InvalidItemError("EntityType: имя типа не может быть пустым.");
    }
    if (m_kind.empty())
    {
        throw InvalidItemError("EntityType «" + m_name + "»: вид типа не может быть пустым.");
    }
    std::cout << "EntityType: создан тип «" << m_name << "» (" << m_kind << ").\n";
}

// Глубокая копия: каждое свойство создаётся заново, у копии типа свои экземпляры Property.
EntityType::EntityType(const EntityType& other)
    : m_name{ other.m_name }
    , m_kind{ other.m_kind }
    , m_propertyCount{ other.m_propertyCount }
{
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i] = std::make_unique<Property>(*other.m_properties[i]);
    }
    std::cout << "EntityType(копия): тип «" << m_name << "» скопирован глубоко (" << m_propertyCount << " свойств).\n";
}

EntityType& EntityType::operator=(const EntityType& other)
{
    if (this == &other)
    {
        return *this;
    }
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i].reset();
    }
    m_name = other.m_name;
    m_kind = other.m_kind;
    m_propertyCount = other.m_propertyCount;
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i] = std::make_unique<Property>(*other.m_properties[i]);
    }
    std::cout << "EntityType::operator=: тип «" << m_name << "» скопирован глубоко.\n";
    return *this;
}

EntityType::EntityType(EntityType&& other) noexcept
    : m_name{ std::move(other.m_name) }
    , m_kind{ std::move(other.m_kind) }
    , m_propertyCount{ other.m_propertyCount }
{
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i] = std::move(other.m_properties[i]);
    }
    other.m_propertyCount = 0;
    std::cout << "EntityType(перемещение): тип «" << m_name << "» перемещён.\n";
}

EntityType& EntityType::operator=(EntityType&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i].reset();
    }
    m_name = std::move(other.m_name);
    m_kind = std::move(other.m_kind);
    m_propertyCount = other.m_propertyCount;
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i] = std::move(other.m_properties[i]);
    }
    other.m_propertyCount = 0;
    std::cout << "EntityType::operator=(перемещение): тип «" << m_name << "» перемещён.\n";
    return *this;
}

EntityType::~EntityType() noexcept
{
    std::cout << "~EntityType: тип «" << m_name << "» начинает уничтожение, его свойства уходят вместе с ним.\n";
    for (std::size_t i = 0; i < m_propertyCount; ++i)
    {
        m_properties[i].reset();
    }
    m_propertyCount = 0;
    std::cout << "~EntityType: тип «" << m_name << "» уничтожен.\n";
}

void EntityType::AddProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                             double maximum)
{
    if (m_propertyCount >= kMaxProperties)
    {
        std::ostringstream out;
        out << "Тип «" << m_name << "»: достигнут предел " << kMaxProperties << " свойств.";
        throw InvalidItemError(out.str());
    }
    if (FindProperty(name) != nullptr)
    {
        throw InvalidItemError("Тип «" + m_name + "»: свойство «" + std::string(name) + "» уже добавлено.");
    }
    // Property проверяет имя, границы и значение по умолчанию; при ошибке счётчик не меняется.
    m_properties[m_propertyCount] = std::make_unique<Property>(name, unit, defaultValue, minimum, maximum);
    ++m_propertyCount;
}

void EntityType::AddProperty(const Property& property)
{
    if (m_propertyCount >= kMaxProperties)
    {
        std::ostringstream out;
        out << "Тип «" << m_name << "»: достигнут предел " << kMaxProperties << " свойств.";
        throw InvalidItemError(out.str());
    }
    if (FindProperty(property.GetName()) != nullptr)
    {
        throw InvalidItemError("Тип «" + m_name + "»: свойство «" + std::string(property.GetName())
                               + "» уже добавлено.");
    }
    m_properties[m_propertyCount] = std::make_unique<Property>(property);
    ++m_propertyCount;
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

double EntityType::MakeDefaultValue(std::string_view name) const
{
    const Property* property = FindProperty(name);
    if (property == nullptr)
    {
        throw InvalidItemError("Тип «" + m_name + "»: свойство «" + std::string(name) + "» не найдено.");
    }
    return property->GetDefaultValue();
}

} // namespace rpg
