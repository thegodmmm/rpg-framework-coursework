//
// ФАЙЛ combat_style.hpp
//
#pragma once

#include <string_view>

namespace rpg
{

// Интерфейс объекта поведения: правило расчёта урона в бою.
// Реализации — AggressiveStyle, DefensiveStyle, PreciseStyle.
class ICombatStyle
{
public:
    virtual ~ICombatStyle() noexcept = default;

    [[nodiscard]] virtual std::string_view GetName() const = 0;

    // Преобразовать базовый урон оружия в урон удара по правилу стиля
    [[nodiscard]] virtual double ModifyDamage(double baseDamage) const = 0;
};

// Агрессивный стиль: +25% к базовому урону
class AggressiveStyle final : public ICombatStyle
{
public:
    [[nodiscard]] std::string_view GetName() const override;
    [[nodiscard]] double ModifyDamage(double baseDamage) const override;
};

// Оборонительный стиль: 75% от базового урона
class DefensiveStyle final : public ICombatStyle
{
public:
    [[nodiscard]] std::string_view GetName() const override;
    [[nodiscard]] double ModifyDamage(double baseDamage) const override;
};

// Точный стиль: +3 к базовому урону
class PreciseStyle final : public ICombatStyle
{
public:
    [[nodiscard]] std::string_view GetName() const override;
    [[nodiscard]] double ModifyDamage(double baseDamage) const override;
};

} // namespace rpg
