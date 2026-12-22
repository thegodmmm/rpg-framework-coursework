//
// ФАЙЛ fighter.hpp
//
#pragma once

#include "base_item.hpp"
#include "combat_style.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Боец: хранит оружие и объект поведения — стиль боя (std::unique_ptr<ICombatStyle>).
// Стиль задаётся при создании (статическое конфигурирование) и может быть заменён
// методом SetStyle() во время работы программы (динамическое конфигурирование).
class Fighter
{
public:
    Fighter(std::string_view name, std::shared_ptr<BaseItem> weapon, std::unique_ptr<ICombatStyle> style);
    Fighter(const Fighter&) = delete;
    Fighter& operator=(const Fighter&) = delete;
    Fighter(Fighter&& other) noexcept = default;
    Fighter& operator=(Fighter&& other) noexcept = default;
    ~Fighter() noexcept;

    // Динамическое конфигурирование: заменить объект поведения
    void SetStyle(std::unique_ptr<ICombatStyle> style);

    // Удар оружием с учётом текущего стиля; возвращает нанесённый урон
    [[nodiscard]] double Attack() const;

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::string_view GetStyleName() const;

private:
    std::string m_name{};
    std::shared_ptr<BaseItem> m_weapon{};
    std::unique_ptr<ICombatStyle> m_style{};
};

} // namespace rpg
