//
// ФАЙЛ property.hpp
//
#pragma once

#include <string>
#include <string_view>

namespace rpg
{

// Свойство типа сущности: именованная величина с единицей измерения и границами.
class Property
{
public:
    Property(std::string_view name, std::string_view unit, double defaultValue, double minimum, double maximum);
    Property()  = delete;
    ~Property() noexcept;

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::string_view GetUnit() const
    {
        return m_unit;
    }

    [[nodiscard]] double GetDefaultValue() const
    {
        return m_defaultValue;
    }

    [[nodiscard]] double GetMinimum() const
    {
        return m_minimum;
    }

    [[nodiscard]] double GetMaximum() const
    {
        return m_maximum;
    }

    // Попадает ли значение в допустимый диапазон [минимум, максимум]
    [[nodiscard]] bool IsInRange(double value) const;

private:
    std::string m_name{};
    std::string m_unit{};
    double m_defaultValue{ 0.0 };
    double m_minimum{ 0.0 };
    double m_maximum{ 0.0 };
};

} // namespace rpg
