//
// ФАЙЛ entity_type.hpp
//
#pragma once

#include "property.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Тип сущности: шаблон, из которого создаются экземпляры (персонаж, предмет, локация).
// Свойства — части типа (композиция): без типа свойство не существует.
// Тип — единственный владелец свойств (std::unique_ptr).
class EntityType
{
public:
    static constexpr std::size_t kMaxProperties = 8;

    EntityType(std::string_view name, std::string_view kind);
    EntityType(const EntityType& other);
    EntityType& operator=(const EntityType& other);
    EntityType(EntityType&& other) noexcept;
    EntityType& operator=(EntityType&& other) noexcept;
    EntityType()  = delete;
    ~EntityType();

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::string_view GetKind() const
    {
        return m_kind;
    }

    // Добавить свойство по описанию; false — если превышен предел свойств или описание некорректно
    bool AddProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                     double maximum);

    // Добавить свойство, передав уже созданный объект (копия становится частью типа)
    bool AddProperty(const Property& property);

    [[nodiscard]] std::size_t GetPropertyCount() const
    {
        return m_propertyCount;
    }

    // Наблюдатель: владение остаётся у типа, указатель не сохраняется
    [[nodiscard]] const Property* FindProperty(std::string_view name) const;

    // Создать значение свойства по умолчанию и проверить его диапазон
    [[nodiscard]] bool MakeDefaultValue(std::string_view name, double& outValue) const;

private:
    std::string m_name{};
    std::string m_kind{};
    std::size_t m_propertyCount{ 0 };
    std::unique_ptr<Property> m_properties[kMaxProperties]{};
};

} // namespace rpg
