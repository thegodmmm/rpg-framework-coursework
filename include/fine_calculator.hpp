//
// ФАЙЛ fine_calculator.hpp
//
#pragma once

#include "rubles.hpp"

#include <functional>

namespace rpg
{

// Калькулятор штрафа за просрочку: правило расчёта — одна функция «дни -> сумма»,
// поэтому поведение хранится в поле std::function и задаётся лямбдой.
// В отличие от объекта поведения ICombatStyle из ЛР5, отдельный класс под каждое правило не нужен.
class FineCalculator
{
public:
    explicit FineCalculator(std::function<Rubles(int)> policy);

    // Заменить правило расчёта: старое поведение заменяется новой лямбдой
    void SetPolicy(std::function<Rubles(int)> policy);

    // Штраф за указанное число дней просрочки
    [[nodiscard]] Rubles FineFor(int overdueDays) const;

private:
    std::function<Rubles(int)> m_policy{};
};

} // namespace rpg
